#!/usr/bin/env python3
"""per_scan: /dev_lidar_cloud -> /per_obstacle_scan, /per_map_scan, /per_free_scan (frame base_footprint, the cloud's stamp).

Rules in per_logic.py. Streaming: only the newest cloud is processed (queue depth 1); a cloud that arrives while the
previous one is still being processed replaces the waiting one, so lag never builds up. The base -> base_footprint
transform is the latest one (dev_bridge, 50 Hz; body attitude changes slowly), so no waiting for Leg-KILO's pose.
WARN SLOW when one cloud takes longer than slow_ms (throttled). End-to-end latency (cloud stamp -> scan arrival) and CPU
are measured from outside by tools/perf_probe.py, so nothing periodic is added to the graph.
"""
import array
import math
import time

import numpy as np
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy
from rclpy.time import Time
from sensor_msgs.msg import LaserScan, PointCloud2
from tf2_ros import Buffer, TransformListener, TransformException

from go2_common import names
from go2_common.node import Go2Node, SENSOR_QOS, spin
from go2_per import per_logic

LATEST_QOS = QoSProfile(reliability=ReliabilityPolicy.BEST_EFFORT, history=HistoryPolicy.KEEP_LAST, depth=1)


def quat_to_rot(q):
    x, y, z, w = q.x, q.y, q.z, q.w
    return np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
                     [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
                     [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])


class PerScan(Go2Node):
    def __init__(self):
        super().__init__('per_scan', 'per')
        self.cfg = dict(per_logic.DEFAULT_CFG)
        for k, v in per_logic.DEFAULT_CFG.items():
            self.cfg[k] = type(v)(self.declare_parameter(k, v).value)
        self.slow_ms = float(self.declare_parameter('slow_ms', 30.0).value)
        self.tf_buffer = Buffer()
        self.tf_listener = TransformListener(self.tf_buffer, self)
        self.create_subscription(PointCloud2, names.DEV_LIDAR_CLOUD, self.on_cloud, LATEST_QOS)
        self.obstacle_pub = self.create_publisher(LaserScan, names.PER_OBSTACLE_SCAN, SENSOR_QOS)
        self.map_pub = self.create_publisher(LaserScan, names.PER_MAP_SCAN, SENSOR_QOS)
        self.free_pub = self.create_publisher(LaserScan, names.PER_FREE_SCAN, SENSOR_QOS)
        self.plane = np.zeros(3)
        self.last_stamp_ns = None
        self.scan_period_s = float(self.declare_parameter('input_scan_period_s', 0.1).value)
        self.no_tf_reported = False
        self.event('START', cloud_in=names.DEV_LIDAR_CLOUD, obstacle_band_m=f"{self.cfg['obstacle_min_height_m']}-{self.cfg['obstacle_max_height_m']}", self_half_width_m=self.cfg['self_half_width_m'], self_sparse_extra_width_m=self.cfg['self_sparse_extra_width_m'])

    def on_cloud(self, msg):
        t0 = time.perf_counter()
        stamp_ns = msg.header.stamp.sec * 1000000000 + msg.header.stamp.nanosec
        if stamp_ns <= 0 or (self.last_stamp_ns is not None and stamp_ns <= self.last_stamp_ns):
            self.warn_throttled('old_cloud', 'Dropping zero, duplicate or backwards point-cloud timestamp')
            return
        try:
            tf = self.tf_buffer.lookup_transform(names.FRAME_BASE_FOOTPRINT, msg.header.frame_id, Time())
        except TransformException as e:
            if not self.no_tf_reported:
                self.event('NO_TF', frame=msg.header.frame_id, error=str(e)[:80])
                self.no_tf_reported = True
            return
        if self.no_tf_reported:
            self.event('TF_OK', frame=msg.header.frame_id)
            self.no_tf_reported = False
        if self.last_stamp_ns is not None:
            self.scan_period_s = (stamp_ns - self.last_stamp_ns) * 1e-9
        self.last_stamp_ns = stamp_ns
        offs = {f.name: f.offset for f in msg.fields}
        if not all(k in offs for k in 'xyz'):
            self.warn_throttled('fields', f'cloud without x/y/z fields: {list(offs)}')
            return
        pts = per_logic.cloud_xyz(bytes(msg.data), msg.point_step, (offs['x'], offs['y'], offs['z']), msg.width * msg.height)
        t = tf.transform.translation
        pts = per_logic.transform(pts, quat_to_rot(tf.transform.rotation), (t.x, t.y, t.z))
        plane = per_logic.ground_plane(pts)
        if np.any(plane):
            self.plane = plane
        rel = per_logic.relative_to_plane(pts, self.plane)
        obstacle, mapping, free = per_logic.scans(rel, self.geometry, self.cfg)
        for pub, ranges, rmin in ((self.obstacle_pub, obstacle, self.cfg['obstacle_min_range_m']),
                                  (self.map_pub, mapping, self.cfg['map_min_range_m']),
                                  (self.free_pub, free, 0.0)):
            pub.publish(self.scan_msg(msg.header.stamp, ranges, rmin))
        ms = (time.perf_counter() - t0) * 1e3
        if ms > self.slow_ms:
            self.warn_throttled('slow', f'SLOW cloud took {ms:.1f} ms (> {self.slow_ms} ms)')

    def scan_msg(self, stamp, ranges, range_min):
        s = LaserScan()
        s.header.stamp, s.header.frame_id = stamp, names.FRAME_BASE_FOOTPRINT
        n = len(ranges)
        s.angle_min, s.angle_increment = -math.pi, 2 * math.pi / n
        s.angle_max = s.angle_min + (n - 1) * s.angle_increment
        s.scan_time = self.scan_period_s
        s.range_min, s.range_max = float(range_min), float(self.cfg['max_range_m'])
        s.ranges = array.array('f', ranges.astype(np.float32).tobytes())
        return s


def main():
    spin(PerScan)


if __name__ == '__main__':
    main()
