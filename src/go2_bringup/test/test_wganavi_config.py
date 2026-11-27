"""Behavioral guardrails for candidate sensor routing and real-robot startup."""
from pathlib import Path
import yaml
import pytest
from go2_bringup import wganavi_config as config

ROOT = Path(__file__).resolve().parents[3]


def options(**kw):
    return dict(dict(mode='map', manual='false', enable_motion='false', enable_hardware='false',
                     candidate_extrinsics='true', bag='off', map='', slam='kilo'), **kw)


def test_requires_explicit_candidate_and_supervised_motion(monkeypatch):
    with pytest.raises(ValueError, match='experimental'):
        config.validate(options(candidate_extrinsics='false'), ROOT)
    with pytest.raises(ValueError, match='hardware'):
        config.validate(options(enable_motion='true'), ROOT)
    monkeypatch.delenv('WGANAVI_EXCLUSIVE_CHECKED', raising=False)
    with pytest.raises(ValueError, match='supervisor'):
        config.validate(options(enable_motion='true', enable_hardware='true'), ROOT)
    monkeypatch.setenv('WGANAVI_EXCLUSIVE_CHECKED', '1')
    config.validate(options(enable_motion='true', enable_hardware='true'), ROOT)


def test_saved_map_never_escapes_workspace():
    with pytest.raises(ValueError, match='simple'):
        config.validate(options(mode='nav', map='../other'), ROOT)
    with pytest.raises(ValueError, match='saved map'):
        config.validate(options(mode='nav', map='missing_map_candidate_test'), ROOT)


def test_lio_uses_raw_front_and_body_only_unique_output(tmp_path):
    (tmp_path/'kilo').mkdir()
    path = config.write_lio_config(tmp_path, ROOT/'src/legkilo/config/wganavi_airy_candidate.yaml')
    data = yaml.safe_load(path.read_text())
    assert data['lidar_topic'] == '/front_lidar'
    assert data['imu_topic'] == '/dev_imu'
    assert data['auto_save_root'] == str(tmp_path/'kilo')
    assert data['temp_result_save_folder'].startswith('wganavi_')
    sentinel = path.read_text()
    with pytest.raises(FileExistsError):
        config.write_lio_config(tmp_path, ROOT/'src/legkilo/config/wganavi_airy_candidate.yaml')
    assert path.read_text() == sentinel


def test_realtime_launch_builds_original_chain_without_old_hardware(tmp_path, monkeypatch):
    import importlib.util
    from types import SimpleNamespace
    pytest.importorskip('launch_ros')
    spec = importlib.util.spec_from_file_location('wganavi_launch_test', ROOT/'src/go2_bringup/launch/wganavi.launch.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    for rel in ('drivers/front_lidar/front_cloud.py', 'drivers/body_imu/body_imu.py',
                'src/legkilo/config/wganavi_airy_candidate.yaml'):
        path = tmp_path/rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes((ROOT/rel).read_bytes())
    monkeypatch.setattr(module, 'get_package_share_directory', lambda p: str(ROOT/'src'/p))
    observed = []
    original = module.Node
    def node(**kw):
        observed.append(kw)
        return original(**kw)
    monkeypatch.setattr(module, 'Node', node)
    cfg = dict(module.ARGS, mode='realtime', workspace=str(tmp_path),
               candidate_extrinsics='true', web='false', bag='off', self_filter_width_m='0.6')
    module.stack(SimpleNamespace(launch_configurations=cfg))
    nodes = {n['name']: n for n in observed}
    assert {'per_online_map', 'per_evidence', 'task_realtime', 'task_executor', 'mot_nav'} <= nodes.keys()
    assert not {'dev_mid360', 'loc_align', 'per_map', 'robot_state_publisher'} & nodes.keys()
    assert nodes['dev_bridge']['package'] == 'wganavi_sdk'
    assert nodes['dev_bridge']['parameters'][0]['enable_motion'] is False
    assert nodes['per_scan']['parameters'][0]['obstacle_max_height_m'] == 0.7
    assert nodes['per_scan']['parameters'][0]['map_max_height_m'] == 0.7
    assert nodes['per_evidence']['executable'] == 'per_realtime_evidence'
    assert nodes['task_executor']['parameters'][0]['require_alignment'] is False
    assert nodes['safe_gate']['parameters'][0]['state_timeout_s'] == 2.5
    assert nodes['safe_gate']['parameters'][0]['min_move_mps'] == 0.02
    assert nodes['mot_recover']['parameters'][0]['backup_speed_mps'] == 0.08
    assert nodes['mot_nav']['parameters'][0]['follower_min_move_mps'] == 0.15
    assert nodes['mot_nav']['parameters'][0].get('scan_keep_s', 1.0) == 1.0
    assert nodes['candidate_front_ground_tf']['arguments'][:6] == ['--x', '0.348', '--y', '0.003', '--z', '0.0']


def test_save_success_requires_nonempty_pcd_not_just_exit(tmp_path):
    assert config.saved_maps(tmp_path) == []
    pcd = tmp_path/'kilo/kilo_20261116/global_map/global_map.pcd'
    pcd.parent.mkdir(parents=True)
    pcd.write_bytes(b'VERSION .7\nPOINTS 0\nDATA binary\n')
    assert config.saved_maps(tmp_path) == []
    pcd.write_bytes(b'VERSION .7\nPOINTS 3\nDATA binary\n0123456789')
    assert config.saved_maps(tmp_path) == [str(pcd)]


def test_lio_self_filter_matches_candidate_mount_and_requested_width(tmp_path):
    from types import SimpleNamespace
    (tmp_path / 'kilo').mkdir()
    mount = {'front_ground_x_m': 0.348, 'front_ground_y_m': 0.003, 'assumed_lidar_height_m': 0.5}
    geom = SimpleNamespace(body_half_length_m=0.55)
    path = config.write_lio_config(tmp_path, ROOT/'src/legkilo/config/wganavi_airy_candidate.yaml', 0.6, geom, mount)
    data = yaml.safe_load(path.read_text())
    assert data['airy_self_filter_enabled'] is True
    assert data['airy_self_filter_half_width_m'] == pytest.approx(0.3)
    assert data['airy_self_filter_half_length_m'] == pytest.approx(0.57)
    assert data['airy_self_filter_front_x_m'] == pytest.approx(0.348)
    assert data['airy_self_filter_min_z_m'] == -0.2
    assert data['airy_self_filter_max_z_m'] == 0.8
