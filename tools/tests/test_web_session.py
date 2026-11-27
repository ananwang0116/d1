import os
from pathlib import Path
import signal
import subprocess
import sys
import time

import pytest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import web_session as session


def state():
    return dict(mapping_active=False, mapping_process=False, mapping_pgo_process=False,
                vendor_teleop_enabled=False, tracker_running=False, orchestrator_running=False,
                motion_service='inactive', bridge_pids=[], sdk_connections=0, sdk_connection_pids=[])


def test_conflicting_or_unknown_sdk_owner_fails_closed(monkeypatch):
    snapshot = state()
    snapshot['tracker_running'] = True
    with pytest.raises(RuntimeError, match='厂家'):
        session.check_conflicts(snapshot, os.getpid())
    snapshot = state()
    snapshot.update(sdk_connections=1, sdk_connection_pids=[123])
    monkeypatch.setattr(session, 'descendant', lambda *a: False)
    with pytest.raises(RuntimeError, match='归属'):
        session.check_conflicts(snapshot, os.getpid())
    monkeypatch.setattr(session, 'descendant', lambda *a: True)
    session.check_conflicts(snapshot, os.getpid())
    snapshot['sdk_connections'] = 2
    with pytest.raises(RuntimeError):
        session.check_conflicts(snapshot, os.getpid())


def test_ancestry_checks_live_processes_only():
    proc = subprocess.Popen(['sleep', '30'])
    try:
        assert session.descendant(proc.pid, os.getpid())
        assert not session.descendant(os.getpid(), proc.pid)
    finally:
        proc.terminate(); proc.wait(timeout=2)
    assert not session.descendant(proc.pid, os.getpid())


def test_cleanup_stops_only_verified_owned_group():
    proc = subprocess.Popen(['sleep', '30'], start_new_session=True)
    try:
        group, ticks = session.process_identity(proc.pid)
        with pytest.raises(RuntimeError, match='身份'):
            session.stop_owned_launch(group, ticks + 1, lambda *a, **kw: None)
        assert proc.poll() is None
        # A reaping thread is necessary because a zombie is still present in
        # /proc until the actual owner calls wait.
        import threading
        waiter = threading.Thread(target=proc.wait)
        waiter.start()
        assert session.stop_owned_launch(group, ticks, lambda *a, **kw: None)
        waiter.join(timeout=2)
        assert proc.returncode == -signal.SIGINT
    finally:
        if proc.poll() is None:
            proc.kill(); proc.wait(timeout=2)


def test_page_waits_for_user_to_start_a_stack():
    calls = []
    run = session.DirectStart(send=lambda path, body: calls.append((path, body)), clock=lambda: 10.)
    assert not run.update({'stack': {'state': 'idle'}})
    assert calls == []
    assert run.started is None
    assert not run.update({'stack': {'state': 'starting', 'pid': 123}})
    assert run.update({'stack': {'pid': 123, 'state': 'running', 'mode': 'realtime', 'enable_motion': True},
                       'dev': {'fault': False}, 'loc': {'state': 'OK'}, 'realtime': {'healthy': True}})
    assert not run.update({'stack': {'state': 'idle'}})
    assert run.started is None
    assert calls == []


def test_chosen_stack_must_be_ready_after_it_starts():
    now = [0.]
    run = session.DirectStart(clock=lambda: now[0])
    assert not run.update({'stack': {'state': 'idle'}})
    now[0] = 100.
    state = {'stack': {'pid': 123, 'state': 'running', 'mode': 'realtime', 'enable_motion': True},
             'dev': {'fault': True}, 'loc': {'state': 'OK'}, 'realtime': {'healthy': True}}
    assert not run.update(state)
    state['dev']['fault'] = False; state['loc']['state'] = 'LOST'
    assert not run.update(state)
    now[0] = 161.
    with pytest.raises(RuntimeError, match='未就绪'):
        run.update(state)


def test_terminal_output_uses_chinese_labels_not_internal_event_codes():
    text = session.terminal_message('WEB_START', {'pid': 123})
    assert '控制页面已启动' in text and '进程号：123' in text
    assert 'WEB_START' not in text and "'pid'" not in text


def test_stale_lock_is_removed_only_when_recorded_owner_and_group_are_gone(tmp_path):
    runs = tmp_path / 'runs'; runs.mkdir()
    lock = runs / '.go2.lock'; lock.write_text('1073741824 100\n')
    assert session.recover_stale_launch_lock(tmp_path) == '1073741824 100\n'
    assert not lock.exists()


def test_live_launch_lock_is_preserved(tmp_path):
    runs = tmp_path / 'runs'; runs.mkdir()
    _, ticks = session.process_identity(os.getpid())
    lock = runs / '.go2.lock'; lock.write_text(f'{os.getpid()} {ticks}\n')
    with pytest.raises(RuntimeError, match='仍在运行'):
        session.recover_stale_launch_lock(tmp_path)
    assert lock.exists()


def test_app_control_terminal_notice_reads_incrementally(tmp_path):
    path = tmp_path / 'launch.log'
    state = {}
    path.write_bytes(b'unrelated error\nAPP holds con')
    assert not session.app_control_log_update(path, state)
    with path.open('ab') as f:
        f.write(b'trol; takeover refused\n')
    assert session.app_control_log_update(path, state)
    assert not session.app_control_log_update(path, state)
    assert 'APP 持有机器狗控制权' in session.terminal_message('APP_CONTROL_BLOCKED', {})
