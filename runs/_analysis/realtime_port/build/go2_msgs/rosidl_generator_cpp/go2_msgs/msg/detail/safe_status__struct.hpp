// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from go2_msgs:msg/SafeStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__SAFE_STATUS__STRUCT_HPP_
#define GO2_MSGS__MSG__DETAIL__SAFE_STATUS__STRUCT_HPP_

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
# define DEPRECATED__go2_msgs__msg__SafeStatus __attribute__((deprecated))
#else
# define DEPRECATED__go2_msgs__msg__SafeStatus __declspec(deprecated)
#endif

namespace go2_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct SafeStatus_
{
  using Type = SafeStatus_<ContainerAllocator>;

  explicit SafeStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->limiting = false;
      this->direction = "";
      this->reason = "";
      this->gap_m = 0.0;
      this->brake_distance_m = 0.0;
      std::fill<typename std::array<double, 3>::iterator, double>(this->cmd_in.begin(), this->cmd_in.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->cmd_out.begin(), this->cmd_out.end(), 0.0);
    }
  }

  explicit SafeStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    direction(_alloc),
    reason(_alloc),
    cmd_in(_alloc),
    cmd_out(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->limiting = false;
      this->direction = "";
      this->reason = "";
      this->gap_m = 0.0;
      this->brake_distance_m = 0.0;
      std::fill<typename std::array<double, 3>::iterator, double>(this->cmd_in.begin(), this->cmd_in.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->cmd_out.begin(), this->cmd_out.end(), 0.0);
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _limiting_type =
    bool;
  _limiting_type limiting;
  using _direction_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _direction_type direction;
  using _reason_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _reason_type reason;
  using _gap_m_type =
    double;
  _gap_m_type gap_m;
  using _brake_distance_m_type =
    double;
  _brake_distance_m_type brake_distance_m;
  using _cmd_in_type =
    std::array<double, 3>;
  _cmd_in_type cmd_in;
  using _cmd_out_type =
    std::array<double, 3>;
  _cmd_out_type cmd_out;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__limiting(
    const bool & _arg)
  {
    this->limiting = _arg;
    return *this;
  }
  Type & set__direction(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->direction = _arg;
    return *this;
  }
  Type & set__reason(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->reason = _arg;
    return *this;
  }
  Type & set__gap_m(
    const double & _arg)
  {
    this->gap_m = _arg;
    return *this;
  }
  Type & set__brake_distance_m(
    const double & _arg)
  {
    this->brake_distance_m = _arg;
    return *this;
  }
  Type & set__cmd_in(
    const std::array<double, 3> & _arg)
  {
    this->cmd_in = _arg;
    return *this;
  }
  Type & set__cmd_out(
    const std::array<double, 3> & _arg)
  {
    this->cmd_out = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    go2_msgs::msg::SafeStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const go2_msgs::msg::SafeStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<go2_msgs::msg::SafeStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<go2_msgs::msg::SafeStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::SafeStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::SafeStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::SafeStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::SafeStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<go2_msgs::msg::SafeStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<go2_msgs::msg::SafeStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__go2_msgs__msg__SafeStatus
    std::shared_ptr<go2_msgs::msg::SafeStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__go2_msgs__msg__SafeStatus
    std::shared_ptr<go2_msgs::msg::SafeStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SafeStatus_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->limiting != other.limiting) {
      return false;
    }
    if (this->direction != other.direction) {
      return false;
    }
    if (this->reason != other.reason) {
      return false;
    }
    if (this->gap_m != other.gap_m) {
      return false;
    }
    if (this->brake_distance_m != other.brake_distance_m) {
      return false;
    }
    if (this->cmd_in != other.cmd_in) {
      return false;
    }
    if (this->cmd_out != other.cmd_out) {
      return false;
    }
    return true;
  }
  bool operator!=(const SafeStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SafeStatus_

// alias to use template instance with default allocator
using SafeStatus =
  go2_msgs::msg::SafeStatus_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__SAFE_STATUS__STRUCT_HPP_
