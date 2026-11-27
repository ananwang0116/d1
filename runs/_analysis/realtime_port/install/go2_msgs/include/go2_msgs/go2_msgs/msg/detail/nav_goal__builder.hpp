// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:msg/NavGoal.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__NAV_GOAL__BUILDER_HPP_
#define GO2_MSGS__MSG__DETAIL__NAV_GOAL__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/msg/detail/nav_goal__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace msg
{

namespace builder
{

class Init_NavGoal_path_y
{
public:
  explicit Init_NavGoal_path_y(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  ::go2_msgs::msg::NavGoal path_y(::go2_msgs::msg::NavGoal::_path_y_type arg)
  {
    msg_.path_y = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_path_x
{
public:
  explicit Init_NavGoal_path_x(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_path_y path_x(::go2_msgs::msg::NavGoal::_path_x_type arg)
  {
    msg_.path_x = std::move(arg);
    return Init_NavGoal_path_y(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_follow_path
{
public:
  explicit Init_NavGoal_follow_path(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_path_x follow_path(::go2_msgs::msg::NavGoal::_follow_path_type arg)
  {
    msg_.follow_path = std::move(arg);
    return Init_NavGoal_path_x(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_yaw
{
public:
  explicit Init_NavGoal_yaw(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_follow_path yaw(::go2_msgs::msg::NavGoal::_yaw_type arg)
  {
    msg_.yaw = std::move(arg);
    return Init_NavGoal_follow_path(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_use_yaw
{
public:
  explicit Init_NavGoal_use_yaw(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_yaw use_yaw(::go2_msgs::msg::NavGoal::_use_yaw_type arg)
  {
    msg_.use_yaw = std::move(arg);
    return Init_NavGoal_yaw(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_speed_pct
{
public:
  explicit Init_NavGoal_speed_pct(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_use_yaw speed_pct(::go2_msgs::msg::NavGoal::_speed_pct_type arg)
  {
    msg_.speed_pct = std::move(arg);
    return Init_NavGoal_use_yaw(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_radius_m
{
public:
  explicit Init_NavGoal_radius_m(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_speed_pct radius_m(::go2_msgs::msg::NavGoal::_radius_m_type arg)
  {
    msg_.radius_m = std::move(arg);
    return Init_NavGoal_speed_pct(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_y
{
public:
  explicit Init_NavGoal_y(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_radius_m y(::go2_msgs::msg::NavGoal::_y_type arg)
  {
    msg_.y = std::move(arg);
    return Init_NavGoal_radius_m(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_x
{
public:
  explicit Init_NavGoal_x(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_y x(::go2_msgs::msg::NavGoal::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_NavGoal_y(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_active
{
public:
  explicit Init_NavGoal_active(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_x active(::go2_msgs::msg::NavGoal::_active_type arg)
  {
    msg_.active = std::move(arg);
    return Init_NavGoal_x(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_id
{
public:
  explicit Init_NavGoal_id(::go2_msgs::msg::NavGoal & msg)
  : msg_(msg)
  {}
  Init_NavGoal_active id(::go2_msgs::msg::NavGoal::_id_type arg)
  {
    msg_.id = std::move(arg);
    return Init_NavGoal_active(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

class Init_NavGoal_header
{
public:
  Init_NavGoal_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_NavGoal_id header(::go2_msgs::msg::NavGoal::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_NavGoal_id(msg_);
  }

private:
  ::go2_msgs::msg::NavGoal msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::msg::NavGoal>()
{
  return go2_msgs::msg::builder::Init_NavGoal_header();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__NAV_GOAL__BUILDER_HPP_
