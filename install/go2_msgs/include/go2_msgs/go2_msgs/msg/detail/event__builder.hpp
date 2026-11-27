// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:msg/Event.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__EVENT__BUILDER_HPP_
#define GO2_MSGS__MSG__DETAIL__EVENT__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/msg/detail/event__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace msg
{

namespace builder
{

class Init_Event_fields
{
public:
  explicit Init_Event_fields(::go2_msgs::msg::Event & msg)
  : msg_(msg)
  {}
  ::go2_msgs::msg::Event fields(::go2_msgs::msg::Event::_fields_type arg)
  {
    msg_.fields = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::msg::Event msg_;
};

class Init_Event_name
{
public:
  explicit Init_Event_name(::go2_msgs::msg::Event & msg)
  : msg_(msg)
  {}
  Init_Event_fields name(::go2_msgs::msg::Event::_name_type arg)
  {
    msg_.name = std::move(arg);
    return Init_Event_fields(msg_);
  }

private:
  ::go2_msgs::msg::Event msg_;
};

class Init_Event_layer
{
public:
  explicit Init_Event_layer(::go2_msgs::msg::Event & msg)
  : msg_(msg)
  {}
  Init_Event_name layer(::go2_msgs::msg::Event::_layer_type arg)
  {
    msg_.layer = std::move(arg);
    return Init_Event_name(msg_);
  }

private:
  ::go2_msgs::msg::Event msg_;
};

class Init_Event_header
{
public:
  Init_Event_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Event_layer header(::go2_msgs::msg::Event::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_Event_layer(msg_);
  }

private:
  ::go2_msgs::msg::Event msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::msg::Event>()
{
  return go2_msgs::msg::builder::Init_Event_header();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__EVENT__BUILDER_HPP_
