"""Save the most recently received front-camera JPEG for each PLAN_CHANGE.

This is diagnostic only: ROS callbacks never write to disk or affect navigation.
The JSON records timestamps and missing/stale frames rather than claiming sync.
"""
import json
import os
from pathlib import Path
import queue
import threading
import time

import rclpy
from rclpy.node import Node
from rclpy.qos import QoSProfile, ReliabilityPolicy, DurabilityPolicy, HistoryPolicy
from sensor_msgs.msg import CompressedImage
from go2_msgs.msg import Event


def stamp_ns(stamp):
    return int(stamp.sec) * 1_000_000_000 + int(stamp.nanosec)


class PlanViewRecorder(Node):
    def __init__(self):
        super().__init__('plan_view_recorder', start_parameter_services=False)
        self.directory = Path(os.environ['GO2_RUN_DIR']) / 'plan_views'
        self.directory.mkdir(parents=True, exist_ok=True)
        self.latest = None
        self.jobs = queue.Queue(maxsize=128)
        self.serial = 0
        self.worker = threading.Thread(target=self.write_loop, daemon=True)
        self.worker.start()
        image_qos = QoSProfile(history=HistoryPolicy.KEEP_LAST, depth=1, reliability=ReliabilityPolicy.BEST_EFFORT)
        event_qos = QoSProfile(history=HistoryPolicy.KEEP_LAST, depth=50, reliability=ReliabilityPolicy.RELIABLE,
                               durability=DurabilityPolicy.VOLATILE)
        self.create_subscription(CompressedImage, '/front_camera/image_compressed', self.on_image, image_qos)
        self.create_subscription(Event, '/mot_event', self.on_event, event_qos)
        self.get_logger().info('Recording front views for PLAN_CHANGE in ' + str(self.directory))

    def on_image(self, msg):
        self.latest = (stamp_ns(msg.header.stamp), time.time_ns(), time.monotonic_ns(), msg.format, bytes(msg.data))

    def on_event(self, msg):
        if msg.name != 'PLAN_CHANGE':
            return
        self.serial += 1
        event_ns = stamp_ns(msg.header.stamp)
        metadata = {'event': msg.name, 'event_stamp_ns': event_ns, 'event_received_ns': time.time_ns(),
                    'fields': {item.key: item.value for item in msg.fields}, 'image_topic': '/front_camera/image_compressed'}
        frame = self.latest
        data = None
        if frame is None:
            metadata['image_status'] = 'unavailable'
        else:
            image_ns, received_ns, monotonic_ns, fmt, data = frame
            age = (time.monotonic_ns() - monotonic_ns) / 1e9
            metadata.update(image_stamp_ns=image_ns, image_received_ns=received_ns,
                            image_arrival_age_s=age, image_format=fmt,
                            image_status='stale' if age > 1.0 else 'ok')
            if 'jpeg' not in fmt.lower() and 'jpg' not in fmt.lower():
                metadata['image_status'] = 'unsupported_format'
                data = None
        name = f'{event_ns}_{self.serial:06d}'
        try:
            self.jobs.put_nowait((name, metadata, data))
        except queue.Full:
            self.get_logger().error('PLAN_CHANGE view queue full: event ' + name + ' was not saved')

    def write_loop(self):
        while True:
            job = self.jobs.get()
            if job is None:
                self.jobs.task_done()
                return
            name, metadata, data = job
            try:
                if data is not None:
                    (self.directory / (name + '.jpg')).write_bytes(data)
                    metadata['image_file'] = name + '.jpg'
                (self.directory / (name + '.json')).write_text(json.dumps(metadata, ensure_ascii=False, indent=2) + '\n')
            except OSError as exc:
                self.get_logger().error('Failed to save PLAN_CHANGE view: ' + str(exc))
            finally:
                self.jobs.task_done()

    def stop(self):
        try:
            self.jobs.put(None, timeout=2)
            self.worker.join(timeout=5)
            if self.worker.is_alive():
                self.get_logger().error('View writer did not finish before shutdown')
        except queue.Full:
            self.get_logger().error('View writer queue did not drain before shutdown')


def main():
    rclpy.init()
    node = PlanViewRecorder()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.stop()
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()
