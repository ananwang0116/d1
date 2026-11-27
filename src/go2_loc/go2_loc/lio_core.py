"""lio_core: the maths and the judgement of the LIO-SAM bridge, without ROS (tested offline: test/test_lio_core.py).

LIO-SAM (the board owner's build, started by `go2.launch.py slam:=liosam`) estimates the pose of the LIDAR frame. Everything the
rest of the stack knows is about the dog's `base`. This module
- turns lidar poses into base poses with OUR geometry.yaml (never the owner's mounting numbers; his adapter is not used at all),
- re-bases them so the world starts where the dog stood at launch with heading 0 (same as Leg-KILO's world, so maps, loc_align and
  the web console do not care which SLAM ran),
- judges whether the estimate may be used (Guard) and
- cuts the registered scans into submaps in the SAME files Leg-KILO writes (SubmapWriter), so tools/run_to_2d_map.py and
  tools/finish_map.py work unchanged.
"""
import collections
import csv
import math
from pathlib import Path

import numpy as np


# ---------------------------------------------------------------- rotations
def quat_to_R(x, y, z, w):
    n = math.sqrt(x * x + y * y + z * z + w * w) or 1.0
    x, y, z, w = x / n, y / n, z / n, w / n
    return np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
                     [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
                     [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])


def R_to_quat(R):
    """-> (x, y, z, w)."""
    t = R[0, 0] + R[1, 1] + R[2, 2]
    if t > 0:
        s = math.sqrt(t + 1.0) * 2
        return ((R[2, 1] - R[1, 2]) / s, (R[0, 2] - R[2, 0]) / s, (R[1, 0] - R[0, 1]) / s, 0.25 * s)
    i = int(np.argmax([R[0, 0], R[1, 1], R[2, 2]]))
    j, k = (i + 1) % 3, (i + 2) % 3
    s = math.sqrt(R[i, i] - R[j, j] - R[k, k] + 1.0) * 2
    q = [0.0, 0.0, 0.0]
    q[i] = 0.25 * s
    q[j] = (R[j, i] + R[i, j]) / s
    q[k] = (R[k, i] + R[i, k]) / s
    return (q[0], q[1], q[2], (R[k, j] - R[j, k]) / s)


def yaw_of(R) -> float:
    return math.atan2(R[1, 0], R[0, 0])


def roll_pitch_of(R):
    """Roll about x, pitch about y of R = Rz Ry Rx (the usual ZYX convention)."""
    return math.atan2(R[2, 1], R[2, 2]), math.asin(max(-1.0, min(1.0, -R[2, 0])))


def Rz(a):
    c, s = math.cos(a), math.sin(a)
    return np.array([[c, -s, 0], [s, c, 0], [0, 0, 1.0]])


# ---------------------------------------------------------------- geometry
def lio_extrinsics(R_bl, t_bl):
    """LIO-SAM's extrinsic parameters from the lidar's pose in `base` (geometry.yaml): R_bl = columns are the lidar axes in base,
    t_bl = lidar origin in base. The IMU is the dog's (frame `base`).
      extrinsicRot  : IMU vector -> lidar axes (acc, gyro):            R_lb = R_bl^T
      extrinsicRPY  : IMU orientation -> lidar orientation:            q_world_lidar = q_world_imu * R_bl
      extrinsicTrans: IMU origin seen from the lidar, in lidar axes:  -R_bl^T t_bl
    Consumer: imuPreintegration.cpp computes world_imu = world_lidar.compose(Pose3(I, extrinsicTrans)).
    Returns (trans[3], rot[9], rpy[9]) as flat lists, row-major."""
    R_bl = np.asarray(R_bl, float).reshape(3, 3)
    t_bl = np.asarray(t_bl, float).reshape(3)
    return list(-R_bl.T @ t_bl), list(R_bl.T.reshape(9)), list(R_bl.reshape(9))


class BaseFromLidar:
    """T_world_base from T_world_lidar:  R_wb = R_wl R_bl^T,  p_wb = p_wl + R_wl p_lb  with p_lb = -R_bl^T t_bl."""

    def __init__(self, R_bl, t_bl):
        self.R_bl = np.asarray(R_bl, float).reshape(3, 3)
        self.p_lb = -self.R_bl.T @ np.asarray(t_bl, float).reshape(3)

    def base_pose(self, R_wl, p_wl):
        R_wl = np.asarray(R_wl, float)
        return R_wl @ self.R_bl.T, np.asarray(p_wl, float) + R_wl @ self.p_lb


