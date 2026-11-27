// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:msg/TaskStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__TASK_STATUS__BUILDER_HPP_
#define GO2_MSGS__MSG__DETAIL__TASK_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/msg/detail/task_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace msg
{

namespace builder
{

class Init_TaskStatus_remaining_m
{
public:
  explicit Init_TaskStatus_remaining_m(::go2_msgs::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  ::go2_msgs::msg::TaskStatus remaining_m(::go2_msgs::msg::TaskStatus::_remaining_m_type arg)
  {
    msg_.remaining_m = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::msg::TaskStatus msg_;
};

class Init_TaskStatus_tries
{
public:
  explicit Init_TaskStatus_tries(::go2_msgs::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  Init_TaskStatus_remaining_m tries(::go2_msgs::msg::TaskStatus::_tries_type arg)
  {
    msg_.tries = std::move(arg);
    return Init_TaskStatus_remaining_m(msg_);
  }

private:
  ::go2_msgs::msg::TaskStatus msg_;
};

class Init_TaskStatus_budget_used_s
{
public:
  explicit Init_TaskStatus_budget_used_s(::go2_msgs::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  Init_TaskStatus_tries budget_used_s(::go2_msgs::msg::TaskStatus::_budget_used_s_type arg)
  {
    msg_.budget_used_s = std::move(arg);
    return Init_TaskStatus_tries(msg_);
  }

private:
  ::go2_msgs::msg::TaskStatus msg_;
};

class Init_TaskStatus_waypoint_state
{
public:
  explicit Init_TaskStatus_waypoint_state(::go2_msgs::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  Init_TaskStatus_budget_used_s waypoint_state(::go2_msgs::msg::TaskStatus::_waypoint_state_type arg)
  {
    msg_.waypoint_state = std::move(arg);
    return Init_TaskStatus_budget_used_s(msg_);
  }

private:
  ::go2_msgs::msg::TaskStatus msg_;
};

class Init_TaskStatus_waypoint_count
{
public:
  explicit Init_TaskStatus_waypoint_count(::go2_msgs::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  Init_TaskStatus_waypoint_state waypoint_count(::go2_msgs::msg::TaskStatus::_waypoint_count_type arg)
  {
    msg_.waypoint_count = std::move(arg);
    return Init_TaskStatus_waypoint_state(msg_);
  }

private:
  ::go2_msgs::msg::TaskStatus msg_;
};

class Init_TaskStatus_waypoint_index
{
public:
  explicit Init_TaskStatus_waypoint_index(::go2_msgs::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  Init_TaskStatus_waypoint_count waypoint_index(::go2_msgs::msg::TaskStatus::_waypoint_index_type arg)
  {
    msg_.waypoint_index = std::move(arg);
    return Init_TaskStatus_waypoint_count(msg_);
  }

private:
  ::go2_msgs::msg::TaskStatus msg_;
};

class Init_TaskStatus_mode
{
public:
  explicit Init_TaskStatus_mode(::go2_msgs::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  Init_TaskStatus_waypoint_index mode(::go2_msgs::msg::TaskStatus::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_TaskStatus_waypoint_index(msg_);
  }

private:
  ::go2_msgs::msg::TaskStatus msg_;
};

class Init_TaskStatus_mission
{
public:
  explicit Init_TaskStatus_mission(::go2_msgs::msg::TaskStatus & msg)
  : msg_(msg)
  {}
  Init_TaskStatus_mode mission(::go2_msgs::msg::TaskStatus::_mission_type arg)
  {
    msg_.mission = std::move(arg);
    return Init_TaskStatus_mode(msg_);
  }

private:
  ::go2_msgs::msg::TaskStatus msg_;
};

class Init_TaskStatus_header
{
public:
  Init_TaskStatus_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TaskStatus_mission header(::go2_msgs::msg::TaskStatus::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_TaskStatus_mission(msg_);
  }

private:
  ::go2_msgs::msg::TaskStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::msg::TaskStatus>()
{
  return go2_msgs::msg::builder::Init_TaskStatus_header();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__TASK_STATUS__BUILDER_HPP_
