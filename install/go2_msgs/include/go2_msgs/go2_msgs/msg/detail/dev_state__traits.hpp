// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from go2_msgs:msg/DevState.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__DEV_STATE__TRAITS_HPP_
#define GO2_MSGS__MSG__DETAIL__DEV_STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "go2_msgs/msg/detail/dev_state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace go2_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const DevState & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: error_code
  {
    out << "error_code: ";
    rosidl_generator_traits::value_to_yaml(msg.error_code, out);
    out << ", ";
  }

  // member: state_age_s
  {
    out << "state_age_s: ";
    rosidl_generator_traits::value_to_yaml(msg.state_age_s, out);
    out << ", ";
  }

  // member: fault
  {
    out << "fault: ";
    rosidl_generator_traits::value_to_yaml(msg.fault, out);
    out << ", ";
  }

  // member: fault_reason
  {
    out << "fault_reason: ";
    rosidl_generator_traits::value_to_yaml(msg.fault_reason, out);
    out << ", ";
  }

  // member: battery_v
  {
    out << "battery_v: ";
    rosidl_generator_traits::value_to_yaml(msg.battery_v, out);
    out << ", ";
  }

  // member: max_motor_temp_c
  {
    out << "max_motor_temp_c: ";
    rosidl_generator_traits::value_to_yaml(msg.max_motor_temp_c, out);
    out << ", ";
  }

  // member: gait_type
  {
    out << "gait_type: ";
    rosidl_generator_traits::value_to_yaml(msg.gait_type, out);
    out << ", ";
  }

  // member: mode
  {
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << ", ";
  }

  // member: body_height_m
  {
    out << "body_height_m: ";
    rosidl_generator_traits::value_to_yaml(msg.body_height_m, out);
    out << ", ";
  }

  // member: position_m
  {
    if (msg.position_m.size() == 0) {
      out << "position_m: []";
    } else {
      out << "position_m: [";
      size_t pending_items = msg.position_m.size();
      for (auto item : msg.position_m) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: velocity_mps
  {
    if (msg.velocity_mps.size() == 0) {
      out << "velocity_mps: []";
    } else {
      out << "velocity_mps: [";
      size_t pending_items = msg.velocity_mps.size();
      for (auto item : msg.velocity_mps) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: yaw_speed_radps
  {
    out << "yaw_speed_radps: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_speed_radps, out);
    out << ", ";
  }

  // member: roll_rad
  {
    out << "roll_rad: ";
    rosidl_generator_traits::value_to_yaml(msg.roll_rad, out);
    out << ", ";
  }

  // member: pitch_rad
  {
    out << "pitch_rad: ";
    rosidl_generator_traits::value_to_yaml(msg.pitch_rad, out);
    out << ", ";
  }

  // member: yaw_rad
  {
    out << "yaw_rad: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_rad, out);
    out << ", ";
  }

  // member: foot_force
  {
    if (msg.foot_force.size() == 0) {
      out << "foot_force: []";
    } else {
      out << "foot_force: [";
      size_t pending_items = msg.foot_force.size();
      for (auto item : msg.foot_force) {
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
  const DevState & msg,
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

  // member: error_code
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "error_code: ";
    rosidl_generator_traits::value_to_yaml(msg.error_code, out);
    out << "\n";
  }

  // member: state_age_s
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "state_age_s: ";
    rosidl_generator_traits::value_to_yaml(msg.state_age_s, out);
    out << "\n";
  }

  // member: fault
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "fault: ";
    rosidl_generator_traits::value_to_yaml(msg.fault, out);
    out << "\n";
  }

  // member: fault_reason
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "fault_reason: ";
    rosidl_generator_traits::value_to_yaml(msg.fault_reason, out);
    out << "\n";
  }

  // member: battery_v
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "battery_v: ";
    rosidl_generator_traits::value_to_yaml(msg.battery_v, out);
    out << "\n";
  }

  // member: max_motor_temp_c
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "max_motor_temp_c: ";
    rosidl_generator_traits::value_to_yaml(msg.max_motor_temp_c, out);
    out << "\n";
  }

  // member: gait_type
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "gait_type: ";
    rosidl_generator_traits::value_to_yaml(msg.gait_type, out);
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

  // member: body_height_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "body_height_m: ";
    rosidl_generator_traits::value_to_yaml(msg.body_height_m, out);
    out << "\n";
  }

  // member: position_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.position_m.size() == 0) {
      out << "position_m: []\n";
    } else {
      out << "position_m:\n";
      for (auto item : msg.position_m) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: velocity_mps
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.velocity_mps.size() == 0) {
      out << "velocity_mps: []\n";
    } else {
      out << "velocity_mps:\n";
      for (auto item : msg.velocity_mps) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: yaw_speed_radps
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "yaw_speed_radps: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_speed_radps, out);
    out << "\n";
  }

  // member: roll_rad
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "roll_rad: ";
    rosidl_generator_traits::value_to_yaml(msg.roll_rad, out);
    out << "\n";
  }

  // member: pitch_rad
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pitch_rad: ";
    rosidl_generator_traits::value_to_yaml(msg.pitch_rad, out);
    out << "\n";
  }

  // member: yaw_rad
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "yaw_rad: ";
    rosidl_generator_traits::value_to_yaml(msg.yaw_rad, out);
    out << "\n";
  }

  // member: foot_force
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.foot_force.size() == 0) {
      out << "foot_force: []\n";
    } else {
      out << "foot_force:\n";
      for (auto item : msg.foot_force) {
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

inline std::string to_yaml(const DevState & msg, bool use_flow_style = false)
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
  const go2_msgs::msg::DevState & msg,
  std::ostream & out, size_t indentation = 0)
{
  go2_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use go2_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const go2_msgs::msg::DevState & msg)
{
  return go2_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<go2_msgs::msg::DevState>()
{
  return "go2_msgs::msg::DevState";
}

template<>
inline const char * name<go2_msgs::msg::DevState>()
{
  return "go2_msgs/msg/DevState";
}

template<>
struct has_fixed_size<go2_msgs::msg::DevState>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<go2_msgs::msg::DevState>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<go2_msgs::msg::DevState>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // GO2_MSGS__MSG__DETAIL__DEV_STATE__TRAITS_HPP_