class Rebase:
    """World starts where the dog stood at the first accepted sample, heading 0. Only x, y and yaw are removed: roll, pitch and z
    keep their meaning (z = height gained since the start)."""

    def __init__(self):
        self.yaw0, self.p0 = None, None

    @property
    def ready(self):
        return self.yaw0 is not None

    def set_origin(self, R, p):
        self.yaw0, self.p0 = yaw_of(R), np.asarray(p, float).copy()

    def pose(self, R, p):
        Q = Rz(-self.yaw0)
        return Q @ R, Q @ (np.asarray(p, float) - self.p0)

    def points(self, P):
        return (np.asarray(P, float) - self.p0) @ Rz(-self.yaw0).T


# ---------------------------------------------------------------- judgement
def interp_xy(hist, t, slack_s=0.0):
    """Position at time t from a time-ordered list of (t, x, y); None when t is outside it by more than slack_s (then the nearest end
    is used: the dog's newest sample is usually a few ms older than the lidar stamp it is compared with)."""
    if len(hist) < 2:
        return None
    if t < hist[0][0]:
        return (hist[0][1], hist[0][2]) if hist[0][0] - t <= slack_s else None
    if t > hist[-1][0]:
        return (hist[-1][1], hist[-1][2]) if t - hist[-1][0] <= slack_s else None
    lo, hi = 0, len(hist) - 1
    while hi - lo > 1:
        mid = (lo + hi) // 2
        if hist[mid][0] <= t:
            lo = mid
        else:
            hi = mid
    t0, x0, y0 = hist[lo]
    t1, x1, y1 = hist[hi]
    f = 0.0 if t1 <= t0 else (t - t0) / (t1 - t0)
    return x0 + f * (x1 - x0), y0 + f * (y1 - y0)


