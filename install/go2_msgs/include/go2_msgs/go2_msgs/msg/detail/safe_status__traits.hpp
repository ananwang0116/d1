// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from go2_msgs:msg/SafeStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__SAFE_STATUS__TRAITS_HPP_
#define GO2_MSGS__MSG__DETAIL__SAFE_STATUS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "go2_msgs/msg/detail/safe_status__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace go2_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const SafeStatus & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: limiting
  {
    out << "limiting: ";
    rosidl_generator_traits::value_to_yaml(msg.limiting, out);
    out << ", ";
  }

  // member: direction
  {
    out << "direction: ";
    rosidl_generator_traits::value_to_yaml(msg.direction, out);
    out << ", ";
  }

  // member: reason
  {
    out << "reason: ";
    rosidl_generator_traits::value_to_yaml(msg.reason, out);
    out << ", ";
  }

  // member: gap_m
  {
    out << "gap_m: ";
    rosidl_generator_traits::value_to_yaml(msg.gap_m, out);
    out << ", ";
  }

  // member: brake_distance_m
  {
    out << "brake_distance_m: ";
    rosidl_generator_traits::value_to_yaml(msg.brake_distance_m, out);
    out << ", ";
  }

  // member: cmd_in
  {
    if (msg.cmd_in.size() == 0) {
      out << "cmd_in: []";
    } else {
      out << "cmd_in: [";
      size_t pending_items = msg.cmd_in.size();
      for (auto item : msg.cmd_in) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: cmd_out
  {
    if (msg.cmd_out.size() == 0) {
      out << "cmd_out: []";
    } else {
      out << "cmd_out: [";
      size_t pending_items = msg.cmd_out.size();
      for (auto item : msg.cmd_out) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const SafeStatus & msg,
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

  // member: limiting
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "limiting: ";
    rosidl_generator_traits::value_to_yaml(msg.limiting, out);
    out << "\n";
  }

  // member: direction
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "direction: ";
    rosidl_generator_traits::value_to_yaml(msg.direction, out);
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

  // member: gap_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "gap_m: ";
    rosidl_generator_traits::value_to_yaml(msg.gap_m, out);
    out << "\n";
  }

  // member: brake_distance_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "brake_distance_m: ";
    rosidl_generator_traits::value_to_yaml(msg.brake_distance_m, out);
    out << "\n";
  }

  // member: cmd_in
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.cmd_in.size() == 0) {
      out << "cmd_in: []\n";
    } else {
      out << "cmd_in:\n";
      for (auto item : msg.cmd_in) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: cmd_out
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.cmd_out.size() == 0) {
      out << "cmd_out: []\n";
    } else {
      out << "cmd_out:\n";
      for (auto item : msg.cmd_out) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const SafeStatus & msg, bool use_flow_style = false)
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
  const go2_msgs::msg::SafeStatus & msg,
  std::ostream & out, size_t indentation = 0)
{
  go2_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use go2_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const go2_msgs::msg::SafeStatus & msg)
{
  return go2_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<go2_msgs::msg::SafeStatus>()
{
  return "go2_msgs::msg::SafeStatus";
}

template<>
inline const char * name<go2_msgs::msg::SafeStatus>()
{
  return "go2_msgs/msg/SafeStatus";
}

template<>
struct has_fixed_size<go2_msgs::msg::SafeStatus>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<go2_msgs::msg::SafeStatus>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<go2_msgs::msg::SafeStatus>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // GO2_MSGS__MSG__DETAIL__SAFE_STATUS__TRAITS_HPP_
