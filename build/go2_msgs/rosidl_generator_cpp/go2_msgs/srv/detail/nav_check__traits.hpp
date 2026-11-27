// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from go2_msgs:srv/NavCheck.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__SRV__DETAIL__NAV_CHECK__TRAITS_HPP_
#define GO2_MSGS__SRV__DETAIL__NAV_CHECK__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "go2_msgs/srv/detail/nav_check__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace go2_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const NavCheck_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: x
  {
    if (msg.x.size() == 0) {
      out << "x: []";
    } else {
      out << "x: [";
      size_t pending_items = msg.x.size();
      for (auto item : msg.x) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: y
  {
    if (msg.y.size() == 0) {
      out << "y: []";
    } else {
      out << "y: [";
      size_t pending_items = msg.y.size();
      for (auto item : msg.y) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: radius_m
  {
    if (msg.radius_m.size() == 0) {
      out << "radius_m: []";
    } else {
      out << "radius_m: [";
      size_t pending_items = msg.radius_m.size();
      for (auto item : msg.radius_m) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: path_off
  {
    if (msg.path_off.size() == 0) {
      out << "path_off: []";
    } else {
      out << "path_off: [";
      size_t pending_items = msg.path_off.size();
      for (auto item : msg.path_off) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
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
    out << ", ";
  }

  // member: use_start
  {
    out << "use_start: ";
    rosidl_generator_traits::value_to_yaml(msg.use_start, out);
    out << ", ";
  }

  // member: start_x
  {
    out << "start_x: ";
    rosidl_generator_traits::value_to_yaml(msg.start_x, out);
    out << ", ";
  }

  // member: start_y
  {
    out << "start_y: ";
    rosidl_generator_traits::value_to_yaml(msg.start_y, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const NavCheck_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.x.size() == 0) {
      out << "x: []\n";
    } else {
      out << "x:\n";
      for (auto item : msg.x) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.y.size() == 0) {
      out << "y: []\n";
    } else {
      out << "y:\n";
      for (auto item : msg.y) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: radius_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.radius_m.size() == 0) {
      out << "radius_m: []\n";
    } else {
      out << "radius_m:\n";
      for (auto item : msg.radius_m) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: path_off
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.path_off.size() == 0) {
      out << "path_off: []\n";
    } else {
      out << "path_off:\n";
      for (auto item : msg.path_off) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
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

  // member: use_start
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "use_start: ";
    rosidl_generator_traits::value_to_yaml(msg.use_start, out);
    out << "\n";
  }

  // member: start_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "start_x: ";
    rosidl_generator_traits::value_to_yaml(msg.start_x, out);
    out << "\n";
  }

  // member: start_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "start_y: ";
    rosidl_generator_traits::value_to_yaml(msg.start_y, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const NavCheck_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace go2_msgs

namespace rosidl_generator_traits
{

[[deprecated("use go2_msgs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const go2_msgs::srv::NavCheck_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  go2_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use go2_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const go2_msgs::srv::NavCheck_Request & msg)
{
  return go2_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<go2_msgs::srv::NavCheck_Request>()
{
  return "go2_msgs::srv::NavCheck_Request";
}

template<>
inline const char * name<go2_msgs::srv::NavCheck_Request>()
{
  return "go2_msgs/srv/NavCheck_Request";
}

template<>
struct has_fixed_size<go2_msgs::srv::NavCheck_Request>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<go2_msgs::srv::NavCheck_Request>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<go2_msgs::srv::NavCheck_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace go2_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const NavCheck_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: available
  {
    out << "available: ";
    rosidl_generator_traits::value_to_yaml(msg.available, out);
    out << ", ";
  }

  // member: ok
  {
    if (msg.ok.size() == 0) {
      out << "ok: []";
    } else {
      out << "ok: [";
      size_t pending_items = msg.ok.size();
      for (auto item : msg.ok) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: reason
  {
    if (msg.reason.size() == 0) {
      out << "reason: []";
    } else {
      out << "reason: [";
      size_t pending_items = msg.reason.size();
      for (auto item : msg.reason) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: leg_m
  {
    if (msg.leg_m.size() == 0) {
      out << "leg_m: []";
    } else {
      out << "leg_m: [";
      size_t pending_items = msg.leg_m.size();
      for (auto item : msg.leg_m) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: leg_path_off
  {
    if (msg.leg_path_off.size() == 0) {
      out << "leg_path_off: []";
    } else {
      out << "leg_path_off: [";
      size_t pending_items = msg.leg_path_off.size();
      for (auto item : msg.leg_path_off) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: leg_path_x
  {
    if (msg.leg_path_x.size() == 0) {
      out << "leg_path_x: []";
    } else {
      out << "leg_path_x: [";
      size_t pending_items = msg.leg_path_x.size();
      for (auto item : msg.leg_path_x) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: leg_path_y
  {
    if (msg.leg_path_y.size() == 0) {
      out << "leg_path_y: []";
    } else {
      out << "leg_path_y: [";
      size_t pending_items = msg.leg_path_y.size();
      for (auto item : msg.leg_path_y) {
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
  const NavCheck_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: available
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "available: ";
    rosidl_generator_traits::value_to_yaml(msg.available, out);
    out << "\n";
  }

  // member: ok
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.ok.size() == 0) {
      out << "ok: []\n";
    } else {
      out << "ok:\n";
      for (auto item : msg.ok) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: reason
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.reason.size() == 0) {
      out << "reason: []\n";
    } else {
      out << "reason:\n";
      for (auto item : msg.reason) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: leg_m
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.leg_m.size() == 0) {
      out << "leg_m: []\n";
    } else {
      out << "leg_m:\n";
      for (auto item : msg.leg_m) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: leg_path_off
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.leg_path_off.size() == 0) {
      out << "leg_path_off: []\n";
    } else {
      out << "leg_path_off:\n";
      for (auto item : msg.leg_path_off) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: leg_path_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.leg_path_x.size() == 0) {
      out << "leg_path_x: []\n";
    } else {
      out << "leg_path_x:\n";
      for (auto item : msg.leg_path_x) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: leg_path_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.leg_path_y.size() == 0) {
      out << "leg_path_y: []\n";
    } else {
      out << "leg_path_y:\n";
      for (auto item : msg.leg_path_y) {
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

inline std::string to_yaml(const NavCheck_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace go2_msgs

namespace rosidl_generator_traits
{

[[deprecated("use go2_msgs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const go2_msgs::srv::NavCheck_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  go2_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use go2_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const go2_msgs::srv::NavCheck_Response & msg)
{
  return go2_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<go2_msgs::srv::NavCheck_Response>()
{
  return "go2_msgs::srv::NavCheck_Response";
}

template<>
inline const char * name<go2_msgs::srv::NavCheck_Response>()
{
  return "go2_msgs/srv/NavCheck_Response";
}

template<>
struct has_fixed_size<go2_msgs::srv::NavCheck_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<go2_msgs::srv::NavCheck_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<go2_msgs::srv::NavCheck_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<go2_msgs::srv::NavCheck>()
{
  return "go2_msgs::srv::NavCheck";
}

template<>
inline const char * name<go2_msgs::srv::NavCheck>()
{
  return "go2_msgs/srv/NavCheck";
}

template<>
struct has_fixed_size<go2_msgs::srv::NavCheck>
  : std::integral_constant<
    bool,
    has_fixed_size<go2_msgs::srv::NavCheck_Request>::value &&
    has_fixed_size<go2_msgs::srv::NavCheck_Response>::value
  >
{
};

template<>
struct has_bounded_size<go2_msgs::srv::NavCheck>
  : std::integral_constant<
    bool,
    has_bounded_size<go2_msgs::srv::NavCheck_Request>::value &&
    has_bounded_size<go2_msgs::srv::NavCheck_Response>::value
  >
{
};

template<>
struct is_service<go2_msgs::srv::NavCheck>
  : std::true_type
{
};

template<>
struct is_service_request<go2_msgs::srv::NavCheck_Request>
  : std::true_type
{
};

template<>
struct is_service_response<go2_msgs::srv::NavCheck_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // GO2_MSGS__SRV__DETAIL__NAV_CHECK__TRAITS_HPP_
