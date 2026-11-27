// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from go2_msgs:msg/NavGoal.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__NAV_GOAL__STRUCT_HPP_
#define GO2_MSGS__MSG__DETAIL__NAV_GOAL__STRUCT_HPP_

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
# define DEPRECATED__go2_msgs__msg__NavGoal __attribute__((deprecated))
#else
# define DEPRECATED__go2_msgs__msg__NavGoal __declspec(deprecated)
#endif

namespace go2_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct NavGoal_
{
  using Type = NavGoal_<ContainerAllocator>;

  explicit NavGoal_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = "";
      this->active = false;
      this->x = 0.0;
      this->y = 0.0;
      this->radius_m = 0.0;
      this->speed_pct = 0.0;
      this->use_yaw = false;
      this->yaw = 0.0;
      this->follow_path = false;
    }
  }

  explicit NavGoal_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    id(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->id = "";
      this->active = false;
      this->x = 0.0;
      this->y = 0.0;
      this->radius_m = 0.0;
      this->speed_pct = 0.0;
      this->use_yaw = false;
      this->yaw = 0.0;
      this->follow_path = false;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _id_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _id_type id;
  using _active_type =
    bool;
  _active_type active;
  using _x_type =
    double;
  _x_type x;
  using _y_type =
    double;
  _y_type y;
  using _radius_m_type =
    double;
  _radius_m_type radius_m;
  using _speed_pct_type =
    double;
  _speed_pct_type speed_pct;
  using _use_yaw_type =
    bool;
  _use_yaw_type use_yaw;
  using _yaw_type =
    double;
  _yaw_type yaw;
  using _follow_path_type =
    bool;
  _follow_path_type follow_path;
  using _path_x_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _path_x_type path_x;
  using _path_y_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _path_y_type path_y;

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
  Type & set__active(
    const bool & _arg)
  {
    this->active = _arg;
    return *this;
  }
  Type & set__x(
    const double & _arg)
  {
    this->x = _arg;
    return *this;
  }
  Type & set__y(
    const double & _arg)
  {
    this->y = _arg;
    return *this;
  }
  Type & set__radius_m(
    const double & _arg)
  {
    this->radius_m = _arg;
    return *this;
  }
  Type & set__speed_pct(
    const double & _arg)
  {
    this->speed_pct = _arg;
    return *this;
  }
  Type & set__use_yaw(
    const bool & _arg)
  {
    this->use_yaw = _arg;
    return *this;
  }
  Type & set__yaw(
    const double & _arg)
  {
    this->yaw = _arg;
    return *this;
  }
  Type & set__follow_path(
    const bool & _arg)
  {
    this->follow_path = _arg;
    return *this;
  }
  Type & set__path_x(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->path_x = _arg;
    return *this;
  }
  Type & set__path_y(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->path_y = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    go2_msgs::msg::NavGoal_<ContainerAllocator> *;
  using ConstRawPtr =
    const go2_msgs::msg::NavGoal_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<go2_msgs::msg::NavGoal_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<go2_msgs::msg::NavGoal_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::NavGoal_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::NavGoal_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      go2_msgs::msg::NavGoal_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::msg::NavGoal_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<go2_msgs::msg::NavGoal_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<go2_msgs::msg::NavGoal_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__go2_msgs__msg__NavGoal
    std::shared_ptr<go2_msgs::msg::NavGoal_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__go2_msgs__msg__NavGoal
    std::shared_ptr<go2_msgs::msg::NavGoal_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const NavGoal_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->id != other.id) {
      return false;
    }
    if (this->active != other.active) {
      return false;
    }
    if (this->x != other.x) {
      return false;
    }
    if (this->y != other.y) {
      return false;
    }
    if (this->radius_m != other.radius_m) {
      return false;
    }
    if (this->speed_pct != other.speed_pct) {
      return false;
    }
    if (this->use_yaw != other.use_yaw) {
      return false;
    }
    if (this->yaw != other.yaw) {
      return false;
    }
    if (this->follow_path != other.follow_path) {
      return false;
    }
    if (this->path_x != other.path_x) {
      return false;
    }
    if (this->path_y != other.path_y) {
      return false;
    }
    return true;
  }
  bool operator!=(const NavGoal_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct NavGoal_

// alias to use template instance with default allocator
using NavGoal =
  go2_msgs::msg::NavGoal_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace go2_msgs

#endif  // GO2_MSGS__MSG__DETAIL__NAV_GOAL__STRUCT_HPP_
