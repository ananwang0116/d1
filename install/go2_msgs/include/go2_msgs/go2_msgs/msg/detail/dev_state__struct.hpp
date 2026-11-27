// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from go2_msgs:msg/DevState.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__DEV_STATE__STRUCT_HPP_
#define GO2_MSGS__MSG__DETAIL__DEV_STATE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__go2_msgs__msg__DevState __attribute__((deprecated))
#else
# define DEPRECATED__go2_msgs__msg__DevState __declspec(deprecated)
#endif

namespace go2_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct DevState_
{
  using Type = DevState_<ContainerAllocator>;

  explicit DevState_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->error_code = 0l;
      this->state_age_s = 0.0;
      this->fault = false;
      this->fault_reason = "";
      this->battery_v = 0.0;
      this->max_motor_temp_c = 0.0;
      this->gait_type = 0;
      this->mode = 0;
      this->body_height_m = 0.0;
      std::fill<typename std::array<double, 3>::iterator, double>(this->position_m.begin(), this->position_m.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->velocity_mps.begin(), this->velocity_mps.end(), 0.0);
      this->yaw_speed_radps = 0.0;
      this->roll_rad = 0.0;
      this->pitch_rad = 0.0;
      this->yaw_rad = 0.0;
      std::fill<typename std::array<double, 4>::iterator, double>(this->foot_force.begin(), this->foot_force.end(), 0.0);
    }
  }

  explicit DevState_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    fault_reason(_alloc),
    position_m(_alloc),
    velocity_mps(_alloc),
    foot_force(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->error_code = 0l;
      this->state_age_s = 0.0;
      this->fault = false;
      this->fault_reason = "";
      this->battery_v = 0.0;
      this->max_motor_temp_c = 0.0;
      this->gait_type = 0;
      this->mode = 0;
      this->body_height_m = 0.0;
      std::fill<typename std::array<double, 3>::iterator, double>(this->position_m.begin(), this->position_m.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->velocity_mps.begin(), this->velocity_mps.end(), 0.0);
      this->yaw_speed_radps = 0.0;
      this->roll_rad = 0.0;
      this->pitch_rad = 0.0;
      this->yaw_rad = 0.0;
      std::fill<typename std::array<double, 4>::iterator, double>(this->foot_force.begin(), this->foot_force.end(), 0.0);
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _error_code_type =
    int32_t;
  _error_code_type error_code;
  using _state_age_s_type =
    double;
  _state_age_s_type state_age_s;
  using _fault_type =
    bool;
  _fault_type fault;
  using _fault_reason_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _fault_reason_type fault_reason;
  using _battery_v_type =
    double;
  _battery_v_type battery_v;
  using _max_motor_temp_c_type =
    double;
  _max_motor_temp_c_type max_motor_temp_c;
  using _gait_type_type =
    uint8_t;
  _gait_type_type gait_type;
  using _mode_type =
    uint8_t;
  _mode_type mode;
  using _body_height_m_type =
    double;
  _body_height_m_type body_height_m;
  using _position_m_type =
    std::array<double, 3>;
  _position_m_type position_m;
  using _velocity_mps_type =
    std::array<double, 3>;
  _velocity_mps_type velocity_mps;
  using _yaw_speed_radps_type =
    double;
  _yaw_speed_radps_type yaw_speed_radps;
  using _roll_rad_type =
    double;
  _roll_rad_type roll_rad;
  using _pitch_rad_type =
    double;
  _pitch_rad_type pitch_rad;
  using _yaw_rad_type =
    double;
  _yaw_rad_type yaw_rad;
  using _foot_force_type =
    std::array<double, 4>;
  _foot_force_type foot_force;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__error_code(
    const int32_t & _arg)
  {
    this->error_code = _arg;
    return *this;
  }
  Type & set__state_age_s(
    const double & _arg)
  {
    this->state_age_s = _arg;
    return *this;
  }
  Type & set__fault(
    const bool & _arg)
  {
    this->fault = _arg;
    return *this;
  }
  Type & set__fault_reason(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->fault_reason = _arg;
    return *this;
  }
  Type & set__battery_v(
    const double & _arg)
  {
    this->battery_v = _arg;
    return *this;
  }
  Type & set__max_motor_temp_c(
    const double & _arg)
  {
    this->max_motor_temp_c = _arg;
    return *this;
  }
  Type & set__gait_type(
    const uint8_t & _arg)
  {
    this->gait_type = _arg;
    return *this;
  }
  Type & set__mode(
    const uint8_t & _arg)
  {
    this->mode = _arg;
    return *this;
  }
  Type & set__body_height_m(
    const double & _arg)
  {
    this->body_height_m = _arg;
    return *this;
  }
  Type & set__position_m(
    const std::array<double, 3> & _arg)
  {
    this->position_m = _arg;
    return *this;
  }
  Type & set__velocity_mps(
    const std::array<double, 3> & _arg)
  {
    this->velocity_mps = _arg;
    return *this;
  }
  Type & set__yaw_speed_radps(
    const double & _arg)
  {
    this->yaw_speed_radps = _arg;
    return *this;
  }
  Type & set__roll_rad(
    const double & _arg)
  {
    this->roll_rad = _arg;
    return *this;
  }
  Type & set__pitch_rad(
    const double & _arg)
  {
    this->pitch_rad = _arg;
    return *this;
  }
  Type & set__yaw_rad(
    const double & _arg)
  {
    this->yaw_rad = _arg;
    return *this;
  }
  Type & set__foot_force(
    const std::array<double, 4> & _arg)
  {
    this->foot_force = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    go2_msgs::msg::DevState_<ContainerAllocator> *;
  using ConstRawPtr =
    const go2_msgs::msg::DevState_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<go2_msgs::msg::DevState_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<go2_msgs::msg::DevState_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::DevState_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::DevState_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::DevState_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::DevState_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<go2_msgs::msg::DevState_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<go2_msgs::msg::DevState_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__go2_msgs__msg__DevState
    std::shared_ptr<go2_msgs::msg::DevState_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__go2_msgs__msg__DevState
    std::shared_ptr<go2_msgs::msg::DevState_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DevState_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->error_code != other.error_code) {
      return false;
    }
    if (this->state_age_s != other.state_age_s) {
      return false;
    }
    if (this->fault != other.fault) {
      return false;
    }
    if (this->fault_reason != other.fault_reason) {
      return false;
    }
    if (this->battery_v != other.battery_v) {
      return false;
    }
    if (this->max_motor_temp_c != other.max_motor_temp_c) {
      return false;
    }
    if (this->gait_type != other.gait_type) {
      return false;
    }
    if (this->mode != other.mode) {
      return false;
    }
    if (this->body_height_m != other.body_height_m) {
      return false;
    }
    if (this->position_m != other.position_m) {
      return false;
    }
    if (this->velocity_mps != other.velocity_mps) {
      return false;
    }
    if (this->yaw_speed_radps != other.yaw_speed_radps) {
      return false;
    }
    if (this->roll_rad != other.roll_rad) {
      return false;
    }
    if (this->pitch_rad != other.pitch_rad) {
      return false;
    }
    if (this->yaw_rad != other.yaw_rad) {
      return false;
    }
    if (this->foot_force != other.foot_force) {
      return false;
    }
    return true;
  }
  bool operator!=(const DevState_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DevState_

// alias to use template instance with default allocator
using DevState =
  go2_msgs::msg::DevState_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__DEV_STATE__STRUCT_HPP_
