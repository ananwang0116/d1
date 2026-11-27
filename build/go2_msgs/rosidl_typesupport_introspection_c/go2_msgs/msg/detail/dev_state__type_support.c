// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from go2_msgs:msg/DevState.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "go2_msgs/msg/detail/dev_state__rosidl_typesupport_introspection_c.h"
#include "go2_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "go2_msgs/msg/detail/dev_state__functions.h"
#include "go2_msgs/msg/detail/dev_state__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `fault_reason`
#include "rosidl_runtime_c/string_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  go2_msgs__msg__DevState__init(message_memory);
}

void go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_fini_function(void * message_memory)
{
  go2_msgs__msg__DevState__fini(message_memory);
}

size_t go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__size_function__DevState__position_m(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_const_function__DevState__position_m(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_function__DevState__position_m(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__fetch_function__DevState__position_m(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_const_function__DevState__position_m(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__assign_function__DevState__position_m(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_function__DevState__position_m(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__size_function__DevState__velocity_mps(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_const_function__DevState__velocity_mps(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_function__DevState__velocity_mps(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__fetch_function__DevState__velocity_mps(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_const_function__DevState__velocity_mps(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__assign_function__DevState__velocity_mps(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_function__DevState__velocity_mps(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__size_function__DevState__foot_force(
  const void * untyped_member)
{
  (void)untyped_member;
  return 4;
}

const void * go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_const_function__DevState__foot_force(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_function__DevState__foot_force(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__fetch_function__DevState__foot_force(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_const_function__DevState__foot_force(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__assign_function__DevState__foot_force(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_function__DevState__foot_force(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_message_member_array[17] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "error_code",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_INT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, error_code),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "state_age_s",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, state_age_s),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "fault",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, fault),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "fault_reason",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, fault_reason),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "battery_v",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, battery_v),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "max_motor_temp_c",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, max_motor_temp_c),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "gait_type",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, gait_type),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "mode",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, mode),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "body_height_m",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, body_height_m),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "position_m",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, position_m),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__size_function__DevState__position_m,  // size() function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_const_function__DevState__position_m,  // get_const(index) function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_function__DevState__position_m,  // get(index) function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__fetch_function__DevState__position_m,  // fetch(index, &value) function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__assign_function__DevState__position_m,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "velocity_mps",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, velocity_mps),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__size_function__DevState__velocity_mps,  // size() function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_const_function__DevState__velocity_mps,  // get_const(index) function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_function__DevState__velocity_mps,  // get(index) function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__fetch_function__DevState__velocity_mps,  // fetch(index, &value) function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__assign_function__DevState__velocity_mps,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "yaw_speed_radps",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, yaw_speed_radps),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "roll_rad",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, roll_rad),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "pitch_rad",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, pitch_rad),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "yaw_rad",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, yaw_rad),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "foot_force",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    4,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__DevState, foot_force),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__size_function__DevState__foot_force,  // size() function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_const_function__DevState__foot_force,  // get_const(index) function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__get_function__DevState__foot_force,  // get(index) function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__fetch_function__DevState__foot_force,  // fetch(index, &value) function pointer
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__assign_function__DevState__foot_force,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_message_members = {
  "go2_msgs__msg",  // message namespace
  "DevState",  // message name
  17,  // number of fields
  sizeof(go2_msgs__msg__DevState),
  go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_message_member_array,  // message members
  go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_init_function,  // function to initialize message memory (memory has to be allocated)
  go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_message_type_support_handle = {
  0,
  &go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_go2_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, msg, DevState)() {
  go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  if (!go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_message_type_support_handle.typesupport_identifier) {
    go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &go2_msgs__msg__DevState__rosidl_typesupport_introspection_c__DevState_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
