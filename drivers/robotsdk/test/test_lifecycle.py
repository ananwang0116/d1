import sys
from pathlib import Path
import pytest
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from lifecycle import ControlSession

class Fake:
    def __init__(self, fail=None): self.calls=[]; self.fail=fail
    def __getattr__(self, name):
        def run():
            self.calls.append(name)
            if name == self.fail: raise RuntimeError(name)
        return run

def test_normal_stop_before_release():
    f=Fake()
    with ControlSession(f): pass
    assert f.calls == ['prepare','connect','take_control','verify_ownership','stop','release_control','disconnect']

def test_prepare_failure_does_not_connect():
    f=Fake('prepare')
    with pytest.raises(RuntimeError): ControlSession(f).start()
    assert f.calls == ['prepare']

def test_verification_failure_stops_and_releases():
    f=Fake('verify_ownership')
    with pytest.raises(RuntimeError): ControlSession(f).start()
    assert f.calls[-3:] == ['stop','release_control','disconnect']

def test_stop_failure_still_releases():
    f=Fake('stop'); session=ControlSession(f).start()
    assert session.close() == ['stop']
    assert f.calls[-3:] == ['stop','release_control','disconnect']
    assert session.close() == []
