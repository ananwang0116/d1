// SPDX-License-Identifier: MIT
// @file ros_compat.h
// @brief Thin ROS1/ROS2 compatibility aliases shared by the codebase.
#ifndef LEG_KILO_INTERFACE_COMMON_ROS_COMPAT_H_
#define LEG_KILO_INTERFACE_COMMON_ROS_COMPAT_H_

#include <cmath>
#include <cstdint>

#include "interface/common/ros_build_config.h"

#if LEGKILO_USE_ROS2

#include <builtin_interfaces/msg/time.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <nav_msgs/msg/path.hpp>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/imu.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <sensor_msgs/msg/point_cloud2.hpp>

namespace legkilo {
namespace ros_compat {

using Time = builtin_interfaces::msg::Time;
using ImuMsg = sensor_msgs::msg::Imu;
using ImuMsgPtr = sensor_msgs::msg::Imu::SharedPtr;
using ImuMsgConstPtr = sensor_msgs::msg::Imu::ConstSharedPtr;
using JointStateMsg = sensor_msgs::msg::JointState;
using PointCloud2Msg = sensor_msgs::msg::PointCloud2;
using PointCloud2MsgConstPtr = sensor_msgs::msg::PointCloud2::ConstSharedPtr;
using OdometryMsg = nav_msgs::msg::Odometry;
using PathMsg = nav_msgs::msg::Path;
using PoseStampedMsg = geometry_msgs::msg::PoseStamped;
using TransformStampedMsg = geometry_msgs::msg::TransformStamped;
inline double toSec(const builtin_interfaces::msg::Time& stamp) {
    return static_cast<double>(stamp.sec) + 1e-9 * static_cast<double>(stamp.nanosec);
}

inline builtin_interfaces::msg::Time fromSec(const double time_sec) {
    builtin_interfaces::msg::Time stamp;
    double integral = 0.0;
    const double fractional = std::modf(time_sec, &integral);
    stamp.sec = static_cast<int32_t>(integral);
    stamp.nanosec = static_cast<uint32_t>(std::llround(fractional * 1e9));
    if (stamp.nanosec >= 1000000000u) {
        ++stamp.sec;
        stamp.nanosec -= 1000000000u;
    }
    return stamp;
}

}  // namespace ros_compat
}  // namespace legkilo

#endif

#endif  // LEG_KILO_INTERFACE_COMMON_ROS_COMPAT_H_
