# ASV harness for ITKPerformanceBenchmarking

Native ITK C++ benchmark executables driven by
[airspeed velocity (asv)](https://asv.readthedocs.io/) for continuous
performance-regression detection on ITK pull requests.

## Design

- **The C++ benchmarks remain canonical.** ASV does not compile ITK.
  The CI workflow (see `ITK/.github/workflows/perf-benchmark.yml`)
  builds ITK + `ITKPerformanceBenchmarking` once per commit (merge-base,
  PR HEAD), into directories named by commit SHA.
- **`asv continuous` interleaves the commits.** ASV's `install_command`
  records the ITK commit in its virtualenv, and the shim replaces
  `{commit}` in `ITK_BENCHMARK_BIN` / `ITK_BENCHMARK_DATA` with it, so
  rounds alternate between the two builds and runner drift affects both.
- **Samples are C++ probe times.** The `time_*` suites use
  `measured_seconds` as ASV's `timer`, so each sample is the mean of
  `HighPriorityRealTimeProbesCollector` probes in one benchmark process,
  excluding process start and image I/O. ASV computes its statistics
  and significance test from these samples.

## Environment contract

The shim needs three env vars:

| Var | Purpose |
|-----|---------|
| `ITK_BENCHMARK_BIN` | Dir containing `MedianBenchmark`, `GradientMagnitudeBenchmark`, etc.; may contain `{commit}` |
| `ITK_BENCHMARK_DATA` | ExternalData dir with the `brainweb165a10f17*.mha` fixtures; may contain `{commit}` |
| `ITK_BENCHMARK_SCRATCH` | Optional scratch dir for per-run output images |

## Local smoke test

```sh
# 1. Build ITK with Module_PerformanceBenchmarking=ON and BUILD_EXAMPLES=ON,
#    into a directory named by its commit, then build the benchmark
#    targets listed in ITK/.github/workflows/perf-benchmark.yml:
ITK_SHA=$(git -C /path/to/ITK rev-parse HEAD)
cmake -S /path/to/ITK -B /path/to/ITK-build-$ITK_SHA -GNinja -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_TESTING=ON -DBUILD_EXAMPLES=ON -DBUILD_SHARED_LIBS=OFF \
    -DModule_PerformanceBenchmarking=ON
cmake --build /path/to/ITK-build-$ITK_SHA --target \
    MedianBenchmark BinaryAddBenchmark GradientMagnitudeBenchmark \
    CopyIterationBenchmark VectorIterationBenchmark \
    ITKBenchmarksData

# 2. Create the itk-repo symlink required by asv.conf.json:
cd /path/to/ITKPerformanceBenchmarking
ln -sfn /path/to/ITK itk-repo

# 3. Install asv (it installs the shim into its own virtualenv):
python -m venv .venv && . .venv/bin/activate
pip install "asv>=0.6,<0.7" virtualenv

# 4. Point the shim at the build + data:
export ITK_BENCHMARK_BIN='/path/to/ITK-build-{commit}/bin'
export ITK_BENCHMARK_DATA='/path/to/ITK-build-{commit}/ExternalData/Modules/Remote/PerformanceBenchmarking/examples/Data/Input'
export ITK_BENCHMARK_SCRATCH=/tmp/itkperf

# 5. Register the machine (first run only):
asv machine --yes --machine $(hostname -s)

# 6. Run the benchmarks for that commit:
asv run --machine $(hostname -s) "$ITK_SHA^!"
```

## PR comparison pattern (for CI)

```sh
# Assumes ITK-build-$BASE_SHA and ITK-build-$HEAD_SHA already exist,
# ITK_BENCHMARK_* are set as above, and itk-repo points at the ITK clone.
BASE_SHA=$(cd itk-repo && git merge-base origin/main HEAD)
HEAD_SHA=$(cd itk-repo && git rev-parse HEAD)

# Exits nonzero when a benchmark regressed beyond --factor.
asv continuous --interleave-rounds --factor=1.10 --machine $HOST "$BASE_SHA" "$HEAD_SHA"
asv compare --factor=1.10 --machine $HOST "$BASE_SHA" "$HEAD_SHA"
```

## Status

Prototype — May 2026. Covers 5 benchmarks (Core: 2, Filtering: 3).
Remaining ~10 executables (Registration, Segmentation, Resample
variants) will be added once the end-to-end loop is validated.
