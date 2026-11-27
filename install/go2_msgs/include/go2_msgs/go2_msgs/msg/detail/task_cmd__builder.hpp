// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:msg/TaskCmd.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__TASK_CMD__BUILDER_HPP_
#define GO2_MSGS__MSG__DETAIL__TASK_CMD__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/msg/detail/task_cmd__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace msg
{

namespace builder
{

class Init_TaskCmd_arg
{
public:
  explicit Init_TaskCmd_arg(::go2_msgs::msg::TaskCmd & msg)
  : msg_(msg)
  {}
  ::go2_msgs::msg::TaskCmd arg(::go2_msgs::msg::TaskCmd::_arg_type arg)
  {
    msg_.arg = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::msg::TaskCmd msg_;
};

class Init_TaskCmd_command
{
public:
  explicit Init_TaskCmd_command(::go2_msgs::msg::TaskCmd & msg)
  : msg_(msg)
  {}
  Init_TaskCmd_arg command(::go2_msgs::msg::TaskCmd::_command_type arg)
  {
    msg_.command = std::move(arg);
    return Init_TaskCmd_arg(msg_);
  }

private:
  ::go2_msgs::msg::TaskCmd msg_;
};

class Init_TaskCmd_header
{
public:
  Init_TaskCmd_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_TaskCmd_command header(::go2_msgs::msg::TaskCmd::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_TaskCmd_command(msg_);
  }

private:
  ::go2_msgs::msg::TaskCmd msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::msg::TaskCmd>()
{
  return go2_msgs::msg::builder::Init_TaskCmd_header();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__TASK_CMD__BUILDER_HPP_
