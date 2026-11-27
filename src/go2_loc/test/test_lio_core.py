"""Offline tests for the LIO-SAM bridge's maths and judgement (go2_loc/lio_core.py)."""
import csv
import math

import numpy as np

from go2_loc import lio_core as c
from go2_common import geometry as geo

# the real mount (geometry.yaml): lidar pitched -59.59 deg, rolled -1.92, yawed 180, 0.2954 m ahead of base, 0.097 above
G = geo.Geometry(0.35, 0.15, 0.1, 2.0, 0.2, 0.3, 0.5, 0.6, 0.2, 0.3, 0.2954, 0.0, 0.097, -1.92, -59.59, 180.0)
R_BL = np.array(geo.mid360_rotation(G)).reshape(3, 3)
T_BL = np.array(geo.mid360_translation(G))


def Rx(a):
    ca, sa = math.cos(a), math.sin(a)
    return np.array([[1, 0, 0], [0, ca, -sa], [0, sa, ca]])


def Ry(a):
    ca, sa = math.cos(a), math.sin(a)
    return np.array([[ca, 0, sa], [0, 1, 0], [-sa, 0, ca]])


def test_quat_roundtrip():
    rng = np.random.default_rng(1)
    for _ in range(50):
        R = Rz(rng.uniform(-3, 3)) @ Ry(rng.uniform(-1.5, 1.5)) @ Rx(rng.uniform(-3, 3))
        assert np.allclose(c.quat_to_R(*c.R_to_quat(R)), R, atol=1e-9)
    assert np.allclose(c.quat_to_R(*c.R_to_quat(np.diag([1, -1, -1.0]))), np.diag([1, -1, -1.0]))   # 180 deg about x (w ~ 0 branch)


def Rz(a):
    return c.Rz(a)


def test_extrinsics_follow_geometry():
    trans, rot, rpy = c.lio_extrinsics(R_BL, T_BL)
    assert np.allclose(np.array(rot).reshape(3, 3), R_BL.T)          # IMU vector -> lidar axes
    assert np.allclose(np.array(rpy).reshape(3, 3), R_BL)            # q_world_lidar = q_world_imu * R_bl
    assert np.allclose(trans, -R_BL.T @ T_BL)
    # a gravity vector the IMU measures (base, upright dog: +z up) must read as "up" in the lidar axes the way R_lb says
    up_lidar = R_BL.T @ np.array([0, 0, 1.0])
    assert np.allclose(R_BL @ up_lidar, [0, 0, 1])


def test_preintegration_translation_recovers_physical_imu_origin_when_turning():
    """Check the CONSUMER's compose, not another copy of the generation formula. IMU is at base; laser is ahead of it."""
    trans, _, _ = c.lio_extrinsics(R_BL, T_BL)
    for yaw in [0.0, 0.36, 1.7, -2.9]:
        R_wb, p_wb = Rz(yaw) @ Ry(.12), np.array([1., 2., .32])
        R_wl, p_wl = R_wb @ R_BL, p_wb + R_wb @ T_BL
        assert np.allclose(p_wl + R_wl @ trans, p_wb, atol=1e-10)


def test_guard_does_not_allow_half_metre_jump_after_two_second_gap():
    g = c.Guard()
    healthy = dict(degenerate=False, correspondences=8109, rejected=False, consecutive=0)
    assert g.update(10., .558, -.318, -.013, np.eye(3), healthy)[0]
    ok, reasons = g.update(12.106, 1.244, -.275, -.477, np.eye(3), healthy)
    assert not ok and 'vertical' in reasons and g.latched == 'vertical'
    assert math.isclose(g.numbers['vertical_limit_m'], .45)


def test_guard_single_degenerate_pose_is_not_published():
    g = c.Guard()
    assert g.update(1., 0, 0, 0, np.eye(3), dict(correspondences=8000))[0]
    assert not g.update(1.2, 0, 0, 0, np.eye(3), dict(degenerate=True, correspondences=2500))[0]
    assert not g.update(1.4, 0, 0, 0, np.eye(3), dict(correspondences=8000))[0]
    assert g.update(4.3, 0, 0, 0, np.eye(3), dict(correspondences=8000))[0]


def test_base_pose_from_lidar_pose():
    """Dog at (1, 2) heading 30 deg, standing level: the lidar pose derived from it must give the base pose back."""
    R_wb, p_wb = Rz(math.radians(30)), np.array([1.0, 2.0, 0.32])
    R_wl, p_wl = R_wb @ R_BL, p_wb + R_wb @ T_BL                      # what LIO-SAM would report
    R, p = c.BaseFromLidar(R_BL, T_BL).base_pose(R_wl, p_wl)
    assert np.allclose(R, R_wb) and np.allclose(p, p_wb)


