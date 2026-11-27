// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from go2_msgs:msg/TaskCmd.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__TASK_CMD__STRUCT_HPP_
#define GO2_MSGS__MSG__DETAIL__TASK_CMD__STRUCT_HPP_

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
# define DEPRECATED__go2_msgs__msg__TaskCmd __attribute__((deprecated))
#else
# define DEPRECATED__go2_msgs__msg__TaskCmd __declspec(deprecated)
#endif

namespace go2_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct TaskCmd_
{
  using Type = TaskCmd_<ContainerAllocator>;

  explicit TaskCmd_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->command = "";
      this->arg = "";
    }
  }

  explicit TaskCmd_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    command(_alloc),
    arg(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->command = "";
      this->arg = "";
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _command_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _command_type command;
  using _arg_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _arg_type arg;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__command(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->command = _arg;
    return *this;
  }
  Type & set__arg(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->arg = _arg;
    return *this;
  }

  // constant declarations
  static const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> COLLECT;
  static const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> RUN_ONCE;
  static const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> RUN_LOOP;
  static const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> UNDO;
  static const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> CLEAR;
  static const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> CANCEL;
  static const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> SAVE;
  static const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> LOAD;

  // pointer types
  using RawPtr =
    go2_msgs::msg::TaskCmd_<ContainerAllocator> *;
  using ConstRawPtr =
    const go2_msgs::msg::TaskCmd_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<go2_msgs::msg::TaskCmd_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<go2_msgs::msg::TaskCmd_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::TaskCmd_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::TaskCmd_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::TaskCmd_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::TaskCmd_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<go2_msgs::msg::TaskCmd_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<go2_msgs::msg::TaskCmd_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__go2_msgs__msg__TaskCmd
    std::shared_ptr<go2_msgs::msg::TaskCmd_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__go2_msgs__msg__TaskCmd
    std::shared_ptr<go2_msgs::msg::TaskCmd_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const TaskCmd_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->command != other.command) {
      return false;
    }
    if (this->arg != other.arg) {
      return false;
    }
    return true;
  }
  bool operator!=(const TaskCmd_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct TaskCmd_

// alias to use template instance with default allocator
using TaskCmd =
  go2_msgs::msg::TaskCmd_<std::allocator<void>>;

// constant definitions
template<typename ContainerAllocator>
const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>
TaskCmd_<ContainerAllocator>::COLLECT = "collect";
template<typename ContainerAllocator>
const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>
TaskCmd_<ContainerAllocator>::RUN_ONCE = "run_once";
template<typename ContainerAllocator>
const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>
TaskCmd_<ContainerAllocator>::RUN_LOOP = "run_loop";
template<typename ContainerAllocator>
const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>
TaskCmd_<ContainerAllocator>::UNDO = "undo";
template<typename ContainerAllocator>
const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>
TaskCmd_<ContainerAllocator>::CLEAR = "clear";
template<typename ContainerAllocator>
const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>
TaskCmd_<ContainerAllocator>::CANCEL = "cancel";
template<typename ContainerAllocator>
const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>
TaskCmd_<ContainerAllocator>::SAVE = "save";
template<typename ContainerAllocator>
const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>
TaskCmd_<ContainerAllocator>::LOAD = "load";

}  // namespace msg

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__TASK_CMD__STRUCT_HPP_
