"""ASV benchmarks for ITK Core-group iteration."""

from itk_perf_shim import ProbeTimedSuite, run_benchmark


class CoreSuite(ProbeTimedSuite):
    timeout = 300.0

    def time_copy_iteration(self):
        run_benchmark("core.copy_iteration")

    def time_vector_iteration(self):
        run_benchmark("core.vector_iteration")
