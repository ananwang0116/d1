import yaml
import json
from pathlib import Path

import numpy as np

from go2_bringup import run_dir

GEOM = Path(__file__).resolve().parents[1] / 'config' / 'geometry.yaml'
TEMPLATE = Path(__file__).resolve().parents[1] / 'config' / 'lio_sam.yaml'


def test_lio_config_takes_the_mount_from_geometry_yaml(tmp_path):
    out = run_dir.write_lio_config(tmp_path, TEMPLATE, GEOM)
    p = yaml.safe_load(out.read_text())['/**']['ros__parameters']
    g = yaml.safe_load(GEOM.read_text())
    assert len(p['extrinsicRot']) == 9 and len(p['extrinsicRPY']) == 9 and len(p['extrinsicTrans']) == 3
    Rot, RPY = np.array(p['extrinsicRot']).reshape(3, 3), np.array(p['extrinsicRPY']).reshape(3, 3)
    assert np.allclose(Rot, RPY.T) and np.allclose(Rot @ RPY, np.eye(3), atol=1e-9)
    # The consumer adds this translation to the lidar pose to recover the IMU origin.
    t_bl = np.array([g['mid360_x_m'], g['mid360_y_m'], g['mid360_z_m']])
    assert np.allclose(t_bl + RPY @ np.array(p['extrinsicTrans']), 0, atol=1e-9)
    assert abs(np.linalg.norm(p['extrinsicTrans']) - np.linalg.norm([g['mid360_x_m'], g['mid360_y_m'], g['mid360_z_m']])) < 1e-9
    assert p['pointCloudTopic'] == '/dev_lidar_cloud' and p['imuTopic'] == '/dev_imu'
    assert p['loopClosureEnableFlag'] is False
    for k in ['registrationMaxRotationDiff', 'registrationMaxHorizontalSpeed', 'registrationMaxVerticalSpeed', 'degeneracyNormalizedThreshold']:
        assert p[k] > 0
    check = yaml.safe_load((out.parent / 'extrinsics_check.yaml').read_text())
    assert check['closure_error_m'] < 1e-9
    # LIO-SAM's own TF frames must not collide with ours
    assert {p['lidarFrame'], p['baselinkFrame'], p['odometryFrame'], p['mapFrame']}.isdisjoint({'odom', 'map', 'base', 'mid360_link', 'base_footprint'})


def test_lio_saved_requires_marker_and_actual_global_map(tmp_path):
    (tmp_path / 'lio').mkdir()
    marker = tmp_path / 'lio/save_result.json'
    marker.write_text(json.dumps({'success': True}))
    assert not run_dir.lio_save_complete(tmp_path)
    cloud = tmp_path / 'kilo/kilo_lio/global_map/global_map.pcd'
    cloud.parent.mkdir(parents=True)
    cloud.write_bytes(b'PCD')
    assert run_dir.lio_save_complete(tmp_path)
    marker.write_text(json.dumps({'success': False}))
    assert not run_dir.lio_save_complete(tmp_path)