class Guard:
    """Decides, sample by sample, whether LIO-SAM's pose may be handed to loc_pose. It never "repairs" a pose: a bad one is withheld
    (loc_pose then says LOST: kilo_stale) and a good one returns only after `recover_s` of clean samples.

    Inputs LIO-SAM's own health fields (odometry_incremental pose.covariance, the owner's build): [0] degenerate, [3] correspondences,
    [6] registration rejected, [7] consecutive rejections. Reasons (a sample can have several):
      rejected     LIO-SAM refused this scan's registration (its own sanity gate), or `consec` rejections in a row
      degenerate   the Hessian says the scan constrains < 6 directions, for degen_hold_s (default 0: withhold even one weak frame)
      few_points   fewer than min_corr correspondences, continuously for degen_hold_s (the owner's checks do not cover this path)
      vertical     height moved more than vertical_step_m + max_vz_mps * min(dt, 0.5 s) away from the last ACCEPTED pose (the dt allowance is capped so a stall cannot hide a jump): LATCHES, see below
      z_range      |z| above z_limit_m since the start (this stack has no stairs in its 2D map): LATCHES
    A latched reason ("diverged") is never cleared: a pose that left the floor by metres while the dog stands on it is wrong for good
    (real run 2026-11-09 `..._072831_map`: after a 2.3 s stall LIO-SAM's z jumped to -2.82 m and stayed there; the first version of this
    guard let it "recover" because the later samples agreed with the new wrong height). Only a restart with the dog standing still clears it.
      tilt         the dog's body (not the lidar) tilted more than max_tilt_deg: a standing dog does not
      disagree     over window_s the lidar-based travel differs from the dog's own odometry (/dev_state.position_m) by more than
                   max(disagree_abs_m, disagree_rel * travel) for disagree_hold_s: the cross-check that does not depend on LIO-SAM's
                   own bookkeeping (the dog's legs do not drift while the lidar slides along a corridor)
    Planar jump speed is NOT checked here: loc_pose's PoseFilter does that for both SLAMs."""

    def __init__(self, z_limit_m=1.0, max_vz_mps=0.3, vertical_step_m=0.3, max_tilt_deg=45.0, window_s=3.0, disagree_abs_m=0.8, disagree_rel=0.6,
                 disagree_hold_s=1.5, degen_hold_s=0.0, min_corr=200, consec=3, recover_s=3.0,
                 vertical_dt_cap_s=0.5):
        self.z_limit_m, self.max_vz_mps, self.max_tilt_rad = z_limit_m, max_vz_mps, math.radians(max_tilt_deg)
        self.vertical_step_m = vertical_step_m
        self.vertical_dt_cap_s = vertical_dt_cap_s  # no extra jump allowance just because no pose arrived for seconds
        self.latched = None                      # 'vertical' | 'z_range' once the estimate has left the floor
        self.window_s, self.disagree_abs_m, self.disagree_rel = window_s, disagree_abs_m, disagree_rel
        self.disagree_hold_s, self.degen_hold_s, self.min_corr, self.consec, self.recover_s = disagree_hold_s, degen_hold_s, min_corr, consec, recover_s
        self.lio = collections.deque()           # (t, x, y) every sample, for the window
        self.dog = collections.deque()           # (t, x, y) the dog's own odometry
        self.last = None                         # (t, z) of the last ACCEPTED pose
        self.since = {}                          # reason -> first time it was seen continuously
        self.bad_until = -1e9
        self.reasons = []
        self.numbers = {}

    def add_dog(self, t, x, y):
        if self.dog and t <= self.dog[-1][0]:
            return
        self.dog.append((t, x, y))
        while self.dog and t - self.dog[0][0] > self.window_s + 5:
            self.dog.popleft()

    def _held(self, name, cond, t, hold_s):
        if not cond:
            self.since.pop(name, None)
            return False
        self.since.setdefault(name, t)
        return t - self.since[name] >= hold_s

    def update(self, t, x, y, z, R, health):
        """-> (ok, reasons). health: dict(degenerate, correspondences, rejected, consecutive)."""
        if self.latched:
            return False, ['diverged:' + self.latched]
        reasons = []
        if health.get('rejected') or health.get('consecutive', 0) >= self.consec:
            reasons.append('rejected')
        if self._held('degenerate', bool(health.get('degenerate')) and not health.get('rejected'), t, self.degen_hold_s):
            reasons.append('degenerate')
        corr = health.get('correspondences', 0)
        if self._held('few_points', 0 < corr < self.min_corr, t, self.degen_hold_s):
            reasons.append('few_points')
        if self.last is not None and t > self.last[0]:
            dz = abs(z - self.last[1])
            self.numbers['vz'] = dz / (t - self.last[0])
            self.numbers.update(dz_m=dz, pose_dt_s=t - self.last[0],
                                vertical_limit_m=self.vertical_step_m + self.max_vz_mps * min(t - self.last[0], self.vertical_dt_cap_s))
            if dz > self.numbers['vertical_limit_m']:
                reasons.append('vertical')
                self.latched = 'vertical'
        if abs(z) > self.z_limit_m:
            reasons.append('z_range')
            self.latched = self.latched or 'z_range'
        roll, pitch = roll_pitch_of(R)
        if max(abs(roll), abs(pitch)) > self.max_tilt_rad:
            reasons.append('tilt')
        self.lio.append((t, x, y))
        while self.lio and t - self.lio[0][0] > self.window_s + 5:
            self.lio.popleft()
        cond, ll, dd = False, None, None
        a, b = interp_xy(list(self.lio), t - self.window_s), (x, y)
        c, d = interp_xy(list(self.dog), t - self.window_s, 0.3), interp_xy(list(self.dog), t, 0.3)
        if a is not None and c is not None and d is not None:
            ll = math.hypot(b[0] - a[0], b[1] - a[1])
            dd = math.hypot(d[0] - c[0], d[1] - c[1])
            cond = abs(ll - dd) > max(self.disagree_abs_m, self.disagree_rel * max(ll, dd))
            self.numbers.update(lio_travel_m=ll, dog_travel_m=dd)
        if self._held('disagree', cond, t, self.disagree_hold_s):
            reasons.append('disagree')
        if not reasons:
            self.last = (t, z)
        if reasons:
            self.bad_until = t + self.recover_s
        ok = not reasons and t >= self.bad_until
        self.reasons = reasons if reasons else ([] if ok else ['recovering'])
        return ok, self.reasons


# ---------------------------------------------------------------- submaps
PCD_HEADER = ('# .PCD v0.7 - Point Cloud Data file format\nVERSION 0.7\nFIELDS x y z\nSIZE 4 4 4\nTYPE F F F\nCOUNT 1 1 1\n'
              'WIDTH {n}\nHEIGHT 1\nVIEWPOINT 0 0 0 1 0 0 0\nPOINTS {n}\nDATA binary\n')


def write_pcd_xyz(path, P):
    P = np.ascontiguousarray(P, dtype=np.float32).reshape(-1, 3)
    with open(path, 'wb') as f:
        f.write(PCD_HEADER.format(n=len(P)).encode())
        f.write(P.tobytes())


def voxel_downsample(P, leaf):
    if len(P) == 0:
        return P
    key = np.floor(P / leaf).astype(np.int64)
    _, idx = np.unique(key, axis=0, return_index=True)
    return P[np.sort(idx)]


