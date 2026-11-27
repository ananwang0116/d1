import sys
from pathlib import Path
import pytest
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import control_c60120 as c

@pytest.fixture
def ops(monkeypatch):
    monkeypatch.setattr(c, 'EXPECTED_MACHINE', Path('/etc/machine-id').read_text().strip())
    monkeypatch.setattr(c, '_motion_service', lambda: {'state': 'absent', 'pid': 0})
    monkeypatch.setattr(c, '_aux_services', lambda: {})
    monkeypatch.setattr(c, '_extra_stop_services', lambda: [])
    return c.BoardOps60120()

def test_unknown_owner_fails_closed(ops, monkeypatch):
    monkeypatch.setattr(c, '_egg', lambda name: 'running' if name in ('robot-forward', 'robot-meb') else 'stopped')
    monkeypatch.setattr(c, '_owners', lambda: [42])
    with pytest.raises(RuntimeError, match='非本会话'):
        ops.check_session(1, lambda p, a: False)

def test_running_navigation_blocks(ops, monkeypatch):
    monkeypatch.setattr(c, '_egg', lambda name: 'running')
    monkeypatch.setattr(c, '_owners', lambda: [])
    monkeypatch.setattr(c, '_topic', lambda name: {'state': 2, 'function_id': 4} if name == '/navigation_state' else {'data': {'data': 1}})
    with pytest.raises(RuntimeError, match='导航不在待机'):
        ops.prepare_session(lambda: False)

def test_resumed_vendor_manager_blocks(ops, monkeypatch):
    monkeypatch.setattr(c, '_egg', lambda name: 'running')
    monkeypatch.setattr(c, '_owners', lambda: [])
    with pytest.raises(RuntimeError, match='厂家导航恢复'):
        ops.check_session(1, lambda p, a: True)


def test_known_motion_service_is_stopped_before_sdk_start(ops, monkeypatch):
    states = {'algorithm': 'stopped', 'motion': {'state': 'active', 'pid': 123}, 'owners': [123]}
    monkeypatch.setattr(c, '_egg', lambda name: 'running' if name in ('robot-forward', 'robot-meb') else 'stopped')
    monkeypatch.setattr(c, '_motion_service', lambda: states['motion'].copy())
    monkeypatch.setattr(c, '_owners', lambda: states['owners'][:])
    calls = []
    def run(cmd, **kw):
        calls.append(cmd)
        states['motion'] = {'state': 'inactive', 'pid': 0}
        states['owners'] = []
        return type('Result', (), {'returncode': 0, 'stderr': ''})()
    monkeypatch.setattr(c.subprocess, 'run', run)
    assert ops.prepare_session(lambda: False) == [c.MOTION_SERVICE]
    assert calls == [['sudo', '-n', 'systemctl', 'stop', c.MOTION_SERVICE]]


def test_unrelated_sdk_owner_is_never_stopped(ops, monkeypatch):
    monkeypatch.setattr(c, '_egg', lambda name: 'running' if name in ('robot-forward', 'robot-meb') else 'stopped')
    monkeypatch.setattr(c, '_motion_service', lambda: {'state': 'active', 'pid': 123})
    monkeypatch.setattr(c, '_owners', lambda: [456])
    with pytest.raises(RuntimeError, match='未识别'):
        ops.prepare_session(lambda: False)


def test_motion_service_restart_ends_session(ops, monkeypatch):
    monkeypatch.setattr(c, '_egg', lambda name: 'running' if name in ('robot-forward', 'robot-meb') else 'stopped')
    monkeypatch.setattr(c, '_motion_service', lambda: {'state': 'active', 'pid': 123})
    monkeypatch.setattr(c, '_owners', lambda: [123])
    with pytest.raises(RuntimeError, match='运动服务重新启动'):
        ops.check_session(1, lambda p, a: True)