def test_level_dog_has_zero_roll_pitch_through_the_bridge():
    """The start check of lio_bridge: a level dog must come out level (a wrong RPY extrinsic would tilt it)."""
    R_wb = np.eye(3)
    R_wl = R_wb @ R_BL
    R, _ = c.BaseFromLidar(R_BL, T_BL).base_pose(R_wl, np.zeros(3))
    roll, pitch = c.roll_pitch_of(R)
    assert abs(roll) < 1e-9 and abs(pitch) < 1e-9


def test_rebase_start_at_origin_heading_zero():
    R0, p0 = Rz(math.radians(70)) @ Ry(0.05), np.array([3.0, -1.0, 0.4])
    rb = c.Rebase()
    rb.set_origin(R0, p0)
    R, p = rb.pose(R0, p0)
    assert np.allclose(p, 0) and abs(c.yaw_of(R)) < 1e-9
    # one metre straight ahead of the start heading comes out as +x
    ahead = p0 + Rz(math.radians(70)) @ np.array([1.0, 0, 0])
    assert np.allclose(rb.pose(R0, ahead)[1], [1, 0, 0], atol=1e-9)
    assert np.allclose(rb.points(np.array([ahead])), [[1, 0, 0]], atol=1e-9)


def level(t=0.0):
    return np.eye(3)


def feed(g, t0, n, dt=0.1, speed=0.0, z=0.0, health=None, dog_speed=None, R=None):
    out = None
    for i in range(n):
        t = t0 + i * dt
        x = speed * t
        if dog_speed is not None:
            g.add_dog(t, dog_speed * t, 0.0)
        out = g.update(t, x, 0.0, z, np.eye(3) if R is None else R, health or dict(degenerate=False, correspondences=3000, rejected=False, consecutive=0))
    return out


def test_guard_clean_run_is_ok_and_agrees_with_the_dog():
    g = c.Guard()
    ok, reasons = feed(g, 0, 100, speed=0.3, dog_speed=0.3)
    assert ok and reasons == []


def test_guard_rejected_registration_withholds_then_recovers_after_hold():
    g = c.Guard(recover_s=3.0)
    feed(g, 0, 20)
    ok, r = g.update(2.0, 0, 0, 0, np.eye(3), dict(degenerate=True, correspondences=100, rejected=True, consecutive=1))
    assert not ok and 'rejected' in r
    ok, r = feed(g, 2.1, 20)                       # clean again but inside the hold
    assert not ok and r == ['recovering']
    ok, r = feed(g, 2.1, 50)                       # 5 s clean
    assert ok


def test_guard_degenerate_only_counts_when_it_lasts():
    g = c.Guard(degen_hold_s=1.0)
    deg = dict(degenerate=True, correspondences=3000, rejected=False, consecutive=0)
    ok, _ = feed(g, 0, 5, health=deg)              # 0.5 s of a weak scan: tolerated
    assert ok
    ok, r = feed(g, 0.5, 20, health=deg)           # 2 s: no longer
    assert not ok and 'degenerate' in r


def test_guard_few_correspondences_and_unknown_zero():
    g = c.Guard(degen_hold_s=1.0, min_corr=200)
    ok, _ = feed(g, 0, 30, health=dict(degenerate=False, correspondences=0, rejected=False, consecutive=0))
    assert ok                                       # 0 = "not reported yet" (first message), not a failure
    ok, r = feed(g, 3, 30, health=dict(degenerate=False, correspondences=50, rejected=False, consecutive=0))
    assert not ok and 'few_points' in r


def test_guard_vertical_jump_latches_and_never_recovers():
    """The real failure 2026-11-09: after a stall LIO-SAM's z jumped by 2.8 m and the later samples agreed with the new height."""
    g = c.Guard(recover_s=1.0)
    feed(g, 0, 10)
    ok, r = g.update(3.3, 0, 0, -2.82, np.eye(3), dict(degenerate=False, correspondences=5000, rejected=False, consecutive=0))   # 2.3 s stall, then the jump
    assert not ok and 'vertical' in r and g.latched == 'vertical'
    for i in range(100):                                   # 10 s of perfectly consistent samples at the wrong height
        ok, r = g.update(3.4 + i * 0.1, 0, 0, -2.82, np.eye(3), dict(degenerate=False, correspondences=5000, rejected=False, consecutive=0))
    assert not ok and r == ['diverged:vertical']


def test_guard_slow_height_change_is_allowed_but_a_stall_does_not_hide_a_jump():
    g = c.Guard()
    for i in range(50):                                    # 0.2 m over 5 s: breathing, a slope of the floor
        ok, _ = g.update(i * 0.1, 0, 0, 0.004 * i, np.eye(3), dict(degenerate=False, correspondences=3000, rejected=False, consecutive=0))
    assert ok and g.latched is None
    ok, r = g.update(5.0 + 2.3, 0, 0, 0.2 - 1.3, np.eye(3), dict(degenerate=False, correspondences=3000, rejected=False, consecutive=0))
    assert not ok and g.latched == 'vertical'              # 1.3 m in 2.4 s after a stall: too much (limit 0.3 + 0.3 * 2.4 = 1.02)


