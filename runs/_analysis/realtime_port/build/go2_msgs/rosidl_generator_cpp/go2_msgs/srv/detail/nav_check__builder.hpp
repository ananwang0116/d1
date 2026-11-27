// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from go2_msgs:srv/NavCheck.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__SRV__DETAIL__NAV_CHECK__BUILDER_HPP_
#define GO2_MSGS__SRV__DETAIL__NAV_CHECK__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "go2_msgs/srv/detail/nav_check__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace go2_msgs
{

namespace srv
{

namespace builder
{

class Init_NavCheck_Request_start_y
{
public:
  explicit Init_NavCheck_Request_start_y(::go2_msgs::srv::NavCheck_Request & msg)
  : msg_(msg)
  {}
  ::go2_msgs::srv::NavCheck_Request start_y(::go2_msgs::srv::NavCheck_Request::_start_y_type arg)
  {
    msg_.start_y = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Request msg_;
};

class Init_NavCheck_Request_start_x
{
public:
  explicit Init_NavCheck_Request_start_x(::go2_msgs::srv::NavCheck_Request & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Request_start_y start_x(::go2_msgs::srv::NavCheck_Request::_start_x_type arg)
  {
    msg_.start_x = std::move(arg);
    return Init_NavCheck_Request_start_y(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Request msg_;
};

class Init_NavCheck_Request_use_start
{
public:
  explicit Init_NavCheck_Request_use_start(::go2_msgs::srv::NavCheck_Request & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Request_start_x use_start(::go2_msgs::srv::NavCheck_Request::_use_start_type arg)
  {
    msg_.use_start = std::move(arg);
    return Init_NavCheck_Request_start_x(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Request msg_;
};

class Init_NavCheck_Request_path_y
{
public:
  explicit Init_NavCheck_Request_path_y(::go2_msgs::srv::NavCheck_Request & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Request_use_start path_y(::go2_msgs::srv::NavCheck_Request::_path_y_type arg)
  {
    msg_.path_y = std::move(arg);
    return Init_NavCheck_Request_use_start(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Request msg_;
};

class Init_NavCheck_Request_path_x
{
public:
  explicit Init_NavCheck_Request_path_x(::go2_msgs::srv::NavCheck_Request & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Request_path_y path_x(::go2_msgs::srv::NavCheck_Request::_path_x_type arg)
  {
    msg_.path_x = std::move(arg);
    return Init_NavCheck_Request_path_y(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Request msg_;
};

class Init_NavCheck_Request_path_off
{
public:
  explicit Init_NavCheck_Request_path_off(::go2_msgs::srv::NavCheck_Request & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Request_path_x path_off(::go2_msgs::srv::NavCheck_Request::_path_off_type arg)
  {
    msg_.path_off = std::move(arg);
    return Init_NavCheck_Request_path_x(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Request msg_;
};

class Init_NavCheck_Request_radius_m
{
public:
  explicit Init_NavCheck_Request_radius_m(::go2_msgs::srv::NavCheck_Request & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Request_path_off radius_m(::go2_msgs::srv::NavCheck_Request::_radius_m_type arg)
  {
    msg_.radius_m = std::move(arg);
    return Init_NavCheck_Request_path_off(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Request msg_;
};

class Init_NavCheck_Request_y
{
public:
  explicit Init_NavCheck_Request_y(::go2_msgs::srv::NavCheck_Request & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Request_radius_m y(::go2_msgs::srv::NavCheck_Request::_y_type arg)
  {
    msg_.y = std::move(arg);
    return Init_NavCheck_Request_radius_m(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Request msg_;
};

class Init_NavCheck_Request_x
{
public:
  Init_NavCheck_Request_x()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_NavCheck_Request_y x(::go2_msgs::srv::NavCheck_Request::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_NavCheck_Request_y(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::srv::NavCheck_Request>()
{
  return go2_msgs::srv::builder::Init_NavCheck_Request_x();
}

}  // namespace go2_msgs


namespace go2_msgs
{

namespace srv
{

namespace builder
{

class Init_NavCheck_Response_leg_path_y
{
public:
  explicit Init_NavCheck_Response_leg_path_y(::go2_msgs::srv::NavCheck_Response & msg)
  : msg_(msg)
  {}
  ::go2_msgs::srv::NavCheck_Response leg_path_y(::go2_msgs::srv::NavCheck_Response::_leg_path_y_type arg)
  {
    msg_.leg_path_y = std::move(arg);
    return std::move(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Response msg_;
};

class Init_NavCheck_Response_leg_path_x
{
public:
  explicit Init_NavCheck_Response_leg_path_x(::go2_msgs::srv::NavCheck_Response & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Response_leg_path_y leg_path_x(::go2_msgs::srv::NavCheck_Response::_leg_path_x_type arg)
  {
    msg_.leg_path_x = std::move(arg);
    return Init_NavCheck_Response_leg_path_y(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Response msg_;
};

class Init_NavCheck_Response_leg_path_off
{
public:
  explicit Init_NavCheck_Response_leg_path_off(::go2_msgs::srv::NavCheck_Response & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Response_leg_path_x leg_path_off(::go2_msgs::srv::NavCheck_Response::_leg_path_off_type arg)
  {
    msg_.leg_path_off = std::move(arg);
    return Init_NavCheck_Response_leg_path_x(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Response msg_;
};

class Init_NavCheck_Response_leg_m
{
public:
  explicit Init_NavCheck_Response_leg_m(::go2_msgs::srv::NavCheck_Response & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Response_leg_path_off leg_m(::go2_msgs::srv::NavCheck_Response::_leg_m_type arg)
  {
    msg_.leg_m = std::move(arg);
    return Init_NavCheck_Response_leg_path_off(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Response msg_;
};

class Init_NavCheck_Response_reason
{
public:
  explicit Init_NavCheck_Response_reason(::go2_msgs::srv::NavCheck_Response & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Response_leg_m reason(::go2_msgs::srv::NavCheck_Response::_reason_type arg)
  {
    msg_.reason = std::move(arg);
    return Init_NavCheck_Response_leg_m(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Response msg_;
};

class Init_NavCheck_Response_ok
{
public:
  explicit Init_NavCheck_Response_ok(::go2_msgs::srv::NavCheck_Response & msg)
  : msg_(msg)
  {}
  Init_NavCheck_Response_reason ok(::go2_msgs::srv::NavCheck_Response::_ok_type arg)
  {
    msg_.ok = std::move(arg);
    return Init_NavCheck_Response_reason(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Response msg_;
};

class Init_NavCheck_Response_available
{
public:
  Init_NavCheck_Response_available()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_NavCheck_Response_ok available(::go2_msgs::srv::NavCheck_Response::_available_type arg)
  {
    msg_.available = std::move(arg);
    return Init_NavCheck_Response_ok(msg_);
  }

private:
  ::go2_msgs::srv::NavCheck_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::go2_msgs::srv::NavCheck_Response>()
{
  return go2_msgs::srv::builder::Init_NavCheck_Response_available();
}

}  // namespace go2_msgs

#endif  // GO2_MSGS__SRV__DETAIL__NAV_CHECK__BUILDER_HPP_
