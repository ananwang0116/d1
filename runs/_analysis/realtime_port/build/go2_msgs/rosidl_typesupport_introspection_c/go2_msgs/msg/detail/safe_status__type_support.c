// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from go2_msgs:msg/SafeStatus.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "go2_msgs/msg/detail/safe_status__rosidl_typesupport_introspection_c.h"
#include "go2_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "go2_msgs/msg/detail/safe_status__functions.h"
#include "go2_msgs/msg/detail/safe_status__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `direction`
// Member `reason`
#include "rosidl_runtime_c/string_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  go2_msgs__msg__SafeStatus__init(message_memory);
}

void go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_fini_function(void * message_memory)
{
  go2_msgs__msg__SafeStatus__fini(message_memory);
}

size_t go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__size_function__SafeStatus__cmd_in(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_const_function__SafeStatus__cmd_in(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_function__SafeStatus__cmd_in(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__fetch_function__SafeStatus__cmd_in(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_const_function__SafeStatus__cmd_in(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__assign_function__SafeStatus__cmd_in(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_function__SafeStatus__cmd_in(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__size_function__SafeStatus__cmd_out(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_const_function__SafeStatus__cmd_out(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_function__SafeStatus__cmd_out(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__fetch_function__SafeStatus__cmd_out(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_const_function__SafeStatus__cmd_out(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__assign_function__SafeStatus__cmd_out(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_function__SafeStatus__cmd_out(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_message_member_array[8] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__SafeStatus, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "limiting",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__SafeStatus, limiting),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "direction",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__SafeStatus, direction),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "reason",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__SafeStatus, reason),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "gap_m",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__SafeStatus, gap_m),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "brake_distance_m",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__SafeStatus, brake_distance_m),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "cmd_in",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__SafeStatus, cmd_in),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__size_function__SafeStatus__cmd_in,  // size() function pointer
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_const_function__SafeStatus__cmd_in,  // get_const(index) function pointer
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_function__SafeStatus__cmd_in,  // get(index) function pointer
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__fetch_function__SafeStatus__cmd_in,  // fetch(index, &value) function pointer
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__assign_function__SafeStatus__cmd_in,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "cmd_out",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__SafeStatus, cmd_out),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__size_function__SafeStatus__cmd_out,  // size() function pointer
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_const_function__SafeStatus__cmd_out,  // get_const(index) function pointer
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__get_function__SafeStatus__cmd_out,  // get(index) function pointer
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__fetch_function__SafeStatus__cmd_out,  // fetch(index, &value) function pointer
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__assign_function__SafeStatus__cmd_out,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_message_members = {
  "go2_msgs__msg",  // message namespace
  "SafeStatus",  // message name
  8,  // number of fields
  sizeof(go2_msgs__msg__SafeStatus),
  go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_message_member_array,  // message members
  go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_init_function,  // function to initialize message memory (memory has to be allocated)
  go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_message_type_support_handle = {
  0,
  &go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_go2_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, msg, SafeStatus)() {
  go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  if (!go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_message_type_support_handle.typesupport_identifier) {
    go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &go2_msgs__msg__SafeStatus__rosidl_typesupport_introspection_c__SafeStatus_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