def test_active_vendor_task_services_stop_before_motion(ops, monkeypatch):
    states = {
        'robot_msys_taskflow.service': {'state': 'active', 'pid': 10},
        'robot_msys_navbridge.service': {'state': 'active', 'pid': 20},
    }
    monkeypatch.setattr(c, '_egg', lambda name: 'running' if name in ('robot-forward', 'robot-meb') else 'stopped')
    monkeypatch.setattr(c, '_owners', lambda: [])
    monkeypatch.setattr(c, '_aux_services', lambda: {k: v.copy() for k, v in states.items()})
    monkeypatch.setattr(c, '_systemd_service', lambda unit, script=None: states[unit].copy())
    calls = []
    def run(cmd, **kw):
        calls.append(cmd[-1]); states[cmd[-1]] = {'state': 'inactive', 'pid': 0}
        return type('Result', (), {'returncode': 0, 'stderr': ''})()
    monkeypatch.setattr(c.subprocess, 'run', run)
    assert ops.prepare_session(lambda: False) == list(states)
    assert calls == list(states)


def test_restarted_task_service_ends_session(ops, monkeypatch):
    monkeypatch.setattr(c, '_egg', lambda name: 'running' if name in ('robot-forward', 'robot-meb') else 'stopped')
    monkeypatch.setattr(c, '_owners', lambda: [])
    monkeypatch.setattr(c, '_aux_services', lambda: {'x': {'state': 'active', 'pid': 42}})
    with pytest.raises(RuntimeError, match='任务或导航桥'):
        ops.check_session(1, lambda p, a: True)


def test_stopped_nav_and_slam_skip_topic_check_and_stop_alg_manager(ops, monkeypatch):
    eggs = {'robot-alg-manager': 'running', 'nav': 'stopped', 'robot_slam': 'stopped',
            'localization': 'stopped', 'robot-forward': 'running', 'robot-meb': 'running'}
    monkeypatch.setattr(c, '_egg', lambda name: eggs[name])
    monkeypatch.setattr(c, '_owners', lambda: [])
    monkeypatch.setattr(c, '_topic', lambda name: (_ for _ in ()).throw(AssertionError(f'unexpected topic echo: {name}')))
    def run(cmd, **kw):
        if cmd[:2] == ['robot-launch', 'stop']:
            eggs[cmd[2]] = 'stopped'
        return type('Result', (), {'returncode': 0, 'stderr': ''})()
    monkeypatch.setattr(c.subprocess, 'run', run)
    assert ops.prepare_session(lambda: False) == ['robot-alg-manager']
    assert eggs['robot-alg-manager'] == 'stopped'


def test_extra_non_nav_services_and_eggs_stopped_temporarily(ops, monkeypatch):
    eggs = {'robot-alg-manager': 'stopped', 'nav': 'stopped', 'robot_slam': 'stopped',
            'localization': 'stopped', 'robot-forward': 'running', 'robot-meb': 'running',
            'perception-seg': 'running', 'perception-track': 'stopped'}
    monkeypatch.setattr(c, '_egg', lambda name: eggs[name])
    monkeypatch.setattr(c, '_owners', lambda: [])
    monkeypatch.setattr(c, '_extra_stop_services', lambda: ['fire-onnx-calibration', 'robot_msys_nav3d'])
    stopped_cmds = []
    def run(cmd, **kw):
        stopped_cmds.append(cmd)
        if cmd[:2] == ['robot-launch', 'stop']:
            eggs[cmd[2]] = 'stopped'
        return type('Result', (), {'returncode': 0, 'stderr': ''})()
    monkeypatch.setattr(c.subprocess, 'run', run)
    assert ops.prepare_session(lambda: False) == ['fire-onnx-calibration', 'robot_msys_nav3d', 'perception-seg']
    assert stopped_cmds == [
        ['sudo', '-n', '/usr/bin/systemctl', 'stop', 'fire-onnx-calibration'],
        ['sudo', '-n', '/usr/bin/systemctl', 'stop', 'robot_msys_nav3d'],
        ['robot-launch', 'stop', 'perception-seg'],
    ]
