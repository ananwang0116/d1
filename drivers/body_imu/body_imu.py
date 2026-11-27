#!/usr/bin/env python3
"""Isolated body IMU relay; rotation follows board site calibration and needs verification."""
import rclpy
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from sensor_msgs.msg import Imu
from convert import convert_imu

class BodyImu(Node):
    def __init__(self):
        super().__init__('v5_body_imu')
        self.pub = self.create_publisher(Imu, '/dev_imu', qos_profile_sensor_data)
        self.sub = self.create_subscription(Imu, '/imu_driver/imu_central', self.receive, qos_profile_sensor_data)
        self.last = None
        self.bad_reported = False
    def receive(self, msg):
        stamp = msg.header.stamp.sec * 1000000000 + msg.header.stamp.nanosec
        if stamp <= 0 or (self.last is not None and stamp <= self.last):
            if not self.bad_reported:
                self.get_logger().error('IMU timestamp is zero, duplicate or moved backwards; dropping sample')
                self.bad_reported = True
            return
        try:
            out = convert_imu(msg)
        except ValueError as exc:
            if not self.bad_reported:
                self.get_logger().error(str(exc))
                self.bad_reported = True
            return
        self.last = stamp
        self.pub.publish(out)

def main():
    rclpy.init(); node = BodyImu()
    try: rclpy.spin(node)
    except KeyboardInterrupt: pass
    finally:
        node.destroy_node()
        if rclpy.ok(): rclpy.shutdown()
if __name__ == '__main__': main()
