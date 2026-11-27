#!/usr/bin/env python3
"""Attach to the owner's already-running LIO-SAM; never launch/change/stop his sensor chain or algorithm.

External names stay /mid360/* and /lio_sam/*. A verified attachment.json identifies the mapper, actual params and the adapter's
axis rotation. Convert its sensor-origin poses to base, then rebase to our join pose. Publish /loc_slam_odom plus the unchanged
/kilo_odom compatibility input, so loc_pose / perception / motion / tasks keep their interfaces. Global and incremental poses
are paired by stamp: navigation uses the continuous incremental estimate; the global start is retained for corrected map export.
Our TF transport is isolated from the external public TF. Perception still reads our RAW /dev_lidar_cloud, with the same body mask.
On map shutdown the export child requests /lio_sam/save_map into a fresh directory in OUR run, converts the corrected cloud and
keyframe trajectory into the existing kilo/runtime layout, and writes a verified completion marker. External processes remain alive.
A changed source process latches the attachment invalid. A saved map is the owner's entire current mapping session, not just the
period we observed; taught-route export is disabled until its trajectory can be corrected with the map.
"""
import collections
import csv
import json
import os
import signal
import subprocess
import sys
import time
from pathlib import Path

import numpy as np
from nav_msgs.msg import Odometry

from go2_msgs.msg import DevState
from go2_common import names
from go2_common.events import RUN_DIR_ENV, append_event_line, format_event
from go2_common.node import Go2Node, SENSOR_QOS, spin
from go2_loc import lio_core

LIO_ODOM = names.LIO_ODOM_IN
KILO_WORLD, KILO_BASE = 'kilo_world', 'kilo_base'  # downstream compatibility frame names


def valid_pose(m):
    q, p = m.pose.pose.orientation, m.pose.pose.position
    a = np.array([p.x, p.y, p.z, q.x, q.y, q.z, q.w])
    return bool(np.isfinite(a).all() and np.linalg.norm(a[3:]) > .5)