SUBMAP_HEADER = ['submap_id', 'pcd_path', 'frontend_tx', 'frontend_ty', 'frontend_tz', 'frontend_qx', 'frontend_qy', 'frontend_qz',
                 'frontend_qw', 'backend_tx', 'backend_ty', 'backend_tz', 'backend_qx', 'backend_qy', 'backend_qz', 'backend_qw']
FRAME_HEADER = ['frame_id', 'timestamp', 'submap_id', 'is_keyframe', 'tx', 'ty', 'tz', 'qx', 'qy', 'qz', 'qw']


class SubmapWriter:
    """Cuts registered scans (points already in the re-based world) into submaps and writes them the way Leg-KILO does:
    <out>/submap_<i>.pcd (points in the submap's own frame = the base pose of its first scan), <out>/submaps.csv (that pose),
    <out>/frontend_frames.csv (every accepted pose: the walked path). Written as they happen, so a crash loses at most the open
    submap (Leg-KILO wrote its tables only at a clean exit). A new submap starts after max_scans scans, max_dist_m of travel or
    max_turn_deg of turning from the anchor. Each is voxel-thinned (voxel_m) and capped (max_points)."""

    def __init__(self, out_dir, max_scans=40, max_dist_m=2.5, max_turn_deg=60.0, voxel_m=0.05, max_points=80000, min_points=200):
        self.out = Path(out_dir)
        self.out.mkdir(parents=True, exist_ok=True)
        self.max_scans, self.max_dist_m, self.max_turn = max_scans, max_dist_m, math.radians(max_turn_deg)
        self.voxel_m, self.max_points, self.min_points = voxel_m, max_points, min_points
        self.anchor = None                      # (R, p)
        self.chunks, self.scans, self.index = [], 0, 0
        self.written = []                       # (index, n_points)
        self._submaps = open(self.out / 'submaps.csv', 'w', newline='')
        self._frames = open(self.out / 'frontend_frames.csv', 'w', newline='')
        csv.writer(self._submaps).writerow(SUBMAP_HEADER)
        csv.writer(self._frames).writerow(FRAME_HEADER)
        self.frame_id, self.last_frame_t = 0, -1e9

    def _new_submap_due(self, R, p):
        if self.anchor is None:
            return False
        dist = float(np.linalg.norm(np.asarray(p)[:2] - self.anchor[1][:2]))
        turn = abs(math.atan2(math.sin(yaw_of(R) - yaw_of(self.anchor[0])), math.cos(yaw_of(R) - yaw_of(self.anchor[0]))))
        return self.scans >= self.max_scans or dist >= self.max_dist_m or turn >= self.max_turn

    def add(self, t, R, p, points_world):
        """One registered scan with the base pose (R, p) it was taken at."""
        if self._new_submap_due(R, p):
            self.close_submap()
        if self.anchor is None:
            self.anchor = (np.array(R, float), np.array(p, float))
        local = (np.asarray(points_world, float) - self.anchor[1]) @ self.anchor[0]       # R^T (P - p)
        self.chunks.append(local.astype(np.float32))
        self.scans += 1
        if t - self.last_frame_t >= 0.2:
            qx, qy, qz, qw = R_to_quat(R)
            csv.writer(self._frames).writerow([self.frame_id, f'{t:.9f}', self.index, 0, *(f'{v:.9f}' for v in (*p, qx, qy, qz, qw))])
            self.frame_id += 1
            self.last_frame_t = t
            self._frames.flush()

    def close_submap(self):
        if self.anchor is None:
            return
        P = voxel_downsample(np.vstack(self.chunks), self.voxel_m) if self.chunks else np.zeros((0, 3), np.float32)
        if len(P) > self.max_points:
            P = P[np.random.default_rng(self.index).choice(len(P), self.max_points, replace=False)]
        if len(P) >= self.min_points:
            path = self.out / f'submap_{self.index}.pcd'
            write_pcd_xyz(path, P)
            R, p = self.anchor
            q = R_to_quat(R)
            row = [self.index, str(path)] + [f'{v:.9f}' for v in (*p, *q)] * 2
            csv.writer(self._submaps).writerow(row)
            self._submaps.flush()
            self.written.append((self.index, len(P)))
            self.index += 1
        self.anchor, self.chunks, self.scans = None, [], 0

    def close(self):
        self.close_submap()
        self._submaps.close()
        self._frames.close()


