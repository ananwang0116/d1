// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from go2_msgs:msg/TaskStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__TASK_STATUS__STRUCT_HPP_
#define GO2_MSGS__MSG__DETAIL__TASK_STATUS__STRUCT_HPP_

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
# define DEPRECATED__go2_msgs__msg__TaskStatus __attribute__((deprecated))
#else
# define DEPRECATED__go2_msgs__msg__TaskStatus __declspec(deprecated)
#endif

namespace go2_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct TaskStatus_
{
  using Type = TaskStatus_<ContainerAllocator>;

  explicit TaskStatus_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mission = "";
      this->mode = "";
      this->waypoint_index = 0l;
      this->waypoint_count = 0l;
      this->waypoint_state = "";
      this->budget_used_s = 0.0;
      this->tries = 0l;
      this->remaining_m = 0.0;
    }
  }

  explicit TaskStatus_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    mission(_alloc),
    mode(_alloc),
    waypoint_state(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mission = "";
      this->mode = "";
      this->waypoint_index = 0l;
      this->waypoint_count = 0l;
      this->waypoint_state = "";
      this->budget_used_s = 0.0;
      this->tries = 0l;
      this->remaining_m = 0.0;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _mission_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _mission_type mission;
  using _mode_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _mode_type mode;
  using _waypoint_index_type =
    int32_t;
  _waypoint_index_type waypoint_index;
  using _waypoint_count_type =
    int32_t;
  _waypoint_count_type waypoint_count;
  using _waypoint_state_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _waypoint_state_type waypoint_state;
  using _budget_used_s_type =
    double;
  _budget_used_s_type budget_used_s;
  using _tries_type =
    int32_t;
  _tries_type tries;
  using _remaining_m_type =
    double;
  _remaining_m_type remaining_m;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__mission(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->mission = _arg;
    return *this;
  }
  Type & set__mode(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->mode = _arg;
    return *this;
  }
  Type & set__waypoint_index(
    const int32_t & _arg)
  {
    this->waypoint_index = _arg;
    return *this;
  }
  Type & set__waypoint_count(
    const int32_t & _arg)
  {
    this->waypoint_count = _arg;
    return *this;
  }
  Type & set__waypoint_state(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->waypoint_state = _arg;
    return *this;
  }
  Type & set__budget_used_s(
    const double & _arg)
  {
    this->budget_used_s = _arg;
    return *this;
  }
  Type & set__tries(
    const int32_t & _arg)
  {
    this->tries = _arg;
    return *this;
  }
  Type & set__remaining_m(
    const double & _arg)
  {
    this->remaining_m = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    go2_msgs::msg::TaskStatus_<ContainerAllocator> *;
  using ConstRawPtr =
    const go2_msgs::msg::TaskStatus_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<go2_msgs::msg::TaskStatus_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<go2_msgs::msg::TaskStatus_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::TaskStatus_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::TaskStatus_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::TaskStatus_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::TaskStatus_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<go2_msgs::msg::TaskStatus_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<go2_msgs::msg::TaskStatus_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__go2_msgs__msg__TaskStatus
    std::shared_ptr<go2_msgs::msg::TaskStatus_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__go2_msgs__msg__TaskStatus
    std::shared_ptr<go2_msgs::msg::TaskStatus_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const TaskStatus_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->mission != other.mission) {
      return false;
    }
    if (this->mode != other.mode) {
      return false;
    }
    if (this->waypoint_index != other.waypoint_index) {
      return false;
    }
    if (this->waypoint_count != other.waypoint_count) {
      return false;
    }
    if (this->waypoint_state != other.waypoint_state) {
      return false;
    }
    if (this->budget_used_s != other.budget_used_s) {
      return false;
    }
    if (this->tries != other.tries) {
      return false;
    }
    if (this->remaining_m != other.remaining_m) {
      return false;
    }
    return true;
  }
  bool operator!=(const TaskStatus_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct TaskStatus_

// alias to use template instance with default allocator
using TaskStatus =
  go2_msgs::msg::TaskStatus_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__TASK_STATUS__STRUCT_HPP_
