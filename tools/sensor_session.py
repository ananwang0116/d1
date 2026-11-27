#!/usr/bin/env python3
"""Own and supervise only v5's two isolated, non-motion sensor adapters."""
import fcntl
import os
from pathlib import Path
import signal
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parent.parent
STOP = False

def on_signal(signum, frame):
    global STOP
    STOP = True


def stop_children(children):
    # Each child is a session leader created by this process. Only signal while
    # Popen proves its leader is still our child, avoiding stale PID files.
    for sig, grace in ((signal.SIGINT, 4), (signal.SIGTERM, 3), (signal.SIGKILL, 2)):
        live = [p for p in children if p.poll() is None]
        for p in live:
            try:
                os.killpg(p.pid, sig)
            except ProcessLookupError:
                pass
        deadline = time.monotonic() + grace
        while live and time.monotonic() < deadline:
            live = [p for p in live if p.poll() is None]
            if live:
                time.sleep(0.05)
    return [p.pid for p in children if p.poll() is None]


def main():
    import rclpy
    from rclpy.node import Node
    from rclpy.qos import qos_profile_sensor_data
    from rclpy.signals import SignalHandlerOptions
    from sensor_msgs.msg import Imu, PointCloud2

    lockpath = Path(tempfile.gettempdir()) / ('wganavi-sensors-' + str(os.getuid()) + '.lock')
    lock = open(lockpath, 'a+', encoding='utf-8')
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError:
        print('已有本用户的 wganavi 传感器检查在运行。', file=sys.stderr)
        lock.close()
        return 2
    children = []
    node = None
    result = 1
    for sig in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP):
        signal.signal(sig, on_signal)
    try:
        rclpy.init(args=[], signal_handler_options=SignalHandlerOptions.NO)
        node = Node('wganavi_sensor_health')
        # Give graph discovery a chance to report existing project publishers.
        deadline = time.monotonic() + 2.0
        while not STOP and time.monotonic() < deadline:
            rclpy.spin_once(node, timeout_sec=0.1)
        if STOP:
            raise RuntimeError('用户已取消')
        for topic in ('/dev_imu', '/dev_lidar_cloud'):
            if node.count_publishers(topic):
                raise RuntimeError(topic + ' 已有发布者，拒绝启动重复传感器适配')
        for path in ('front_lidar/front_cloud.py', 'body_imu/body_imu.py'):
            args = [sys.executable, str(ROOT / 'drivers' / path)]
            children.append(subprocess.Popen(args, start_new_session=True))
            print('本次进程：%s pid=%d' % (path, children[-1].pid), flush=True)
        last = {'imu': None, 'lidar': None}
        count = {'imu': 0, 'lidar': 0}
        def got(kind, message):
            expected = 'v5_body_imu' if kind == 'imu' else 'v5_front_ground'
            if message.header.frame_id == expected and (kind != 'lidar' or message.width * message.height > 0):
                last[kind] = time.monotonic()
                count[kind] += 1
        subs = [node.create_subscription(Imu, '/dev_imu', lambda m: got('imu', m), qos_profile_sensor_data),
                node.create_subscription(PointCloud2, '/dev_lidar_cloud', lambda m: got('lidar', m), qos_profile_sensor_data)]
        start = time.monotonic()
        announced = False
        last_report = start
        print('已启动传感器验证；等待前雷达和机身 IMU，Ctrl+C 结束。', flush=True)
        while not STOP:
            rclpy.spin_once(node, timeout_sec=0.1)
            now = time.monotonic()
            if any(p.poll() is not None for p in children):
                raise RuntimeError('传感器适配进程提前退出')
            if not announced and all(last.values()):
                announced = True
                print('READY：两路均已收到数据；当前仅传感器检查，不控制机器狗。', flush=True)
            if not announced and now-start > 15:
                raise RuntimeError('15 秒内未收到两路数据')
            if announced and any(now - last[k] > 3 for k in last):
                raise RuntimeError('传感器输出超过 3 秒未更新')
            if now-last_report >= 30:
                print('运行中：IMU=%d 雷达=%d' % (count['imu'], count['lidar']), flush=True)
                last_report = now
        result = 0
    except Exception as exc:
        print('传感器检查失败：' + str(exc), file=sys.stderr, flush=True)
    finally:
        if node:
            node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()
        remaining = stop_children(children)
        if remaining:
            print('未能结束本次进程：' + str(remaining), file=sys.stderr, flush=True)
            result = 1
        else:
            print('本次传感器进程已退出。', flush=True)
        lock.close()  # Keep the harmless lock inode: unlinking can break flock exclusivity.
    return result

if __name__ == '__main__':
    sys.exit(main())
