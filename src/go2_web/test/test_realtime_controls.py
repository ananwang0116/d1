import os
from pathlib import Path
import shutil
import subprocess

import pytest


def test_realtime_ui_permissions_epoch_and_cache_isolation():
    node = os.environ.get('GO2_TEST_NODE') or shutil.which('node')
    if not node:
        pytest.skip('Node required for offline realtime UI checks')
    test = Path(__file__).with_suffix('.cjs')
    subprocess.run([node, str(test), str(test.parents[1] / 'web/index.html')], check=True, timeout=10)
