// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from go2_msgs:srv/NavCheck.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "go2_msgs/srv/detail/nav_check__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace go2_msgs
{

namespace srv
{

namespace rosidl_typesupport_introspection_cpp
{

void NavCheck_Request_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) go2_msgs::srv::NavCheck_Request(_init);
}

void NavCheck_Request_fini_function(void * message_memory)
{
  auto typed_message = static_cast<go2_msgs::srv::NavCheck_Request *>(message_memory);
  typed_message->~NavCheck_Request();
}

size_t size_function__NavCheck_Request__x(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Request__x(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Request__x(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Request__x(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__NavCheck_Request__x(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Request__x(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__NavCheck_Request__x(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Request__x(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Request__y(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Request__y(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Request__y(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Request__y(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__NavCheck_Request__y(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Request__y(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__NavCheck_Request__y(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Request__y(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Request__radius_m(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Request__radius_m(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Request__radius_m(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Request__radius_m(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__NavCheck_Request__radius_m(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Request__radius_m(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__NavCheck_Request__radius_m(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Request__radius_m(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Request__path_off(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<uint32_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Request__path_off(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<uint32_t> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Request__path_off(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<uint32_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Request__path_off(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const uint32_t *>(
    get_const_function__NavCheck_Request__path_off(untyped_member, index));
  auto & value = *reinterpret_cast<uint32_t *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Request__path_off(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<uint32_t *>(
    get_function__NavCheck_Request__path_off(untyped_member, index));
  const auto & value = *reinterpret_cast<const uint32_t *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Request__path_off(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<uint32_t> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Request__path_x(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Request__path_x(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Request__path_x(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Request__path_x(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__NavCheck_Request__path_x(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Request__path_x(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__NavCheck_Request__path_x(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Request__path_x(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Request__path_y(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Request__path_y(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Request__path_y(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Request__path_y(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__NavCheck_Request__path_y(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Request__path_y(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__NavCheck_Request__path_y(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Request__path_y(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember NavCheck_Request_message_member_array[9] = {
  {
    "x",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Request, x),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Request__x,  // size() function pointer
    get_const_function__NavCheck_Request__x,  // get_const(index) function pointer
    get_function__NavCheck_Request__x,  // get(index) function pointer
    fetch_function__NavCheck_Request__x,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Request__x,  // assign(index, value) function pointer
    resize_function__NavCheck_Request__x  // resize(index) function pointer
  },
  {
    "y",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Request, y),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Request__y,  // size() function pointer
    get_const_function__NavCheck_Request__y,  // get_const(index) function pointer
    get_function__NavCheck_Request__y,  // get(index) function pointer
    fetch_function__NavCheck_Request__y,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Request__y,  // assign(index, value) function pointer
    resize_function__NavCheck_Request__y  // resize(index) function pointer
  },
  {
    "radius_m",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Request, radius_m),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Request__radius_m,  // size() function pointer
    get_const_function__NavCheck_Request__radius_m,  // get_const(index) function pointer
    get_function__NavCheck_Request__radius_m,  // get(index) function pointer
    fetch_function__NavCheck_Request__radius_m,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Request__radius_m,  // assign(index, value) function pointer
    resize_function__NavCheck_Request__radius_m  // resize(index) function pointer
  },
  {
    "path_off",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Request, path_off),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Request__path_off,  // size() function pointer
    get_const_function__NavCheck_Request__path_off,  // get_const(index) function pointer
    get_function__NavCheck_Request__path_off,  // get(index) function pointer
    fetch_function__NavCheck_Request__path_off,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Request__path_off,  // assign(index, value) function pointer
    resize_function__NavCheck_Request__path_off  // resize(index) function pointer
  },
  {
    "path_x",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Request, path_x),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Request__path_x,  // size() function pointer
    get_const_function__NavCheck_Request__path_x,  // get_const(index) function pointer
    get_function__NavCheck_Request__path_x,  // get(index) function pointer
    fetch_function__NavCheck_Request__path_x,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Request__path_x,  // assign(index, value) function pointer
    resize_function__NavCheck_Request__path_x  // resize(index) function pointer
  },
  {
    "path_y",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Request, path_y),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Request__path_y,  // size() function pointer
    get_const_function__NavCheck_Request__path_y,  // get_const(index) function pointer
    get_function__NavCheck_Request__path_y,  // get(index) function pointer
    fetch_function__NavCheck_Request__path_y,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Request__path_y,  // assign(index, value) function pointer
    resize_function__NavCheck_Request__path_y  // resize(index) function pointer
  },
  {
    "use_start",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Request, use_start),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "start_x",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Request, start_x),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "start_y",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Request, start_y),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers NavCheck_Request_message_members = {
  "go2_msgs::srv",  // message namespace
  "NavCheck_Request",  // message name
  9,  // number of fields
  sizeof(go2_msgs::srv::NavCheck_Request),
  NavCheck_Request_message_member_array,  // message members
  NavCheck_Request_init_function,  // function to initialize message memory (memory has to be allocated)
  NavCheck_Request_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t NavCheck_Request_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &NavCheck_Request_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace srv

}  // namespace go2_msgs


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<go2_msgs::srv::NavCheck_Request>()
{
  return &::go2_msgs::srv::rosidl_typesupport_introspection_cpp::NavCheck_Request_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, go2_msgs, srv, NavCheck_Request)() {
  return &::go2_msgs::srv::rosidl_typesupport_introspection_cpp::NavCheck_Request_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "array"
// already included above
// #include "cstddef"
// already included above
// #include "string"
// already included above
// #include "vector"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_interface/macros.h"
// already included above
// #include "go2_msgs/srv/detail/nav_check__struct.hpp"
// already included above
// #include "rosidl_typesupport_introspection_cpp/field_types.hpp"
// already included above
// #include "rosidl_typesupport_introspection_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
// already included above
// #include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
// already included above
// #include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace go2_msgs
{

namespace srv
{

namespace rosidl_typesupport_introspection_cpp
{

void NavCheck_Response_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) go2_msgs::srv::NavCheck_Response(_init);
}

void NavCheck_Response_fini_function(void * message_memory)
{
  auto typed_message = static_cast<go2_msgs::srv::NavCheck_Response *>(message_memory);
  typed_message->~NavCheck_Response();
}

size_t size_function__NavCheck_Response__ok(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<bool> *>(untyped_member);
  return member->size();
}

void fetch_function__NavCheck_Response__ok(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & member = *reinterpret_cast<const std::vector<bool> *>(untyped_member);
  auto & value = *reinterpret_cast<bool *>(untyped_value);
  value = member[index];
}

void assign_function__NavCheck_Response__ok(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & member = *reinterpret_cast<std::vector<bool> *>(untyped_member);
  const auto & value = *reinterpret_cast<const bool *>(untyped_value);
  member[index] = value;
}

void resize_function__NavCheck_Response__ok(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<bool> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Response__reason(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Response__reason(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Response__reason(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Response__reason(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const std::string *>(
    get_const_function__NavCheck_Response__reason(untyped_member, index));
  auto & value = *reinterpret_cast<std::string *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Response__reason(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<std::string *>(
    get_function__NavCheck_Response__reason(untyped_member, index));
  const auto & value = *reinterpret_cast<const std::string *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Response__reason(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<std::string> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Response__leg_m(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Response__leg_m(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Response__leg_m(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Response__leg_m(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__NavCheck_Response__leg_m(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Response__leg_m(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__NavCheck_Response__leg_m(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Response__leg_m(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Response__leg_path_off(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<uint32_t> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Response__leg_path_off(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<uint32_t> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Response__leg_path_off(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<uint32_t> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Response__leg_path_off(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const uint32_t *>(
    get_const_function__NavCheck_Response__leg_path_off(untyped_member, index));
  auto & value = *reinterpret_cast<uint32_t *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Response__leg_path_off(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<uint32_t *>(
    get_function__NavCheck_Response__leg_path_off(untyped_member, index));
  const auto & value = *reinterpret_cast<const uint32_t *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Response__leg_path_off(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<uint32_t> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Response__leg_path_x(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Response__leg_path_x(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Response__leg_path_x(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Response__leg_path_x(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__NavCheck_Response__leg_path_x(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Response__leg_path_x(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__NavCheck_Response__leg_path_x(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Response__leg_path_x(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

size_t size_function__NavCheck_Response__leg_path_y(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<double> *>(untyped_member);
  return member->size();
}

const void * get_const_function__NavCheck_Response__leg_path_y(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<double> *>(untyped_member);
  return &member[index];
}

void * get_function__NavCheck_Response__leg_path_y(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<double> *>(untyped_member);
  return &member[index];
}

void fetch_function__NavCheck_Response__leg_path_y(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__NavCheck_Response__leg_path_y(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__NavCheck_Response__leg_path_y(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__NavCheck_Response__leg_path_y(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

void resize_function__NavCheck_Response__leg_path_y(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<double> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember NavCheck_Response_message_member_array[7] = {
  {
    "available",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Response, available),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "ok",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Response, ok),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Response__ok,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    fetch_function__NavCheck_Response__ok,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Response__ok,  // assign(index, value) function pointer
    resize_function__NavCheck_Response__ok  // resize(index) function pointer
  },
  {
    "reason",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Response, reason),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Response__reason,  // size() function pointer
    get_const_function__NavCheck_Response__reason,  // get_const(index) function pointer
    get_function__NavCheck_Response__reason,  // get(index) function pointer
    fetch_function__NavCheck_Response__reason,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Response__reason,  // assign(index, value) function pointer
    resize_function__NavCheck_Response__reason  // resize(index) function pointer
  },
  {
    "leg_m",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Response, leg_m),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Response__leg_m,  // size() function pointer
    get_const_function__NavCheck_Response__leg_m,  // get_const(index) function pointer
    get_function__NavCheck_Response__leg_m,  // get(index) function pointer
    fetch_function__NavCheck_Response__leg_m,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Response__leg_m,  // assign(index, value) function pointer
    resize_function__NavCheck_Response__leg_m  // resize(index) function pointer
  },
  {
    "leg_path_off",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Response, leg_path_off),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Response__leg_path_off,  // size() function pointer
    get_const_function__NavCheck_Response__leg_path_off,  // get_const(index) function pointer
    get_function__NavCheck_Response__leg_path_off,  // get(index) function pointer
    fetch_function__NavCheck_Response__leg_path_off,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Response__leg_path_off,  // assign(index, value) function pointer
    resize_function__NavCheck_Response__leg_path_off  // resize(index) function pointer
  },
  {
    "leg_path_x",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Response, leg_path_x),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Response__leg_path_x,  // size() function pointer
    get_const_function__NavCheck_Response__leg_path_x,  // get_const(index) function pointer
    get_function__NavCheck_Response__leg_path_x,  // get(index) function pointer
    fetch_function__NavCheck_Response__leg_path_x,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Response__leg_path_x,  // assign(index, value) function pointer
    resize_function__NavCheck_Response__leg_path_x  // resize(index) function pointer
  },
  {
    "leg_path_y",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs::srv::NavCheck_Response, leg_path_y),  // bytes offset in struct
    nullptr,  // default value
    size_function__NavCheck_Response__leg_path_y,  // size() function pointer
    get_const_function__NavCheck_Response__leg_path_y,  // get_const(index) function pointer
    get_function__NavCheck_Response__leg_path_y,  // get(index) function pointer
    fetch_function__NavCheck_Response__leg_path_y,  // fetch(index, &value) function pointer
    assign_function__NavCheck_Response__leg_path_y,  // assign(index, value) function pointer
    resize_function__NavCheck_Response__leg_path_y  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers NavCheck_Response_message_members = {
  "go2_msgs::srv",  // message namespace
  "NavCheck_Response",  // message name
  7,  // number of fields
  sizeof(go2_msgs::srv::NavCheck_Response),
  NavCheck_Response_message_member_array,  // message members
  NavCheck_Response_init_function,  // function to initialize message memory (memory has to be allocated)
  NavCheck_Response_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t NavCheck_Response_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &NavCheck_Response_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace srv

}  // namespace go2_msgs


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<go2_msgs::srv::NavCheck_Response>()
{
  return &::go2_msgs::srv::rosidl_typesupport_introspection_cpp::NavCheck_Response_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, go2_msgs, srv, NavCheck_Response)() {
  return &::go2_msgs::srv::rosidl_typesupport_introspection_cpp::NavCheck_Response_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_cpp/service_type_support.hpp"
// already included above
// #include "rosidl_typesupport_interface/macros.h"
// already included above
// #include "rosidl_typesupport_introspection_cpp/visibility_control.h"
// already included above
// #include "go2_msgs/srv/detail/nav_check__struct.hpp"
// already included above
// #include "rosidl_typesupport_introspection_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/service_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/service_type_support_decl.hpp"

namespace go2_msgs
{

namespace srv
{

namespace rosidl_typesupport_introspection_cpp
{

// this is intentionally not const to allow initialization later to prevent an initialization race
static ::rosidl_typesupport_introspection_cpp::ServiceMembers NavCheck_service_members = {
  "go2_msgs::srv",  // service namespace
  "NavCheck",  // service name
  // these two fields are initialized below on the first access
  // see get_service_type_support_handle<go2_msgs::srv::NavCheck>()
  nullptr,  // request message
  nullptr  // response message
};

static const rosidl_service_type_support_t NavCheck_service_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &NavCheck_service_members,
  get_service_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace srv

}  // namespace go2_msgs


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_service_type_support_t *
get_service_type_support_handle<go2_msgs::srv::NavCheck>()
{
  // get a handle to the value to be returned
  auto service_type_support =
    &::go2_msgs::srv::rosidl_typesupport_introspection_cpp::NavCheck_service_type_support_handle;
  // get a non-const and properly typed version of the data void *
  auto service_members = const_cast<::rosidl_typesupport_introspection_cpp::ServiceMembers *>(
    static_cast<const ::rosidl_typesupport_introspection_cpp::ServiceMembers *>(
      service_type_support->data));
  // make sure that both the request_members_ and the response_members_ are initialized
  // if they are not, initialize them
  if (
    service_members->request_members_ == nullptr ||
    service_members->response_members_ == nullptr)
  {
    // initialize the request_members_ with the static function from the external library
    service_members->request_members_ = static_cast<
      const ::rosidl_typesupport_introspection_cpp::MessageMembers *
      >(
      ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<
        ::go2_msgs::srv::NavCheck_Request
      >()->data
      );
    // initialize the response_members_ with the static function from the external library
    service_members->response_members_ = static_cast<
      const ::rosidl_typesupport_introspection_cpp::MessageMembers *
      >(
      ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<
        ::go2_msgs::srv::NavCheck_Response
      >()->data
      );
  }
  // finally return the properly initialized service_type_support handle
  return service_type_support;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, go2_msgs, srv, NavCheck)() {
  return ::rosidl_typesupport_introspection_cpp::get_service_type_support_handle<go2_msgs::srv::NavCheck>();
}

#ifdef __cplusplus
}
#endif