def test_guard_z_range_latches_and_tilt_does_not():
    g = c.Guard()
    ok, r = feed(g, 0, 3, z=-1.5)
    assert g.latched == 'z_range' and not ok
    g = c.Guard(recover_s=0.5)
    ok, r = feed(g, 0, 3, R=Rx(math.radians(60)))
    assert not ok and 'tilt' in r and g.latched is None
    ok, r = feed(g, 1, 20)                                 # level again: recovers
    assert ok


def test_guard_cross_check_with_the_dog():
    """The lidar slides along a corridor (travel 0 while the dog walks 0.4 m/s) or LIO runs away (1.5 m/s against a standing dog)."""
    g = c.Guard(disagree_hold_s=1.0)
    ok, r = feed(g, 0, 100, speed=0.0, dog_speed=0.4)
    assert not ok and 'disagree' in r
    g = c.Guard(disagree_hold_s=1.0)
    ok, r = feed(g, 0, 100, speed=1.5, dog_speed=0.0)
    assert not ok and 'disagree' in r
    # a dog that slips a little (10 % off) is not a disagreement
    g = c.Guard()
    ok, r = feed(g, 0, 100, speed=0.33, dog_speed=0.30)
    assert ok
    # no dog data at all: the check stays silent (the other checks still run)
    g = c.Guard()
    ok, r = feed(g, 0, 100, speed=0.3)
    assert ok


def test_guard_cross_check_works_when_the_dog_sample_is_slightly_older():
    g = c.Guard(disagree_hold_s=1.0)
    out = None
    for i in range(100):
        t = i * 0.1
        g.add_dog(t - 0.05, 0.0, 0.0)               # dog standing; its newest sample is 50 ms older than the lidar stamp
        out = g.update(t, 0.3 * t, 0.0, 0.0, np.eye(3), dict(degenerate=False, correspondences=3000, rejected=False, consecutive=0))
    assert not out[0] and 'disagree' in out[1]


def test_interp_xy():
    h = [(0.0, 0.0, 0.0), (1.0, 2.0, 4.0)]
    assert c.interp_xy(h, 0.5) == (1.0, 2.0)
    assert c.interp_xy(h, 2.0) is None and c.interp_xy([], 0) is None
    assert c.interp_xy(h, 1.2, 0.3) == (2.0, 4.0) and c.interp_xy(h, 1.5, 0.3) is None      # newest sample a little old: clamped


def test_submaps_written_in_the_leg_kilo_layout(tmp_path):
    w = c.SubmapWriter(tmp_path / 'runtime', max_scans=3, min_points=1)
    rng = np.random.default_rng(0)
    R = Rz(math.radians(20))
    for i in range(7):
        p = np.array([0.5 * i, 0.0, 0.3])
        pts = rng.uniform(-1, 1, (50, 3)) + p                    # world points around the dog
        w.add(10.0 + i * 0.3, R, p, pts)
    w.close()
    rows = list(csv.DictReader(open(tmp_path / 'runtime' / 'submaps.csv')))
    assert [int(r['submap_id']) for r in rows] == [0, 1, 2]                 # 3 + 3 + 1 scans
    assert (tmp_path / 'runtime' / 'submap_0.pcd').is_file()
    frames = list(csv.DictReader(open(tmp_path / 'runtime' / 'frontend_frames.csv')))
    assert len(frames) == 7 and float(frames[3]['tx']) == 1.5
    # the same arithmetic as tools/run_to_2d_map.py (pw = p @ R.T + t) puts the points back where they were
    r0 = rows[0]
    P = c.read_pcd_xyz(tmp_path / 'runtime' / 'submap_0.pcd')
    Rw = c.quat_to_R(*(float(r0['backend_q' + a]) for a in 'xyzw'))
    tw = np.array([float(r0['backend_t' + a]) for a in 'xyz'])
    world = P @ Rw.T + tw
    assert world[:, 0].min() > -1.01 and world[:, 0].max() < 2.01          # inside the first three scans' area
    n = c.build_global_map(tmp_path / 'runtime', tmp_path / 'g' / 'global_map.pcd')
    assert n > 0 and (tmp_path / 'g' / 'global_map.pcd').is_file()


def test_run_to_2d_map_reads_the_bridge_files(tmp_path):
    """tools/run_to_2d_map.py's loader must read our plain binary pcd (it used to read only Leg-KILO's compressed one)."""
    import importlib.util
    import pathlib
    spec = importlib.util.spec_from_file_location('r2m', pathlib.Path(__file__).resolve().parents[3] / 'tools' / 'run_to_2d_map.py')
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    P = np.random.default_rng(2).uniform(-3, 3, (100, 3)).astype(np.float32)
    c.write_pcd_xyz(tmp_path / 'a.pcd', P)
    assert np.allclose(m.load_xyz(str(tmp_path / 'a.pcd')), P, atol=1e-6)
