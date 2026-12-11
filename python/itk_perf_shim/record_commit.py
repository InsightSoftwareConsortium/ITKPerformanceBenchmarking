"""ASV install_command hook: python -m itk_perf_shim.record_commit {commit}"""

import sys

from .runner import record_commit

if __name__ == "__main__":
    record_commit(sys.argv[1])
