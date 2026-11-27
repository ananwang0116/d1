import sys
from pathlib import Path

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import control_session as session


@pytest.mark.parametrize('exit_code', [0, 1])
def test_supervisor_reports_worker_cleanup_failure(monkeypatch, tmp_path, exit_code):
    """A failed worker shutdown cannot be reported as a successful session."""
    binary = tmp_path / 'runs/sdk_build/sdk_keyboard'
    binary.parent.mkdir(parents=True)
    binary.write_text('fake')
    binary.chmod(0o755)
    monkeypatch.setattr(session, 'ROOT', tmp_path)
    monkeypatch.setattr(session, 'STOP', False)
    monkeypatch.setattr(sys, 'argv', ['control_session.py'])
    monkeypatch.setattr(session.sys.stdin, 'isatty', lambda: True)
    monkeypatch.setattr(session.os, 'getuid', lambda: 98761)
    monkeypatch.setattr(session, 'BoardOps', lambda: object())
    monkeypatch.setattr(session, 'prepare', lambda ops, cancelled: [])
    monkeypatch.setattr(session, 'wait_quiet', lambda *args: None)

    class Node:
        conflict = False
        def destroy_node(self): pass

    class Ros:
        def spin_once(self, *args, **kwargs): session.STOP = True
        def ok(self): return False

    class Worker:
        pid = 12345
        returncode = None
        def poll(self): return self.returncode
        def send_signal(self, sig): self.returncode = exit_code
        def wait(self, timeout): return self.returncode

    class Thread:
        def __init__(self, **kwargs): pass
        def start(self): pass
        def join(self, timeout): pass
        def is_alive(self): return False

    monkeypatch.setattr(session, 'ensure_quiet_node', lambda: (Ros(), Node()))
    monkeypatch.setattr(session.subprocess, 'Popen', lambda *args, **kwargs: Worker())
    monkeypatch.setattr(session.threading, 'Thread', Thread)
    if exit_code:
        with pytest.raises(RuntimeError, match='未能确认正常退出'):
            session.main()
    else:
        assert session.main() == 0
    log = next((tmp_path / 'runs').glob('keyboard_*/session.jsonl'))
    assert 'WORKER_EXIT' in log.read_text()
