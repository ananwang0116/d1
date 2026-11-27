// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:msg/LocStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__LOC_STATUS__BUILDER_HPP_
#define GO2_MSGS__MSG__DETAIL__LOC_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/msg/detail/loc_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace msg
{

namespace builder
{

class Init_LocStatus_map_score
{
public:
  explicit Init_LocStatus_map_score(::go2_msgs::msg::LocStatus & msg)
  : msg_(msg)
  {}
  ::go2_msgs::msg::LocStatus map_score(::go2_msgs::msg::LocStatus::_map_score_type arg)
  {
    msg_.map_score = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::msg::LocStatus msg_;
};

class Init_LocStatus_kilo_age_s
{
public:
  explicit Init_LocStatus_kilo_age_s(::go2_msgs::msg::LocStatus & msg)
  : msg_(msg)
  {}
  Init_LocStatus_map_score kilo_age_s(::go2_msgs::msg::LocStatus::_kilo_age_s_type arg)
  {
    msg_.kilo_age_s = std::move(arg);
    return Init_LocStatus_map_score(msg_);
  }

private:
  ::go2_msgs::msg::LocStatus msg_;
};

class Init_LocStatus_reason
{
public:
  explicit Init_LocStatus_reason(::go2_msgs::msg::LocStatus & msg)
  : msg_(msg)
  {}
  Init_LocStatus_kilo_age_s reason(::go2_msgs::msg::LocStatus::_reason_type arg)
  {
    msg_.reason = std::move(arg);
    return Init_LocStatus_kilo_age_s(msg_);
  }

private:
  ::go2_msgs::msg::LocStatus msg_;
};

class Init_LocStatus_state
{
public:
  explicit Init_LocStatus_state(::go2_msgs::msg::LocStatus & msg)
  : msg_(msg)
  {}
  Init_LocStatus_reason state(::go2_msgs::msg::LocStatus::_state_type arg)
  {
    msg_.state = std::move(arg);
    return Init_LocStatus_reason(msg_);
  }

private:
  ::go2_msgs::msg::LocStatus msg_;
};

class Init_LocStatus_header
{
public:
  Init_LocStatus_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_LocStatus_state header(::go2_msgs::msg::LocStatus::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_LocStatus_state(msg_);
  }

private:
  ::go2_msgs::msg::LocStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::msg::LocStatus>()
{
  return go2_msgs::msg::builder::Init_LocStatus_header();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__LOC_STATUS__BUILDER_HPP_