class LioBridge(Go2Node):
    def __init__(self):
        super().__init__('lio_bridge', 'loc')
        p = self.declare_parameter
        attachment_file = str(p('attachment_file', '').value)
        self.mode = str(p('mode', 'map').value)
        if not attachment_file:
            raise RuntimeError('lio_bridge requires a verified external attachment_file; start via go2.launch.py slam:=liosam')
        self.attachment = json.loads(Path(attachment_file).read_text())
        self.external_fault = False
        self.global_poses, self.pending_odom = collections.OrderedDict(), collections.OrderedDict()
        self.last_processed_ns = -1
        self.global_rebase = lio_core.Rebase()
        self.guard = lio_core.Guard(
            z_limit_m=float(p('z_limit_m', 1.0).value), max_vz_mps=float(p('max_vz_mps', 0.3).value),
            vertical_step_m=float(p('vertical_step_m', 0.3).value),
            max_tilt_deg=float(p('max_tilt_deg', 45.0).value), window_s=float(p('window_s', 3.0).value),
            disagree_abs_m=float(p('disagree_abs_m', 0.8).value), disagree_rel=float(p('disagree_rel', 0.6).value),
            disagree_hold_s=float(p('disagree_hold_s', 1.5).value), degen_hold_s=float(p('degen_hold_s', 0.0).value),
            min_corr=int(p('min_correspondences', 200).value), consec=int(p('max_consecutive_rejections', 3).value),
            recover_s=float(p('recover_s', 3.0).value))
        self.conv = lio_core.BaseFromLidar(self.attachment['R_base_sensor'], self.attachment['t_base_sensor'])
        self.rebase = lio_core.Rebase()
        self.ok, self.reasons, self.bad_events, self.diverged = False, [], 0, False
        self.n_pose = self.n_withheld = 0
        self.stats_t, self.stats_pose = time.monotonic(), 0
        self.first = True
        run = os.environ.get(RUN_DIR_ENV, '')
        self.runtime = Path(run) / 'kilo' / 'runtime' if run else None
        self.trace_file = None
        self.trace = None
        if run:
            (Path(run) / 'lio').mkdir(parents=True, exist_ok=True)
            self.trace_file = (Path(run) / 'lio' / 'pose_trace.csv').open('w', buffering=1)
            self.trace = csv.writer(self.trace_file)
            self.trace.writerow(['stamp_s', 'receive_s', 'latency_s', 'x_m', 'y_m', 'z_m', 'roll_rad', 'pitch_rad', 'yaw_rad',
                                 'accepted', 'reasons', 'degenerate', 'correspondences', 'min_eigen_norm', 'degen_dims',
                                 'rotation_diff_deg', 'rejected', 'consecutive', 'pose_dt_s', 'dz_m', 'vertical_limit_m',
                                 'lio_travel_m', 'dog_travel_m'])
        self.create_subscription(Odometry, LIO_ODOM, self.on_odom, SENSOR_QOS)
        self.create_subscription(Odometry, names.LIO_GLOBAL_ODOM_IN, self.on_global, SENSOR_QOS)
        self.create_timer(.5, self.check_external_source)
        self.create_subscription(DevState, names.DEV_STATE, self.on_dog, SENSOR_QOS)
        self.pub = self.create_publisher(Odometry, names.KILO_ODOM, SENSOR_QOS)
        self.slam_pub = self.create_publisher(Odometry, names.LOC_SLAM_ODOM, SENSOR_QOS)
        self.create_timer(10.0, self.stats)
        self.event('START', backend='external_lio_sam', odom_in=LIO_ODOM, out=names.LOC_SLAM_ODOM,
                   compatibility_out=names.KILO_ODOM, map_source='external_corrected_export')

    # -- inputs
    def on_dog(self, m):
        self.guard.add_dog(m.header.stamp.sec + m.header.stamp.nanosec * 1e-9, m.position_m[0], m.position_m[1])

    def on_odom(self, m):
        if m.header.frame_id != self.attachment['pose_frame'] or not valid_pose(m):
            self.warn_throttled('external_frame', 'external LIO pose frame differs from attachment; withholding')
            return
        ns = m.header.stamp.sec * 10**9 + m.header.stamp.nanosec
        self.pending_odom[ns] = m
        while len(self.pending_odom) > 10:
            self.pending_odom.popitem(last=False)
        self.drain_odom()

    def on_global(self, m):
        if m.header.frame_id != self.attachment['pose_frame'] or not valid_pose(m):
            return
        ns = m.header.stamp.sec * 10**9 + m.header.stamp.nanosec
        self.global_poses[ns] = m
        while len(self.global_poses) > 10:
            self.global_poses.popitem(last=False)
        self.drain_odom()

    def drain_odom(self):
        for ns in sorted(set(self.pending_odom) & set(self.global_poses)):
            m, glob = self.pending_odom.pop(ns), self.global_poses[ns]
            if ns <= self.last_processed_ns:
                continue
            self.last_processed_ns = ns
            if not self.global_rebase.ready:
                q, p = glob.pose.pose.orientation, glob.pose.pose.position
                R, P = self.conv.base_pose(lio_core.quat_to_R(q.x, q.y, q.z, q.w), np.array([p.x, p.y, p.z]))
                self.global_rebase.set_origin(R, P)
                if self.runtime:
                    (self.runtime.parent.parent/'lio/global_origin.json').write_text(json.dumps({
                        'yaw0': self.global_rebase.yaw0, 'p0': self.global_rebase.p0.tolist(), 'stamp_ns': ns}))
            self.process_odom(m)

    def check_external_source(self):
        pid = self.attachment['external_mapper_pid']
        try:
            current = Path(f'/proc/{pid}/stat').read_text().rsplit(')', 1)[1].split()[19]
            alive = current == self.attachment['mapper_start_ticks']
        except OSError:
            alive = False
        if not alive and not self.external_fault:
            self.external_fault, self.ok = True, False
            self.event('LIO_SOURCE_CHANGED', reason='external mapper exited or restarted; restart our bridge with a new origin')

    def process_odom(self, m):
        if self.external_fault:
            return
        t = m.header.stamp.sec + m.header.stamp.nanosec * 1e-9
        q, pp = m.pose.pose.orientation, m.pose.pose.position
        R_wl = lio_core.quat_to_R(q.x, q.y, q.z, q.w)
        p_wl = np.array([pp.x, pp.y, pp.z])
        if not np.isfinite(p_wl).all():
            return
        R, p = self.conv.base_pose(R_wl, p_wl)
        if not self.rebase.ready:
            self.rebase.set_origin(R, p)
            roll, pitch = lio_core.roll_pitch_of(R)
            tilted = bool(max(abs(roll), abs(pitch)) > np.radians(10))
            self.event('LIO_FIRST', roll_deg=float(np.degrees(roll)), pitch_deg=float(np.degrees(pitch)), tilted=bool(tilted))
            if tilted:
                self.get_logger().warn('[loc] LIO-SAM starts with the dog tilted > 10 deg: wrong IMU/lidar extrinsic (geometry.yaml mid360_*) '
                                       'or the dog was not standing level at the start; the map will be tilted')
        R, p = self.rebase.pose(R, p)
        c = m.pose.covariance
        health = dict(degenerate=c[0] >= 0.5, correspondences=int(c[3]), rejected=c[6] >= 0.5, consecutive=int(c[7]))
        ok, reasons = self.guard.update(t, p[0], p[1], p[2], R, health)
        if self.trace is not None:
            roll, pitch = lio_core.roll_pitch_of(R)
            n = self.guard.numbers
            received = time.time()
            self.trace.writerow([t, received, received - t, *p, roll, pitch, lio_core.yaw_of(R), int(ok), ','.join(reasons),
                                 int(health['degenerate']), health['correspondences'], c[1], c[2], c[5],
                                 int(health['rejected']), health['consecutive'],
                                 *[n.get(k, float('nan')) for k in ('pose_dt_s', 'dz_m', 'vertical_limit_m', 'lio_travel_m', 'dog_travel_m')]])
        self.n_pose += 1
        self.stats_pose += 1
        if ok != self.ok or (not ok and reasons != self.reasons and reasons != ['recovering']):
            self.state_change(ok, reasons, health)
        self.ok, self.reasons = ok, reasons
        if self.guard.latched and not self.diverged:
            self.diverged = True
            self.event('LIO_DIVERGED', why=self.guard.latched, z_m=float(p[2]), vz_mps=self.guard.numbers.get('vz', float('nan')))
            self.get_logger().error('[loc] LIO-SAM diverged (height left the floor): its pose is withheld for good. Stop, put the dog down '
                                    'standing still and restart the stack; the map of this run is bent from this moment')
        if not ok:
            self.n_withheld += 1
            return
        o = Odometry()
        o.header.stamp, o.header.frame_id, o.child_frame_id = m.header.stamp, KILO_WORLD, KILO_BASE
        o.pose.pose.position.x, o.pose.pose.position.y, o.pose.pose.position.z = map(float, p)
        qx, qy, qz, qw = lio_core.R_to_quat(R)
        o.pose.pose.orientation.x, o.pose.pose.orientation.y, o.pose.pose.orientation.z, o.pose.pose.orientation.w = qx, qy, qz, qw
        self.pub.publish(o)
        self.slam_pub.publish(o)               # canonical loc_ name; keep legacy input for unchanged loc_pose/downstream

    def state_change(self, ok, reasons, health):
        n = self.guard.numbers
        fields = dict(reasons=','.join(reasons) or 'none', degenerate=health['degenerate'], correspondences=health['correspondences'],
                      rejected=health['rejected'], consecutive=health['consecutive'],
                      vz_mps=n.get('vz', float('nan')), lio_travel_m=n.get('lio_travel_m', float('nan')),
                      dog_travel_m=n.get('dog_travel_m', float('nan')))
        if ok:
            self.event('LIO_OK', **fields)
        else:
            self.bad_events += 1
            self.event('LIO_BAD', **fields)
            self.warn_throttled('lio_bad', f'LIO-SAM pose withheld ({",".join(reasons)}): loc_pose reports LOST until it is clean for '
                                           f'{self.guard.recover_s:.0f} s; if it does not recover, stop and restart with the dog standing still')

    def stats(self):
        now = time.monotonic()
        rate = self.stats_pose / max(now - self.stats_t, 1e-3)
        self.stats_t, self.stats_pose = now, 0
        self.event('LIO_STATS', pose_hz=rate, withheld=self.n_withheld, bad_events=self.bad_events,
                   map_source='external_corrected_export', ok=self.ok)
        if rate < 1.0:
            self.warn_throttled('no_lio', 'no pose from LIO-SAM (its nodes running? IMU and cloud arriving? see launch.log)')

    def on_shutdown(self):
        """Detach only our bridge. The external mapper must remain alive until its map export completes."""
        if self.runtime:
            self.check_external_source()
            if self.mode == 'map':
                self.export_external_map()
        if self.trace_file:
            self.trace_file.close()

    def _save_result(self, success, **fields):
        import json
        out = self.runtime.parent.parent / 'lio' / 'save_result.json'
        tmp = out.with_suffix('.tmp')
        tmp.write_text(json.dumps(dict(success=bool(success), **fields)))
        tmp.replace(out)                 # completion marker only after files are fully written

    def export_external_map(self):
        """The external mapper remains RUNNING. Request its corrected map into a fresh directory in our run only."""
        old = signal.signal(signal.SIGINT, signal.SIG_IGN)
        try:
            if self.external_fault or not self.global_rebase.ready or self.guard.latched:
                raise RuntimeError('external source changed/diverged or had no paired origin; refusing an untrusted map')
            root = Path(self.attachment['owner_root'])/'install/lio_sam'
            env = os.environ.copy()
            py = root/'local/lib'/f'python{sys.version_info.major}.{sys.version_info.minor}'/'dist-packages'
            env['PYTHONPATH'] = str(py) + ':' + env.get('PYTHONPATH', '')
            env['LD_LIBRARY_PATH'] = str(root/'lib') + ':' + env.get('LD_LIBRARY_PATH', '')
            run = self.runtime.parent.parent
            result = subprocess.run([sys.executable, '-m', 'go2_loc.lio_export', '--run', str(run)], env=env,
                                    capture_output=True, text=True, timeout=35)
            self.check_external_source()
            if self.external_fault:
                raise RuntimeError('external source exited/restarted during export; map origin is no longer verified')
            if result.returncode:
                raise RuntimeError((result.stdout + result.stderr)[-600:])
            line = format_event('loc', 'LIO_SAVED', dict(source='external_corrected_export', result=result.stdout.strip()))
            print(line, flush=True);append_event_line(line)
        except Exception as e:
            self._save_result(False, error=f'{type(e).__name__}: {e}')
            print(f'[loc] LIO_SAVED failed: {e}', flush=True)
        finally:
            signal.signal(signal.SIGINT, old)


def main():
    spin(LioBridge)


if __name__ == '__main__':
    main()
