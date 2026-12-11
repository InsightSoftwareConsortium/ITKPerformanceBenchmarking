"""ASV benchmarks for ITK Filtering-group filters."""

from itk_perf_shim import ProbeTimedSuite, run_benchmark


class FilteringSuite(ProbeTimedSuite):
    timeout = 600.0

    def time_binary_add(self):
        run_benchmark("filtering.binary_add")

    def time_unary_add(self):
        run_benchmark("filtering.unary_add")

    def time_gradient_magnitude(self):
        run_benchmark("filtering.gradient_magnitude")

    def time_median(self):
        run_benchmark("filtering.median")

    def time_min_max_curvature_flow(self):
        run_benchmark("filtering.min_max_curvature_flow")
