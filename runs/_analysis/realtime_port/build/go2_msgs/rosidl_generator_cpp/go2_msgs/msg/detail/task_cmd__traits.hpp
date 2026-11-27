// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from go2_msgs:msg/TaskCmd.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__TASK_CMD__TRAITS_HPP_
#define GO2_MSGS__MSG__DETAIL__TASK_CMD__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "go2_msgs/msg/detail/task_cmd__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace go2_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const TaskCmd & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: command
  {
    out << "command: ";
    rosidl_generator_traits::value_to_yaml(msg.command, out);
    out << ", ";
  }

  // member: arg
  {
    out << "arg: ";
    rosidl_generator_traits::value_to_yaml(msg.arg, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const TaskCmd & msg,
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

  // member: command
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "command: ";
    rosidl_generator_traits::value_to_yaml(msg.command, out);
    out << "\n";
  }

  // member: arg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "arg: ";
    rosidl_generator_traits::value_to_yaml(msg.arg, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const TaskCmd & msg, bool use_flow_style = false)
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
  const go2_msgs::msg::TaskCmd & msg,
  std::ostream & out, size_t indentation = 0)
{
  go2_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use go2_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const go2_msgs::msg::TaskCmd & msg)
{
  return go2_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<go2_msgs::msg::TaskCmd>()
{
  return "go2_msgs::msg::TaskCmd";
}

template<>
inline const char * name<go2_msgs::msg::TaskCmd>()
{
  return "go2_msgs/msg/TaskCmd";
}

template<>
struct has_fixed_size<go2_msgs::msg::TaskCmd>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<go2_msgs::msg::TaskCmd>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<go2_msgs::msg::TaskCmd>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // GO2_MSGS__MSG__DETAIL__TASK_CMD__TRAITS_HPP_
