// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:msg/DevState.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__DEV_STATE__BUILDER_HPP_
#define GO2_MSGS__MSG__DETAIL__DEV_STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/msg/detail/dev_state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace msg
{

namespace builder
{

class Init_DevState_foot_force
{
public:
  explicit Init_DevState_foot_force(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  ::go2_msgs::msg::DevState foot_force(::go2_msgs::msg::DevState::_foot_force_type arg)
  {
    msg_.foot_force = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_yaw_rad
{
public:
  explicit Init_DevState_yaw_rad(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_foot_force yaw_rad(::go2_msgs::msg::DevState::_yaw_rad_type arg)
  {
    msg_.yaw_rad = std::move(arg);
    return Init_DevState_foot_force(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_pitch_rad
{
public:
  explicit Init_DevState_pitch_rad(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_yaw_rad pitch_rad(::go2_msgs::msg::DevState::_pitch_rad_type arg)
  {
    msg_.pitch_rad = std::move(arg);
    return Init_DevState_yaw_rad(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_roll_rad
{
public:
  explicit Init_DevState_roll_rad(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_pitch_rad roll_rad(::go2_msgs::msg::DevState::_roll_rad_type arg)
  {
    msg_.roll_rad = std::move(arg);
    return Init_DevState_pitch_rad(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_yaw_speed_radps
{
public:
  explicit Init_DevState_yaw_speed_radps(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_roll_rad yaw_speed_radps(::go2_msgs::msg::DevState::_yaw_speed_radps_type arg)
  {
    msg_.yaw_speed_radps = std::move(arg);
    return Init_DevState_roll_rad(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_velocity_mps
{
public:
  explicit Init_DevState_velocity_mps(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_yaw_speed_radps velocity_mps(::go2_msgs::msg::DevState::_velocity_mps_type arg)
  {
    msg_.velocity_mps = std::move(arg);
    return Init_DevState_yaw_speed_radps(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_position_m
{
public:
  explicit Init_DevState_position_m(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_velocity_mps position_m(::go2_msgs::msg::DevState::_position_m_type arg)
  {
    msg_.position_m = std::move(arg);
    return Init_DevState_velocity_mps(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_body_height_m
{
public:
  explicit Init_DevState_body_height_m(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_position_m body_height_m(::go2_msgs::msg::DevState::_body_height_m_type arg)
  {
    msg_.body_height_m = std::move(arg);
    return Init_DevState_position_m(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_mode
{
public:
  explicit Init_DevState_mode(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_body_height_m mode(::go2_msgs::msg::DevState::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_DevState_body_height_m(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_gait_type
{
public:
  explicit Init_DevState_gait_type(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_mode gait_type(::go2_msgs::msg::DevState::_gait_type_type arg)
  {
    msg_.gait_type = std::move(arg);
    return Init_DevState_mode(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_max_motor_temp_c
{
public:
  explicit Init_DevState_max_motor_temp_c(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_gait_type max_motor_temp_c(::go2_msgs::msg::DevState::_max_motor_temp_c_type arg)
  {
    msg_.max_motor_temp_c = std::move(arg);
    return Init_DevState_gait_type(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_battery_v
{
public:
  explicit Init_DevState_battery_v(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_max_motor_temp_c battery_v(::go2_msgs::msg::DevState::_battery_v_type arg)
  {
    msg_.battery_v = std::move(arg);
    return Init_DevState_max_motor_temp_c(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_fault_reason
{
public:
  explicit Init_DevState_fault_reason(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_battery_v fault_reason(::go2_msgs::msg::DevState::_fault_reason_type arg)
  {
    msg_.fault_reason = std::move(arg);
    return Init_DevState_battery_v(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_fault
{
public:
  explicit Init_DevState_fault(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_fault_reason fault(::go2_msgs::msg::DevState::_fault_type arg)
  {
    msg_.fault = std::move(arg);
    return Init_DevState_fault_reason(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_state_age_s
{
public:
  explicit Init_DevState_state_age_s(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_fault state_age_s(::go2_msgs::msg::DevState::_state_age_s_type arg)
  {
    msg_.state_age_s = std::move(arg);
    return Init_DevState_fault(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_error_code
{
public:
  explicit Init_DevState_error_code(::go2_msgs::msg::DevState & msg)
  : msg_(msg)
  {}
  Init_DevState_state_age_s error_code(::go2_msgs::msg::DevState::_error_code_type arg)
  {
    msg_.error_code = std::move(arg);
    return Init_DevState_state_age_s(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

class Init_DevState_header
{
public:
  Init_DevState_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DevState_error_code header(::go2_msgs::msg::DevState::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_DevState_error_code(msg_);
  }

private:
  ::go2_msgs::msg::DevState msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::msg::DevState>()
{
  return go2_msgs::msg::builder::Init_DevState_header();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__DEV_STATE__BUILDER_HPP_
