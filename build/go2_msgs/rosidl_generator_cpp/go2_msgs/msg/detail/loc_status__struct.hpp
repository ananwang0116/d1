// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from go2_msgs:msg/LocStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__LOC_STATUS__STRUCT_HPP_
#define GO2_MSGS__MSG__DETAIL__LOC_STATUS__STRUCT_HPP_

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
# define DEPRECATED__go2_msgs__msg__LocStatus __attribute__((deprecated))
#else
# define DEPRECATED__go2_msgs__msg__LocStatus __declspec(deprecated)
#endif

namespace go2_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct LocStatus_
{
  using Type = LocStatus_<ContainerAllocator>;

  explicit LocStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->state = 0;
      this->reason = "";
      this->kilo_age_s = 0.0;
      this->map_score = 0.0;
    }
  }

  explicit LocStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    reason(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->state = 0;
      this->reason = "";
      this->kilo_age_s = 0.0;
      this->map_score = 0.0;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _state_type =
    uint8_t;
  _state_type state;
  using _reason_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _reason_type reason;
  using _kilo_age_s_type =
    double;
  _kilo_age_s_type kilo_age_s;
  using _map_score_type =
    double;
  _map_score_type map_score;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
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
  Type & set__kilo_age_s(
    const double & _arg)
  {
    this->kilo_age_s = _arg;
    return *this;
  }
  Type & set__map_score(
    const double & _arg)
  {
    this->map_score = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t OK =
    0u;
  static constexpr uint8_t DEGRADED =
    1u;
  static constexpr uint8_t LOST =
    2u;

  // pointer types
  using RawPtr =
    go2_msgs::msg::LocStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const go2_msgs::msg::LocStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<go2_msgs::msg::LocStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<go2_msgs::msg::LocStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::LocStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::LocStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::LocStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::LocStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<go2_msgs::msg::LocStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<go2_msgs::msg::LocStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__go2_msgs__msg__LocStatus
    std::shared_ptr<go2_msgs::msg::LocStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__go2_msgs__msg__LocStatus
    std::shared_ptr<go2_msgs::msg::LocStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const LocStatus_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->state != other.state) {
      return false;
    }
    if (this->reason != other.reason) {
      return false;
    }
    if (this->kilo_age_s != other.kilo_age_s) {
      return false;
    }
    if (this->map_score != other.map_score) {
      return false;
    }
    return true;
  }
  bool operator!=(const LocStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct LocStatus_

// alias to use template instance with default allocator
using LocStatus =
  go2_msgs::msg::LocStatus_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t LocStatus_<ContainerAllocator>::OK;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t LocStatus_<ContainerAllocator>::DEGRADED;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t LocStatus_<ContainerAllocator>::LOST;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__LOC_STATUS__STRUCT_HPP_
