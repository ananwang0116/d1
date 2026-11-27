// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:msg/NavStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__NAV_STATUS__BUILDER_HPP_
#define GO2_MSGS__MSG__DETAIL__NAV_STATUS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/msg/detail/nav_status__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace msg
{

namespace builder
{

class Init_NavStatus_plan_age_s
{
public:
  explicit Init_NavStatus_plan_age_s(::go2_msgs::msg::NavStatus & msg)
  : msg_(msg)
  {}
  ::go2_msgs::msg::NavStatus plan_age_s(::go2_msgs::msg::NavStatus::_plan_age_s_type arg)
  {
    msg_.plan_age_s = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::msg::NavStatus msg_;
};

class Init_NavStatus_clearance_m
{
public:
  explicit Init_NavStatus_clearance_m(::go2_msgs::msg::NavStatus & msg)
  : msg_(msg)
  {}
  Init_NavStatus_plan_age_s clearance_m(::go2_msgs::msg::NavStatus::_clearance_m_type arg)
  {
    msg_.clearance_m = std::move(arg);
    return Init_NavStatus_plan_age_s(msg_);
  }

private:
  ::go2_msgs::msg::NavStatus msg_;
};

class Init_NavStatus_remaining_m
{
public:
  explicit Init_NavStatus_remaining_m(::go2_msgs::msg::NavStatus & msg)
  : msg_(msg)
  {}
  Init_NavStatus_clearance_m remaining_m(::go2_msgs::msg::NavStatus::_remaining_m_type arg)
  {
    msg_.remaining_m = std::move(arg);
    return Init_NavStatus_clearance_m(msg_);
  }

private:
  ::go2_msgs::msg::NavStatus msg_;
};

class Init_NavStatus_reason
{
public:
  explicit Init_NavStatus_reason(::go2_msgs::msg::NavStatus & msg)
  : msg_(msg)
  {}
  Init_NavStatus_remaining_m reason(::go2_msgs::msg::NavStatus::_reason_type arg)
  {
    msg_.reason = std::move(arg);
    return Init_NavStatus_remaining_m(msg_);
  }

private:
  ::go2_msgs::msg::NavStatus msg_;
};

class Init_NavStatus_state
{
public:
  explicit Init_NavStatus_state(::go2_msgs::msg::NavStatus & msg)
  : msg_(msg)
  {}
  Init_NavStatus_reason state(::go2_msgs::msg::NavStatus::_state_type arg)
  {
    msg_.state = std::move(arg);
    return Init_NavStatus_reason(msg_);
  }

private:
  ::go2_msgs::msg::NavStatus msg_;
};

class Init_NavStatus_id
{
public:
  explicit Init_NavStatus_id(::go2_msgs::msg::NavStatus & msg)
  : msg_(msg)
  {}
  Init_NavStatus_state id(::go2_msgs::msg::NavStatus::_id_type arg)
  {
    msg_.id = std::move(arg);
    return Init_NavStatus_state(msg_);
  }

private:
  ::go2_msgs::msg::NavStatus msg_;
};

class Init_NavStatus_header
{
public:
  Init_NavStatus_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_NavStatus_id header(::go2_msgs::msg::NavStatus::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_NavStatus_id(msg_);
  }

private:
  ::go2_msgs::msg::NavStatus msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::msg::NavStatus>()
{
  return go2_msgs::msg::builder::Init_NavStatus_header();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__NAV_STATUS__BUILDER_HPP_
