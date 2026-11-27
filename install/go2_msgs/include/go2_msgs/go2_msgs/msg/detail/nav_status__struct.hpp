// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from go2_msgs:msg/NavStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__NAV_STATUS__STRUCT_HPP_
#define GO2_MSGS__MSG__DETAIL__NAV_STATUS__STRUCT_HPP_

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
# define DEPRECATED__go2_msgs__msg__NavStatus __attribute__((deprecated))
#else
# define DEPRECATED__go2_msgs__msg__NavStatus __declspec(deprecated)
#endif

namespace go2_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct NavStatus_
{
  using Type = NavStatus_<ContainerAllocator>;

  explicit NavStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = "";
      this->state = 0;
      this->reason = "";
      this->remaining_m = 0.0;
      this->clearance_m = 0.0;
      this->plan_age_s = 0.0;
    }
  }

  explicit NavStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    id(_alloc),
    reason(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = "";
      this->state = 0;
      this->reason = "";
      this->remaining_m = 0.0;
      this->clearance_m = 0.0;
      this->plan_age_s = 0.0;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _id_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _id_type id;
  using _state_type =
    uint8_t;
  _state_type state;
  using _reason_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _reason_type reason;
  using _remaining_m_type =
    double;
  _remaining_m_type remaining_m;
  using _clearance_m_type =
    double;
  _clearance_m_type clearance_m;
  using _plan_age_s_type =
    double;
  _plan_age_s_type plan_age_s;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__id(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->id = _arg;
    return *this;
  }
  Type & set__state(
    const uint8_t & _arg)
  {
    this->state = _arg;
    return *this;
  }
  Type & set__reason(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->reason = _arg;
    return *this;
  }
  Type & set__remaining_m(
    const double & _arg)
  {
    this->remaining_m = _arg;
    return *this;
  }
  Type & set__clearance_m(
    const double & _arg)
  {
    this->clearance_m = _arg;
    return *this;
  }
  Type & set__plan_age_s(
    const double & _arg)
  {
    this->plan_age_s = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t IDLE =
    0u;
  static constexpr uint8_t FOLLOWING =
    1u;
  static constexpr uint8_t ARRIVED =
    2u;
  static constexpr uint8_t FAILED =
    3u;

  // pointer types
  using RawPtr =
    go2_msgs::msg::NavStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const go2_msgs::msg::NavStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<go2_msgs::msg::NavStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<go2_msgs::msg::NavStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::NavStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::NavStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::NavStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::NavStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<go2_msgs::msg::NavStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<go2_msgs::msg::NavStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__go2_msgs__msg__NavStatus
    std::shared_ptr<go2_msgs::msg::NavStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__go2_msgs__msg__NavStatus
    std::shared_ptr<go2_msgs::msg::NavStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const NavStatus_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->id != other.id) {
      return false;
    }
    if (this->state != other.state) {
      return false;
    }
    if (this->reason != other.reason) {
      return false;
    }
    if (this->remaining_m != other.remaining_m) {
      return false;
    }
    if (this->clearance_m != other.clearance_m) {
      return false;
    }
    if (this->plan_age_s != other.plan_age_s) {
      return false;
    }
    return true;
  }
  bool operator!=(const NavStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct NavStatus_

// alias to use template instance with default allocator
using NavStatus =
  go2_msgs::msg::NavStatus_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t NavStatus_<ContainerAllocator>::IDLE;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t NavStatus_<ContainerAllocator>::FOLLOWING;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t NavStatus_<ContainerAllocator>::ARRIVED;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t NavStatus_<ContainerAllocator>::FAILED;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__NAV_STATUS__STRUCT_HPP_
