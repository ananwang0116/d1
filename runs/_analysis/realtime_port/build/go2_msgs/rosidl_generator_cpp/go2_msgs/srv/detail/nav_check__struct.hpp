// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from go2_msgs:srv/NavCheck.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__SRV__DETAIL__NAV_CHECK__STRUCT_HPP_
#define GO2_MSGS__SRV__DETAIL__NAV_CHECK__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__go2_msgs__srv__NavCheck_Request __attribute__((deprecated))
#else
# define DEPRECATED__go2_msgs__srv__NavCheck_Request __declspec(deprecated)
#endif

namespace go2_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct NavCheck_Request_
{
  using Type = NavCheck_Request_<ContainerAllocator>;

  explicit NavCheck_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->use_start = false;
      this->start_x = 0.0;
      this->start_y = 0.0;
    }
  }

  explicit NavCheck_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->use_start = false;
      this->start_x = 0.0;
      this->start_y = 0.0;
    }
  }

  // field types and members
  using _x_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _x_type x;
  using _y_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _y_type y;
  using _radius_m_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _radius_m_type radius_m;
  using _path_off_type =
    std::vector<uint32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint32_t>>;
  _path_off_type path_off;
  using _path_x_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _path_x_type path_x;
  using _path_y_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _path_y_type path_y;
  using _use_start_type =
    bool;
  _use_start_type use_start;
  using _start_x_type =
    double;
  _start_x_type start_x;
  using _start_y_type =
    double;
  _start_y_type start_y;

  // setters for named parameter idiom
  Type & set__x(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->x = _arg;
    return *this;
  }
  Type & set__y(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->y = _arg;
    return *this;
  }
  Type & set__radius_m(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->radius_m = _arg;
    return *this;
  }
  Type & set__path_off(
    const std::vector<uint32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint32_t>> & _arg)
  {
    this->path_off = _arg;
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
  Type & set__use_start(
    const bool & _arg)
  {
    this->use_start = _arg;
    return *this;
  }
  Type & set__start_x(
    const double & _arg)
  {
    this->start_x = _arg;
    return *this;
  }
  Type & set__start_y(
    const double & _arg)
  {
    this->start_y = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    go2_msgs::srv::NavCheck_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const go2_msgs::srv::NavCheck_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<go2_msgs::srv::NavCheck_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<go2_msgs::srv::NavCheck_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      go2_msgs::srv::NavCheck_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::srv::NavCheck_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      go2_msgs::srv::NavCheck_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::srv::NavCheck_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<go2_msgs::srv::NavCheck_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<go2_msgs::srv::NavCheck_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__go2_msgs__srv__NavCheck_Request
    std::shared_ptr<go2_msgs::srv::NavCheck_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__go2_msgs__srv__NavCheck_Request
    std::shared_ptr<go2_msgs::srv::NavCheck_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const NavCheck_Request_ & other) const
  {
    if (this->x != other.x) {
      return false;
    }
    if (this->y != other.y) {
      return false;
    }
    if (this->radius_m != other.radius_m) {
      return false;
    }
    if (this->path_off != other.path_off) {
      return false;
    }
    if (this->path_x != other.path_x) {
      return false;
    }
    if (this->path_y != other.path_y) {
      return false;
    }
    if (this->use_start != other.use_start) {
      return false;
    }
    if (this->start_x != other.start_x) {
      return false;
    }
    if (this->start_y != other.start_y) {
      return false;
    }
    return true;
  }
  bool operator!=(const NavCheck_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct NavCheck_Request_

// alias to use template instance with default allocator
using NavCheck_Request =
  go2_msgs::srv::NavCheck_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace go2_msgs


#ifndef _WIN32
# define DEPRECATED__go2_msgs__srv__NavCheck_Response __attribute__((deprecated))
#else
# define DEPRECATED__go2_msgs__srv__NavCheck_Response __declspec(deprecated)
#endif

namespace go2_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct NavCheck_Response_
{
  using Type = NavCheck_Response_<ContainerAllocator>;

  explicit NavCheck_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->available = false;
    }
  }

  explicit NavCheck_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->available = false;
    }
  }

  // field types and members
  using _available_type =
    bool;
  _available_type available;
  using _ok_type =
    std::vector<bool, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<bool>>;
  _ok_type ok;
  using _reason_type =
    std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>>;
  _reason_type reason;
  using _leg_m_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _leg_m_type leg_m;
  using _leg_path_off_type =
    std::vector<uint32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint32_t>>;
  _leg_path_off_type leg_path_off;
  using _leg_path_x_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _leg_path_x_type leg_path_x;
  using _leg_path_y_type =
    std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>>;
  _leg_path_y_type leg_path_y;

  // setters for named parameter idiom
  Type & set__available(
    const bool & _arg)
  {
    this->available = _arg;
    return *this;
  }
  Type & set__ok(
    const std::vector<bool, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<bool>> & _arg)
  {
    this->ok = _arg;
    return *this;
  }
  Type & set__reason(
    const std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>> & _arg)
  {
    this->reason = _arg;
    return *this;
  }
  Type & set__leg_m(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->leg_m = _arg;
    return *this;
  }
  Type & set__leg_path_off(
    const std::vector<uint32_t, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<uint32_t>> & _arg)
  {
    this->leg_path_off = _arg;
    return *this;
  }
  Type & set__leg_path_x(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->leg_path_x = _arg;
    return *this;
  }
  Type & set__leg_path_y(
    const std::vector<double, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<double>> & _arg)
  {
    this->leg_path_y = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    go2_msgs::srv::NavCheck_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const go2_msgs::srv::NavCheck_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<go2_msgs::srv::NavCheck_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<go2_msgs::srv::NavCheck_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      go2_msgs::srv::NavCheck_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::srv::NavCheck_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      go2_msgs::srv::NavCheck_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<go2_msgs::srv::NavCheck_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<go2_msgs::srv::NavCheck_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<go2_msgs::srv::NavCheck_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__go2_msgs__srv__NavCheck_Response
    std::shared_ptr<go2_msgs::srv::NavCheck_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__go2_msgs__srv__NavCheck_Response
    std::shared_ptr<go2_msgs::srv::NavCheck_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const NavCheck_Response_ & other) const
  {
    if (this->available != other.available) {
      return false;
    }
    if (this->ok != other.ok) {
      return false;
    }
    if (this->reason != other.reason) {
      return false;
    }
    if (this->leg_m != other.leg_m) {
      return false;
    }
    if (this->leg_path_off != other.leg_path_off) {
      return false;
    }
    if (this->leg_path_x != other.leg_path_x) {
      return false;
    }
    if (this->leg_path_y != other.leg_path_y) {
      return false;
    }
    return true;
  }
  bool operator!=(const NavCheck_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct NavCheck_Response_

// alias to use template instance with default allocator
using NavCheck_Response =
  go2_msgs::srv::NavCheck_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace go2_msgs

namespace go2_msgs
{

namespace srv
{

struct NavCheck
{
  using Request = go2_msgs::srv::NavCheck_Request;
  using Response = go2_msgs::srv::NavCheck_Response;
};

}  // namespace srv

}  // namespace go2_msgs

#endif  // GO2_MSGS__SRV__DETAIL__NAV_CHECK__STRUCT_HPP_
