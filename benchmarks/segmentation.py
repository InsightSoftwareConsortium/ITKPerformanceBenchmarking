"""ASV benchmarks for ITK Segmentation-group filters."""

from itk_perf_shim import ProbeTimedSuite, run_benchmark


class SegmentationSuite(ProbeTimedSuite):
    timeout = 1200.0

    def time_region_growing(self):
        run_benchmark("segmentation.region_growing")

    def time_watershed(self):
        run_benchmark("segmentation.watershed")

    def time_morphological_watershed(self):
        run_benchmark("segmentation.morphological_watershed")

    def time_level_set(self):
        run_benchmark("segmentation.level_set")
