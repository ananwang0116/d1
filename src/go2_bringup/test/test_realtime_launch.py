"""Exercise the real launch builder with inert node actions, never launch equipment."""
import importlib.util
from pathlib import Path
from types import SimpleNamespace

import pytest

pytest.importorskip('launch_ros')
ROOT = Path(__file__).resolve().parents[3]


@pytest.fixture
def entry(monkeypatch, tmp_path):
    spec = importlib.util.spec_from_file_location('realtime_launch_under_test', ROOT/'src/go2_bringup/launch/go2.launch.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    monkeypatch.setattr(module, 'get_package_share_directory', lambda package: str(ROOT/'src'/package))
    monkeypatch.setattr(module.startup_check, 'workspace_root', lambda: tmp_path)
    monkeypatch.setattr(module.startup_check, 'run_all', lambda *a, **k: [])
    monkeypatch.setattr(module.mid360_session, 'ensure', lambda: pytest.fail('tests must not touch driver'))
    monkeypatch.setattr(module.lio_attachment, 'process_configs', lambda *a: [])
    monkeypatch.setenv(module.RUN_DIR_ENV, '')
    nodes = []

    def inert_node(**kwargs):
        node = SimpleNamespace(**kwargs)
        nodes.append(node)
        return node

    monkeypatch.setattr(module, 'Node', inert_node)
    return module, nodes


def build(entry, mode, **overrides):
    module, nodes = entry
    config = dict(module.ARGS, mode=mode, mid360='off', web='false', bag='off', **overrides)
    module.stack(SimpleNamespace(launch_configurations=config))
    return {getattr(node, 'name', node.executable): node for node in nodes}


def test_realtime_launch_uses_real_observations_and_one_map_owner(entry):
    nodes = build(entry, 'realtime')
    assert {'per_online_map', 'per_evidence', 'task_realtime', 'task_executor', 'mot_nav'} <= nodes.keys()
    assert not {'per_map', 'loc_align', 'loc_map_check'} & nodes.keys()
    assert nodes['per_evidence'].executable == 'per_realtime_evidence'
    assert nodes['safe_gate'].parameters == [{'manual': False, 'mode': 'nav'}]
    assert nodes['task_realtime'].parameters == [{'enable_motion': False}]
    assert nodes['task_executor'].parameters[0]['require_alignment'] is False
    assert nodes['dev_bridge'].parameters[0]['enable_motion'] is False
    assert nodes['realtime_map_origin'].arguments[:6] == ['--x', '0', '--y', '0', '--z', '0']
    assert all(node.package != 'go2_sim' for node in nodes.values())


def test_map_keeps_no_navigation_coordinator(entry):
    nodes = build(entry, 'map')
    assert not {'per_online_map', 'task_realtime', 'task_executor', 'mot_nav'} & nodes.keys()


def test_saved_navigation_keeps_original_map_and_alignment(entry):
    nodes = build(entry, 'nav')
    assert {'per_map', 'loc_align', 'loc_map_check', 'task_executor', 'mot_nav'} <= nodes.keys()
    assert 'per_online_map' not in nodes
    assert nodes['per_evidence'].executable == 'per_evidence'
    assert nodes['task_executor'].parameters[0]['require_alignment'] is True


def test_realtime_rejects_external_slam_before_hardware_work(entry):
    with pytest.raises(RuntimeError, match='realtime currently requires'):
        build(entry, 'realtime', slam='liosam')


def test_realtime_core_exit_requests_whole_stack_stop(entry, monkeypatch):
    module, _ = entry
    monkeypatch.setattr(module, '_on_exit', lambda *args: None)
    monkeypatch.setattr(module, 'run_event', lambda *args, **kwargs: ('event', args, kwargs))
    event = SimpleNamespace(action=SimpleNamespace(process_details={'name': 'task_realtime-12'}), returncode=1)
    actions = module._runtime_exit(event, SimpleNamespace(is_shutdown=False), 'realtime', None, None, 0)
    assert any(isinstance(action, module.Shutdown) for action in actions)
    assert not module._runtime_exit(event, SimpleNamespace(is_shutdown=True), 'realtime', None, None, 0)
