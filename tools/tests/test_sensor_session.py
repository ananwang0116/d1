import importlib.util
from pathlib import Path
import signal
import subprocess
import sys
import time

path = Path(__file__).resolve().parents[1] / 'sensor_session.py'
spec = importlib.util.spec_from_file_location('sensor_session', path)
mod = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mod)


def test_only_owned_session_children_are_stopped():
    owned = subprocess.Popen([sys.executable, '-c', 'import time; time.sleep(30)'], start_new_session=True)
    unrelated = subprocess.Popen([sys.executable, '-c', 'import time; time.sleep(30)'], start_new_session=True)
    try:
        assert mod.stop_children([owned]) == []
        assert owned.poll() is not None
        assert unrelated.poll() is None
    finally:
        unrelated.send_signal(signal.SIGTERM)
        unrelated.wait(timeout=3)
