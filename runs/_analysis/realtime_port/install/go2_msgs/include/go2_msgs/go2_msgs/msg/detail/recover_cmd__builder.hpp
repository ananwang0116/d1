// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:msg/RecoverCmd.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__RECOVER_CMD__BUILDER_HPP_
#define GO2_MSGS__MSG__DETAIL__RECOVER_CMD__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/msg/detail/recover_cmd__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace msg
{

namespace builder
{

class Init_RecoverCmd_value
{
public:
  explicit Init_RecoverCmd_value(::go2_msgs::msg::RecoverCmd & msg)
  : msg_(msg)
  {}
  ::go2_msgs::msg::RecoverCmd value(::go2_msgs::msg::RecoverCmd::_value_type arg)
  {
    msg_.value = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::msg::RecoverCmd msg_;
};

class Init_RecoverCmd_action
{
public:
  explicit Init_RecoverCmd_action(::go2_msgs::msg::RecoverCmd & msg)
  : msg_(msg)
  {}
  Init_RecoverCmd_value action(::go2_msgs::msg::RecoverCmd::_action_type arg)
  {
    msg_.action = std::move(arg);
    return Init_RecoverCmd_value(msg_);
  }

private:
  ::go2_msgs::msg::RecoverCmd msg_;
};

class Init_RecoverCmd_id
{
public:
  explicit Init_RecoverCmd_id(::go2_msgs::msg::RecoverCmd & msg)
  : msg_(msg)
  {}
  Init_RecoverCmd_action id(::go2_msgs::msg::RecoverCmd::_id_type arg)
  {
    msg_.id = std::move(arg);
    return Init_RecoverCmd_action(msg_);
  }

private:
  ::go2_msgs::msg::RecoverCmd msg_;
};

class Init_RecoverCmd_header
{
public:
  Init_RecoverCmd_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RecoverCmd_id header(::go2_msgs::msg::RecoverCmd::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_RecoverCmd_id(msg_);
  }

private:
  ::go2_msgs::msg::RecoverCmd msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::msg::RecoverCmd>()
{
  return go2_msgs::msg::builder::Init_RecoverCmd_header();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__RECOVER_CMD__BUILDER_HPP_
