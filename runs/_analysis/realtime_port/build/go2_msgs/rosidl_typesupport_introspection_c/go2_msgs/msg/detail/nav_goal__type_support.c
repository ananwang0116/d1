// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from go2_msgs:msg/NavGoal.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "go2_msgs/msg/detail/nav_goal__rosidl_typesupport_introspection_c.h"
#include "go2_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "go2_msgs/msg/detail/nav_goal__functions.h"
#include "go2_msgs/msg/detail/nav_goal__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `id`
#include "rosidl_runtime_c/string_functions.h"
// Member `path_x`
// Member `path_y`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  go2_msgs__msg__NavGoal__init(message_memory);
}

void go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_fini_function(void * message_memory)
{
  go2_msgs__msg__NavGoal__fini(message_memory);
}

size_t go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__size_function__NavGoal__path_x(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_const_function__NavGoal__path_x(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_function__NavGoal__path_x(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__fetch_function__NavGoal__path_x(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_const_function__NavGoal__path_x(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__assign_function__NavGoal__path_x(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_function__NavGoal__path_x(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__resize_function__NavGoal__path_x(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__size_function__NavGoal__path_y(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_const_function__NavGoal__path_y(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_function__NavGoal__path_y(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__fetch_function__NavGoal__path_y(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_const_function__NavGoal__path_y(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__assign_function__NavGoal__path_y(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_function__NavGoal__path_y(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__resize_function__NavGoal__path_y(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_message_member_array[12] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "id",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, id),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "active",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, active),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "x",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, x),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "y",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, y),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "radius_m",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, radius_m),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "speed_pct",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, speed_pct),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "use_yaw",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, use_yaw),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "yaw",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, yaw),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "follow_path",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, follow_path),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "path_x",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, path_x),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__size_function__NavGoal__path_x,  // size() function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_const_function__NavGoal__path_x,  // get_const(index) function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_function__NavGoal__path_x,  // get(index) function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__fetch_function__NavGoal__path_x,  // fetch(index, &value) function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__assign_function__NavGoal__path_x,  // assign(index, value) function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__resize_function__NavGoal__path_x  // resize(index) function pointer
  },
  {
    "path_y",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__NavGoal, path_y),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__size_function__NavGoal__path_y,  // size() function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_const_function__NavGoal__path_y,  // get_const(index) function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__get_function__NavGoal__path_y,  // get(index) function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__fetch_function__NavGoal__path_y,  // fetch(index, &value) function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__assign_function__NavGoal__path_y,  // assign(index, value) function pointer
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__resize_function__NavGoal__path_y  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_message_members = {
  "go2_msgs__msg",  // message namespace
  "NavGoal",  // message name
  12,  // number of fields
  sizeof(go2_msgs__msg__NavGoal),
  go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_message_member_array,  // message members
  go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_init_function,  // function to initialize message memory (memory has to be allocated)
  go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_message_type_support_handle = {
  0,
  &go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_go2_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, msg, NavGoal)() {
  go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  if (!go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_message_type_support_handle.typesupport_identifier) {
    go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &go2_msgs__msg__NavGoal__rosidl_typesupport_introspection_c__NavGoal_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