def build_global_map(runtime_dir, out_path, voxel_m=0.05):
    """Re-reads the written submaps and writes one cloud in the world frame (what the web page shows as the 3D map). -> point count."""
    runtime = Path(runtime_dir)
    parts = []
    with open(runtime / 'submaps.csv') as f:
        for r in csv.DictReader(f):
            P = read_pcd_xyz(r['pcd_path'])
            R = quat_to_R(*(float(r['backend_q' + a]) for a in 'xyzw'))
            t = np.array([float(r['backend_t' + a]) for a in 'xyz'])
            parts.append(P @ R.T + t)
    if not parts:
        return 0
    G = voxel_downsample(np.vstack(parts), voxel_m)
    Path(out_path).parent.mkdir(parents=True, exist_ok=True)
    write_pcd_xyz(out_path, G)
    return len(G)


def read_pcd_xyz(path):
    """Binary PCD xyz, including the owner's PCL files with extra intensity/pose fields."""
    f = read_pcd_fields(path)
    return np.column_stack([f[k] for k in ('x', 'y', 'z')]).astype(np.float64)


def read_pcd_fields(path):
    raw = Path(path).read_bytes()
    end = raw.index(b'DATA binary\n') + len(b'DATA binary\n')
    header = {l.split()[0]: l.split()[1:] for l in raw[:end].decode().splitlines() if l and not l.startswith('#')}
    fields, sizes, types = header['FIELDS'], list(map(int, header['SIZE'])), header['TYPE']
    counts = list(map(int, header.get('COUNT', ['1'] * len(fields))))
    formats = [('f' if t == 'F' else 'i' if t == 'I' else 'u') + str(s) for t, s in zip(types, sizes)]
    dt = np.dtype([(k, '<' + fmt, (c,)) if c > 1 else (k, '<' + fmt) for k, fmt, c in zip(fields, formats, counts)])
    a = np.frombuffer(raw[end:], dtype=dt, count=int(header['POINTS'][0]))
    return {k: a[k] for k in fields}


def rpy_rotation(roll, pitch, yaw):
    cr, sr, cp, sp, cy, sy = math.cos(roll), math.sin(roll), math.cos(pitch), math.sin(pitch), math.cos(yaw), math.sin(yaw)
    return np.array([[cy*cp, cy*sp*sr-sy*cr, cy*sp*cr+sy*sr],
                     [sy*cp, sy*sp*sr+cy*cr, sy*sp*cr-cy*sr], [-sp, cp*sr, cp*cr]])


def convert_external_map(export_dir, run, origin, R_base_sensor, t_base_sensor):
    """Convert the owner's LOOP-CORRECTED export, not a concatenation of uncorrected incremental scans.
    Files remain Leg-KILO-compatible: one global submap + the corrected keyframe body trajectory.
    """
    export_dir, run = Path(export_dir), Path(run)
    # 64 MiB packed PCL input ~4M XYZI points. Float64 transforms + voxel sorting can peak at several hundred MiB.
    # Refuse explicitly rather than silently truncate a map or exhaust the board; raise only after measuring board memory.
    if (export_dir/'GlobalMap.pcd').stat().st_size > 64 * 1024 * 1024:
        raise ValueError('external map exceeds the 64 MiB conversion budget; export a smaller segment')
    rb = Rebase();rb.yaw0 = float(origin['yaw0']);rb.p0 = np.asarray(origin['p0'])
    conv = BaseFromLidar(R_base_sensor, t_base_sensor)
    P = read_pcd_xyz(export_dir/'GlobalMap.pcd')
    P = P[np.isfinite(P).all(axis=1)]
    if not len(P):
        raise ValueError('external exported map contains no finite points')
    P = voxel_downsample(rb.points(P), .05)
    runtime = run/'kilo/runtime';runtime.mkdir(parents=True, exist_ok=True)
    write_pcd_xyz(runtime/'submap_0.pcd', P)
    ident = [0., 0., 0., 0., 0., 0., 1.]
    with (runtime/'submaps.csv').open('w', newline='') as f:
        w = csv.writer(f);w.writerow(SUBMAP_HEADER);w.writerow([0, str(runtime/'submap_0.pcd'), *ident, *ident])
    poses = read_pcd_fields(export_dir/'transformations.pcd')
    with (runtime/'frontend_frames.csv').open('w', newline='') as f:
        w = csv.writer(f);w.writerow(FRAME_HEADER)
        for i in range(len(poses['x'])):
            R, p = conv.base_pose(rpy_rotation(*(float(poses[k][i]) for k in ['roll', 'pitch', 'yaw'])),
                                  np.array([poses[k][i] for k in 'xyz']))
            R, p = rb.pose(R, p)
            w.writerow([i, float(poses['time'][i]), 0, 1, *p, *R_to_quat(R)])
    out = run/'kilo/kilo_lio/global_map/global_map.pcd';out.parent.mkdir(parents=True, exist_ok=True)
    write_pcd_xyz(out, P)
    return len(P)
