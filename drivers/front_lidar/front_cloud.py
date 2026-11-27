#!/usr/bin/env python3
"""Isolated front-only cloud conversion; never starts or changes the driver."""
import rclpy
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from sensor_msgs.msg import PointCloud2
from transform import transform_cloud

class FrontCloud(Node):
    def __init__(self):
        super().__init__('v5_front_cloud')
        self.pub = self.create_publisher(PointCloud2, '/dev_lidar_cloud', qos_profile_sensor_data)
        self.sub = self.create_subscription(PointCloud2, '/front_lidar', self.on_cloud, qos_profile_sensor_data)
        self.failed = False
    def on_cloud(self, msg):
        try:
            self.pub.publish(transform_cloud(msg))
        except (ValueError, TypeError) as exc:
            if not self.failed:
                self.get_logger().error(f'cloud rejected: {exc}')
                self.failed = True

def main():
    rclpy.init()
    node = FrontCloud()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()

if __name__ == '__main__':
    main()
