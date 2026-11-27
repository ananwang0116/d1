// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from go2_msgs:msg/NavGoal.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__NAV_GOAL__TRAITS_HPP_
#define GO2_MSGS__MSG__DETAIL__NAV_GOAL__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "go2_msgs/msg/detail/nav_goal__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace go2_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const NavGoal & msg,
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

  // member: active
  {
    out << "active: ";
    rosidl_generator_traits::value_to_yaml(msg.active, out);
    out << ", ";
  }

  // member: x
  {
    out << "x: ";
    rosidl_generator_traits::value_to_yaml(msg.x, out);
    out << ", ";
  }

  // member: y
  {
    out << "y: ";
    rosidl_generator_traits::value_to_yaml(msg.y, out);
    out << ", ";
  }

  // member: radius_m
  {
    out << "radius_m: ";
    rosidl_generator_traits::value_to_yaml(msg.radius_m, out);
    out << ", ";
  }

  // member: speed_pct
  {
    out << "speed_pct: ";
    rosidl_generator_traits::value_to_yaml(msg.speed_pct, out);
    out << ", ";
  }

  // member: use_yaw
  {
    out << "use_yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.use_yaw, out);
    out << ", ";
  }

  // member: yaw
  {
    out << "yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw, out);
    out << ", ";
  }

  // member: follow_path
  {
    out << "follow_path: ";
    rosidl_generator_traits::value_to_yaml(msg.follow_path, out);
    out << ", ";
  }

  // member: path_x
  {
    if (msg.path_x.size() == 0) {
      out << "path_x: []";
    } else {
      out << "path_x: [";
      size_t pending_items = msg.path_x.size();
      for (auto item : msg.path_x) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: path_y
  {
    if (msg.path_y.size() == 0) {
      out << "path_y: []";
    } else {
      out << "path_y: [";
      size_t pending_items = msg.path_y.size();
      for (auto item : msg.path_y) {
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
  const NavGoal & msg,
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

  // member: active
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "active: ";
    rosidl_generator_traits::value_to_yaml(msg.active, out);
    out << "\n";
  }

  // member: x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "x: ";
    rosidl_generator_traits::value_to_yaml(msg.x, out);
    out << "\n";
  }

  // member: y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "y: ";
    rosidl_generator_traits::value_to_yaml(msg.y, out);
    out << "\n";
  }

  // member: radius_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "radius_m: ";
    rosidl_generator_traits::value_to_yaml(msg.radius_m, out);
    out << "\n";
  }

  // member: speed_pct
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "speed_pct: ";
    rosidl_generator_traits::value_to_yaml(msg.speed_pct, out);
    out << "\n";
  }

  // member: use_yaw
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "use_yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.use_yaw, out);
    out << "\n";
  }

  // member: yaw
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw, out);
    out << "\n";
  }

  // member: follow_path
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "follow_path: ";
    rosidl_generator_traits::value_to_yaml(msg.follow_path, out);
    out << "\n";
  }

  // member: path_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.path_x.size() == 0) {
      out << "path_x: []\n";
    } else {
      out << "path_x:\n";
      for (auto item : msg.path_x) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: path_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.path_y.size() == 0) {
      out << "path_y: []\n";
    } else {
      out << "path_y:\n";
      for (auto item : msg.path_y) {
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

inline std::string to_yaml(const NavGoal & msg, bool use_flow_style = false)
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
  const go2_msgs::msg::NavGoal & msg,
  std::ostream & out, size_t indentation = 0)
{
  go2_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use go2_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const go2_msgs::msg::NavGoal & msg)
{
  return go2_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<go2_msgs::msg::NavGoal>()
{
  return "go2_msgs::msg::NavGoal";
}

template<>
inline const char * name<go2_msgs::msg::NavGoal>()
{
  return "go2_msgs/msg/NavGoal";
}

template<>
struct has_fixed_size<go2_msgs::msg::NavGoal>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<go2_msgs::msg::NavGoal>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<go2_msgs::msg::NavGoal>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // GO2_MSGS__MSG__DETAIL__NAV_GOAL__TRAITS_HPP_
