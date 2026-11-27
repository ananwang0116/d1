// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:msg/SafeStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__SAFE_STATUS__BUILDER_HPP_
#define GO2_MSGS__MSG__DETAIL__SAFE_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/msg/detail/safe_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace msg
{

namespace builder
{

class Init_SafeStatus_cmd_out
{
public:
  explicit Init_SafeStatus_cmd_out(::go2_msgs::msg::SafeStatus & msg)
  : msg_(msg)
  {}
  ::go2_msgs::msg::SafeStatus cmd_out(::go2_msgs::msg::SafeStatus::_cmd_out_type arg)
  {
    msg_.cmd_out = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::msg::SafeStatus msg_;
};

class Init_SafeStatus_cmd_in
{
public:
  explicit Init_SafeStatus_cmd_in(::go2_msgs::msg::SafeStatus & msg)
  : msg_(msg)
  {}
  Init_SafeStatus_cmd_out cmd_in(::go2_msgs::msg::SafeStatus::_cmd_in_type arg)
  {
    msg_.cmd_in = std::move(arg);
    return Init_SafeStatus_cmd_out(msg_);
  }

private:
  ::go2_msgs::msg::SafeStatus msg_;
};

class Init_SafeStatus_brake_distance_m
{
public:
  explicit Init_SafeStatus_brake_distance_m(::go2_msgs::msg::SafeStatus & msg)
  : msg_(msg)
  {}
  Init_SafeStatus_cmd_in brake_distance_m(::go2_msgs::msg::SafeStatus::_brake_distance_m_type arg)
  {
    msg_.brake_distance_m = std::move(arg);
    return Init_SafeStatus_cmd_in(msg_);
  }

private:
  ::go2_msgs::msg::SafeStatus msg_;
};

class Init_SafeStatus_gap_m
{
public:
  explicit Init_SafeStatus_gap_m(::go2_msgs::msg::SafeStatus & msg)
  : msg_(msg)
  {}
  Init_SafeStatus_brake_distance_m gap_m(::go2_msgs::msg::SafeStatus::_gap_m_type arg)
  {
    msg_.gap_m = std::move(arg);
    return Init_SafeStatus_brake_distance_m(msg_);
  }

private:
  ::go2_msgs::msg::SafeStatus msg_;
};

class Init_SafeStatus_reason
{
public:
  explicit Init_SafeStatus_reason(::go2_msgs::msg::SafeStatus & msg)
  : msg_(msg)
  {}
  Init_SafeStatus_gap_m reason(::go2_msgs::msg::SafeStatus::_reason_type arg)
  {
    msg_.reason = std::move(arg);
    return Init_SafeStatus_gap_m(msg_);
  }

private:
  ::go2_msgs::msg::SafeStatus msg_;
};

class Init_SafeStatus_direction
{
public:
  explicit Init_SafeStatus_direction(::go2_msgs::msg::SafeStatus & msg)
  : msg_(msg)
  {}
  Init_SafeStatus_reason direction(::go2_msgs::msg::SafeStatus::_direction_type arg)
  {
    msg_.direction = std::move(arg);
    return Init_SafeStatus_reason(msg_);
  }

private:
  ::go2_msgs::msg::SafeStatus msg_;
};

class Init_SafeStatus_limiting
{
public:
  explicit Init_SafeStatus_limiting(::go2_msgs::msg::SafeStatus & msg)
  : msg_(msg)
  {}
  Init_SafeStatus_direction limiting(::go2_msgs::msg::SafeStatus::_limiting_type arg)
  {
    msg_.limiting = std::move(arg);
    return Init_SafeStatus_direction(msg_);
  }

private:
  ::go2_msgs::msg::SafeStatus msg_;
};

class Init_SafeStatus_header
{
public:
  Init_SafeStatus_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_SafeStatus_limiting header(::go2_msgs::msg::SafeStatus::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_SafeStatus_limiting(msg_);
  }

private:
  ::go2_msgs::msg::SafeStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::msg::SafeStatus>()
{
  return go2_msgs::msg::builder::Init_SafeStatus_header();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__SAFE_STATUS__BUILDER_HPP_
