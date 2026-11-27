#!/usr/bin/python3
# Usage: source ~/go2_v3/go2_env.sh; /usr/bin/python3 tools/perf_probe.py [seconds=15]      (read-only, while a stack runs)
# Measures, for the running go2_v3 stack:
#  - per topic: rate and end-to-end latency = arrival here - header.stamp (median / p95 / max). The stamp chain:
#    /dev_lidar_cloud is stamped on arrival in dev_bridge, so its latency = DDS->ROS transport; /per_obstacle_scan
#    keeps the cloud's stamp, so its latency = cloud transport + per_scan processing; /kilo_odom = + Leg-KILO.
#    (This probe is a Python subscriber itself: a few ms of the numbers are its own.)
#  - per process of the stack: CPU % of one core (from /proc, over the whole window) and RSS memory.
#  - GPU: nvidia-smi if present (utilisation, memory), else "no NVIDIA GPU / driver".
#  - load average and total CPU.
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

import numpy as np
import rclpy
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy
from nav_msgs.msg import Odometry, OccupancyGrid
from sensor_msgs.msg import Imu, LaserScan, PointCloud2

TOPICS = [('/dev_imu', Imu), ('/dev_lidar_cloud', PointCloud2), ('/per_obstacle_scan', LaserScan),
          ('/per_map_scan', LaserScan), ('/kilo_odom', Odometry), ('/loc_odom', Odometry), ('/per_nav_map', OccupancyGrid)]
PROC_KEYS = ('ros2 bag', 'dev_bridge', 'legkilo_node', 'loc_pose', 'loc_align', 'loc_map_check', 'per_scan', 'per_evidence',
             'mot_cmd_mux', 'mot_recover', 'safe_gate', 'task_executor', 'mot_nav', 'per_map', 'web_server',
             'robot_state_publisher', 'go2.launch.py')   # 'ros2 bag' first: its command line names topics like /mot_recover_cmd_vel
HZ = os.sysconf('SC_CLK_TCK')


def stack_procs():
    out = {}
    for p in Path('/proc').iterdir():
        if not p.name.isdigit():
            continue
        try:
            argv = [a.decode(errors='replace') for a in (p / 'cmdline').read_bytes().split(b'\0') if a]
        except OSError:
            continue
        if not argv:
            continue
        prog = argv[1] if Path(argv[0]).name.startswith('python') and len(argv) > 1 else argv[0]
        cmd = ' '.join(argv)
        if '/install/' not in prog and '/opt/ros/' not in prog:
            continue
        for k in PROC_KEYS:
            if k in cmd:
                out[int(p.name)] = k
                break
    return out


def cpu_ticks(pid):
    try:
        f = Path(f'/proc/{pid}/stat').read_text().rsplit(')', 1)[1].split()
        return int(f[11]) + int(f[12])
    except (OSError, IndexError):
        return None


def rss_mb(pid):
    try:
        for line in Path(f'/proc/{pid}/status').read_text().splitlines():
            if line.startswith('VmRSS:'):
                return int(line.split()[1]) / 1024
    except OSError:
        pass
    return float('nan')


def total_cpu():
    f = Path('/proc/stat').read_text().splitlines()[0].split()[1:]
    vals = list(map(int, f))
    return sum(vals), vals[3] + vals[4]


def main():
    seconds = float(sys.argv[1]) if len(sys.argv) > 1 else 15.0
    procs = stack_procs()
    if not procs:
        print('no go2_v3 stack process found: start one first')
        return 1
    t0 = {pid: cpu_ticks(pid) for pid in procs}
    tot0 = total_cpu()
    wall0 = time.monotonic()
    rclpy.init()
    node = rclpy.create_node('perf_probe')
    data = {t: [] for t, _ in TOPICS}
    be = QoSProfile(reliability=ReliabilityPolicy.BEST_EFFORT, history=HistoryPolicy.KEEP_LAST, depth=50)
    rel = QoSProfile(reliability=ReliabilityPolicy.RELIABLE, history=HistoryPolicy.KEEP_LAST, depth=5)
    rel.durability = rclpy.qos.DurabilityPolicy.TRANSIENT_LOCAL

    def cb(topic):
        def f(msg):
            now = node.get_clock().now().nanoseconds * 1e-9
            st = msg.header.stamp.sec + msg.header.stamp.nanosec * 1e-9
            data[topic].append((now, now - st))
        return f
    for topic, typ in TOPICS:
        node.create_subscription(typ, topic, cb(topic), rel if typ is OccupancyGrid else be)
    end = time.monotonic() + seconds
    while time.monotonic() < end:
        rclpy.spin_once(node, timeout_sec=0.05)
    node.destroy_node()
    rclpy.shutdown()
    wall = time.monotonic() - wall0
    tot1 = total_cpu()

    print(f'--- topics over {seconds:.0f} s (latency = arrival - stamp)')
    print(f'{"topic":22s} {"Hz":>7s} {"lat med ms":>11s} {"p95 ms":>8s} {"max ms":>8s}')
    for topic, _ in TOPICS:
        rows = data[topic]
        if len(rows) < 2:
            print(f'{topic:22s} {"-":>7s}   (no messages)')
            continue
        t = np.array([r[0] for r in rows])
        lat = np.array([r[1] for r in rows]) * 1e3
        hz = (len(t) - 1) / (t[-1] - t[0]) if t[-1] > t[0] else float('nan')
        print(f'{topic:22s} {hz:7.1f} {np.median(lat):11.1f} {np.percentile(lat, 95):8.1f} {lat.max():8.1f}')
    print(f'--- processes (CPU % of one core over {wall:.0f} s, RSS)')
    total_pct, total_mem = 0.0, 0.0
    for pid, name in sorted(procs.items(), key=lambda kv: kv[1]):
        t1 = cpu_ticks(pid)
        if t0[pid] is None or t1 is None:
            continue
        pct = (t1 - t0[pid]) / HZ / wall * 100
        mem = rss_mb(pid)
        total_pct += pct
        total_mem += mem
        print(f'{name:24s} pid {pid:7d}  CPU {pct:6.1f} %  RSS {mem:7.1f} MB')
    busy = 1 - (tot1[1] - tot0[1]) / max(1, tot1[0] - tot0[0])
    print(f'{"stack total":24s}               CPU {total_pct:6.1f} %  RSS {total_mem:7.1f} MB   '
          f'(machine: {os.cpu_count()} cores, {busy * 100:.0f} % busy, load {os.getloadavg()[0]:.2f})')
    if shutil.which('nvidia-smi'):
        r = subprocess.run(['nvidia-smi', '--query-gpu=name,utilization.gpu,memory.used,memory.total',
                            '--format=csv,noheader'], capture_output=True, text=True, timeout=5)
        print('--- GPU:', r.stdout.strip() or r.stderr.strip())
    else:
        print('--- GPU: no nvidia-smi (no NVIDIA GPU / driver)')
    return 0


if __name__ == '__main__':
    sys.exit(main())
