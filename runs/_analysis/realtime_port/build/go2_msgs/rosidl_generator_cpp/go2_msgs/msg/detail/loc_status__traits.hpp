// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from go2_msgs:msg/LocStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__LOC_STATUS__TRAITS_HPP_
#define GO2_MSGS__MSG__DETAIL__LOC_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "go2_msgs/msg/detail/loc_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace go2_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const LocStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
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

  // member: kilo_age_s
  {
    out << "kilo_age_s: ";
    rosidl_generator_traits::value_to_yaml(msg.kilo_age_s, out);
    out << ", ";
  }

  // member: map_score
  {
    out << "map_score: ";
    rosidl_generator_traits::value_to_yaml(msg.map_score, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const LocStatus & msg,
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

  // member: kilo_age_s
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "kilo_age_s: ";
    rosidl_generator_traits::value_to_yaml(msg.kilo_age_s, out);
    out << "\n";
  }

  // member: map_score
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "map_score: ";
    rosidl_generator_traits::value_to_yaml(msg.map_score, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const LocStatus & msg, bool use_flow_style = false)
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
  const go2_msgs::msg::LocStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  go2_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use go2_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const go2_msgs::msg::LocStatus & msg)
{
  return go2_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<go2_msgs::msg::LocStatus>()
{
  return "go2_msgs::msg::LocStatus";
}

template<>
inline const char * name<go2_msgs::msg::LocStatus>()
{
  return "go2_msgs/msg/LocStatus";
}

template<>
struct has_fixed_size<go2_msgs::msg::LocStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<go2_msgs::msg::LocStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<go2_msgs::msg::LocStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // GO2_MSGS__MSG__DETAIL__LOC_STATUS__TRAITS_HPP_
