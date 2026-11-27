// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from go2_msgs:msg/TaskStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__TASK_STATUS__TRAITS_HPP_
#define GO2_MSGS__MSG__DETAIL__TASK_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "go2_msgs/msg/detail/task_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace go2_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const TaskStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: mission
  {
    out << "mission: ";
    rosidl_generator_traits::value_to_yaml(msg.mission, out);
    out << ", ";
  }

  // member: mode
  {
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << ", ";
  }

  // member: waypoint_index
  {
    out << "waypoint_index: ";
    rosidl_generator_traits::value_to_yaml(msg.waypoint_index, out);
    out << ", ";
  }

  // member: waypoint_count
  {
    out << "waypoint_count: ";
    rosidl_generator_traits::value_to_yaml(msg.waypoint_count, out);
    out << ", ";
  }

  // member: waypoint_state
  {
    out << "waypoint_state: ";
    rosidl_generator_traits::value_to_yaml(msg.waypoint_state, out);
    out << ", ";
  }

  // member: budget_used_s
  {
    out << "budget_used_s: ";
    rosidl_generator_traits::value_to_yaml(msg.budget_used_s, out);
    out << ", ";
  }

  // member: tries
  {
    out << "tries: ";
    rosidl_generator_traits::value_to_yaml(msg.tries, out);
    out << ", ";
  }

  // member: remaining_m
  {
    out << "remaining_m: ";
    rosidl_generator_traits::value_to_yaml(msg.remaining_m, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const TaskStatus & msg,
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

  // member: mission
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mission: ";
    rosidl_generator_traits::value_to_yaml(msg.mission, out);
    out << "\n";
  }

  // member: mode
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << "\n";
  }

  // member: waypoint_index
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "waypoint_index: ";
    rosidl_generator_traits::value_to_yaml(msg.waypoint_index, out);
    out << "\n";
  }

  // member: waypoint_count
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "waypoint_count: ";
    rosidl_generator_traits::value_to_yaml(msg.waypoint_count, out);
    out << "\n";
  }

  // member: waypoint_state
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "waypoint_state: ";
    rosidl_generator_traits::value_to_yaml(msg.waypoint_state, out);
    out << "\n";
  }

  // member: budget_used_s
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "budget_used_s: ";
    rosidl_generator_traits::value_to_yaml(msg.budget_used_s, out);
    out << "\n";
  }

  // member: tries
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "tries: ";
    rosidl_generator_traits::value_to_yaml(msg.tries, out);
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
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const TaskStatus & msg, bool use_flow_style = false)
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
  const go2_msgs::msg::TaskStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  go2_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use go2_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const go2_msgs::msg::TaskStatus & msg)
{
  return go2_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<go2_msgs::msg::TaskStatus>()
{
  return "go2_msgs::msg::TaskStatus";
}

template<>
inline const char * name<go2_msgs::msg::TaskStatus>()
{
  return "go2_msgs/msg/TaskStatus";
}

template<>
struct has_fixed_size<go2_msgs::msg::TaskStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<go2_msgs::msg::TaskStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<go2_msgs::msg::TaskStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // GO2_MSGS__MSG__DETAIL__TASK_STATUS__TRAITS_HPP_
