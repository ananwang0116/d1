// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from go2_msgs:msg/NavStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__NAV_STATUS__TRAITS_HPP_
#define GO2_MSGS__MSG__DETAIL__NAV_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "go2_msgs/msg/detail/nav_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace go2_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const NavStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: id
  {
    out << "id: ";
    rosidl_generator_traits::value_to_yaml(msg.id, out);
    out << ", ";
  }

  // member: state
  {
    out << "state: ";
    rosidl_generator_traits::value_to_yaml(msg.state, out);
    out << ", ";
  }

  // member: reason
  {
    out << "reason: ";
    rosidl_generator_traits::value_to_yaml(msg.reason, out);
    out << ", ";
  }

  // member: remaining_m
  {
    out << "remaining_m: ";
    rosidl_generator_traits::value_to_yaml(msg.remaining_m, out);
    out << ", ";
  }

  // member: clearance_m
  {
    out << "clearance_m: ";
    rosidl_generator_traits::value_to_yaml(msg.clearance_m, out);
    out << ", ";
  }

  // member: plan_age_s
  {
    out << "plan_age_s: ";
    rosidl_generator_traits::value_to_yaml(msg.plan_age_s, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const NavStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "id: ";
    rosidl_generator_traits::value_to_yaml(msg.id, out);
    out << "\n";
  }

  // member: state
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "state: ";
    rosidl_generator_traits::value_to_yaml(msg.state, out);
    out << "\n";
  }

  // member: reason
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "reason: ";
    rosidl_generator_traits::value_to_yaml(msg.reason, out);
    out << "\n";
  }

  // member: remaining_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "remaining_m: ";
    rosidl_generator_traits::value_to_yaml(msg.remaining_m, out);
    out << "\n";
  }

  // member: clearance_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "clearance_m: ";
    rosidl_generator_traits::value_to_yaml(msg.clearance_m, out);
    out << "\n";
  }

  // member: plan_age_s
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "plan_age_s: ";
    rosidl_generator_traits::value_to_yaml(msg.plan_age_s, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const NavStatus & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace go2_msgs

namespace rosidl_generator_traits
{

[[deprecated("use go2_msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const go2_msgs::msg::NavStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  go2_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use go2_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const go2_msgs::msg::NavStatus & msg)
{
  return go2_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<go2_msgs::msg::NavStatus>()
{
  return "go2_msgs::msg::NavStatus";
}

template<>
inline const char * name<go2_msgs::msg::NavStatus>()
{
  return "go2_msgs/msg/NavStatus";
}

template<>
struct has_fixed_size<go2_msgs::msg::NavStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<go2_msgs::msg::NavStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<go2_msgs::msg::NavStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // GO2_MSGS__MSG__DETAIL__NAV_STATUS__TRAITS_HPP_
