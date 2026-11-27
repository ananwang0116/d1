from pathlib import Path
import os,signal,subprocess,sys
import pytest
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import control_preflight
from control_board import BoardOps

@pytest.mark.skipif(not hasattr(os,'pidfd_open') or not hasattr(signal,'pidfd_send_signal'),reason='Linux pidfd required')
def test_verified_pidfd_stops_only_target(monkeypatch):
    p=subprocess.Popen([sys.executable,'-c','import time; time.sleep(30)'],start_new_session=True)
    other=subprocess.Popen([sys.executable,'-c','import time; time.sleep(30)'],start_new_session=True)
    monkeypatch.setattr(control_preflight,'BRIDGE',Path(sys.executable))
    try:
        BoardOps().stop_verified_bridge(p.pid)
        assert p.wait(timeout=3) != 0
        assert other.poll() is None
    finally:
        if p.poll() is None:p.terminate();p.wait(timeout=3)
        other.terminate();other.wait(timeout=3)

def test_rejects_wrong_executable(monkeypatch,tmp_path):
    p=subprocess.Popen([sys.executable,'-c','import time; time.sleep(30)'],start_new_session=True)
    wrong=tmp_path/'wrong';wrong.touch()
    monkeypatch.setattr(control_preflight,'BRIDGE',wrong)
    try:
        with pytest.raises(RuntimeError,match='身份'):BoardOps().stop_verified_bridge(p.pid)
        assert p.poll() is None
    finally:p.terminate();p.wait(timeout=3)
