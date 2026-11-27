// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from go2_msgs:srv/NavCheck.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "go2_msgs/srv/detail/nav_check__rosidl_typesupport_introspection_c.h"
#include "go2_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "go2_msgs/srv/detail/nav_check__functions.h"
#include "go2_msgs/srv/detail/nav_check__struct.h"


// Include directives for member types
// Member `x`
// Member `y`
// Member `radius_m`
// Member `path_off`
// Member `path_x`
// Member `path_y`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  go2_msgs__srv__NavCheck_Request__init(message_memory);
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_fini_function(void * message_memory)
{
  go2_msgs__srv__NavCheck_Request__fini(message_memory);
}

size_t go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__x(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__x(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__x(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__x(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__x(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__x(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__x(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__x(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__y(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__y(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__y(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__y(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__y(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__y(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__y(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__y(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__radius_m(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__radius_m(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__radius_m(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__radius_m(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__radius_m(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__radius_m(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__radius_m(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__radius_m(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__path_off(
  const void * untyped_member)
{
  const rosidl_runtime_c__uint32__Sequence * member =
    (const rosidl_runtime_c__uint32__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__path_off(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__uint32__Sequence * member =
    (const rosidl_runtime_c__uint32__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__path_off(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__uint32__Sequence * member =
    (rosidl_runtime_c__uint32__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__path_off(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const uint32_t * item =
    ((const uint32_t *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__path_off(untyped_member, index));
  uint32_t * value =
    (uint32_t *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__path_off(
  void * untyped_member, size_t index, const void * untyped_value)
{
  uint32_t * item =
    ((uint32_t *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__path_off(untyped_member, index));
  const uint32_t * value =
    (const uint32_t *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__path_off(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__uint32__Sequence * member =
    (rosidl_runtime_c__uint32__Sequence *)(untyped_member);
  rosidl_runtime_c__uint32__Sequence__fini(member);
  return rosidl_runtime_c__uint32__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__path_x(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__path_x(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__path_x(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__path_x(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__path_x(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__path_x(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__path_x(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__path_x(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__path_y(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__path_y(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__path_y(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__path_y(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__path_y(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__path_y(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__path_y(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__path_y(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_message_member_array[9] = {
  {
    "x",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Request, x),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__x,  // size() function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__x,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__x,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__x,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__x,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__x  // resize(index) function pointer
  },
  {
    "y",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Request, y),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__y,  // size() function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__y,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__y,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__y,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__y,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__y  // resize(index) function pointer
  },
  {
    "radius_m",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Request, radius_m),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__radius_m,  // size() function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__radius_m,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__radius_m,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__radius_m,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__radius_m,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__radius_m  // resize(index) function pointer
  },
  {
    "path_off",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Request, path_off),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__path_off,  // size() function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__path_off,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__path_off,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__path_off,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__path_off,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__path_off  // resize(index) function pointer
  },
  {
    "path_x",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Request, path_x),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__path_x,  // size() function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__path_x,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__path_x,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__path_x,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__path_x,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__path_x  // resize(index) function pointer
  },
  {
    "path_y",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Request, path_y),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__size_function__NavCheck_Request__path_y,  // size() function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Request__path_y,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__get_function__NavCheck_Request__path_y,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Request__path_y,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__assign_function__NavCheck_Request__path_y,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__resize_function__NavCheck_Request__path_y  // resize(index) function pointer
  },
  {
    "use_start",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Request, use_start),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "start_x",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Request, start_x),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "start_y",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Request, start_y),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_message_members = {
  "go2_msgs__srv",  // message namespace
  "NavCheck_Request",  // message name
  9,  // number of fields
  sizeof(go2_msgs__srv__NavCheck_Request),
  go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_message_member_array,  // message members
  go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_init_function,  // function to initialize message memory (memory has to be allocated)
  go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_message_type_support_handle = {
  0,
  &go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_go2_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, srv, NavCheck_Request)() {
  if (!go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_message_type_support_handle.typesupport_identifier) {
    go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &go2_msgs__srv__NavCheck_Request__rosidl_typesupport_introspection_c__NavCheck_Request_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include <stddef.h>
// already included above
// #include "go2_msgs/srv/detail/nav_check__rosidl_typesupport_introspection_c.h"
// already included above
// #include "go2_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "go2_msgs/srv/detail/nav_check__functions.h"
// already included above
// #include "go2_msgs/srv/detail/nav_check__struct.h"


// Include directives for member types
// Member `ok`
// Member `leg_m`
// Member `leg_path_off`
// Member `leg_path_x`
// Member `leg_path_y`
// already included above
// #include "rosidl_runtime_c/primitives_sequence_functions.h"
// Member `reason`
#include "rosidl_runtime_c/string_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  go2_msgs__srv__NavCheck_Response__init(message_memory);
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_fini_function(void * message_memory)
{
  go2_msgs__srv__NavCheck_Response__fini(message_memory);
}

size_t go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__ok(
  const void * untyped_member)
{
  const rosidl_runtime_c__boolean__Sequence * member =
    (const rosidl_runtime_c__boolean__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__ok(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__boolean__Sequence * member =
    (const rosidl_runtime_c__boolean__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__ok(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__boolean__Sequence * member =
    (rosidl_runtime_c__boolean__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__ok(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const bool * item =
    ((const bool *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__ok(untyped_member, index));
  bool * value =
    (bool *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__ok(
  void * untyped_member, size_t index, const void * untyped_value)
{
  bool * item =
    ((bool *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__ok(untyped_member, index));
  const bool * value =
    (const bool *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__ok(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__boolean__Sequence * member =
    (rosidl_runtime_c__boolean__Sequence *)(untyped_member);
  rosidl_runtime_c__boolean__Sequence__fini(member);
  return rosidl_runtime_c__boolean__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__reason(
  const void * untyped_member)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__reason(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__reason(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__reason(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const rosidl_runtime_c__String * item =
    ((const rosidl_runtime_c__String *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__reason(untyped_member, index));
  rosidl_runtime_c__String * value =
    (rosidl_runtime_c__String *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__reason(
  void * untyped_member, size_t index, const void * untyped_value)
{
  rosidl_runtime_c__String * item =
    ((rosidl_runtime_c__String *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__reason(untyped_member, index));
  const rosidl_runtime_c__String * value =
    (const rosidl_runtime_c__String *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__reason(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  rosidl_runtime_c__String__Sequence__fini(member);
  return rosidl_runtime_c__String__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__leg_m(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_m(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_m(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__leg_m(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_m(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__leg_m(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_m(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__leg_m(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__leg_path_off(
  const void * untyped_member)
{
  const rosidl_runtime_c__uint32__Sequence * member =
    (const rosidl_runtime_c__uint32__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_path_off(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__uint32__Sequence * member =
    (const rosidl_runtime_c__uint32__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_path_off(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__uint32__Sequence * member =
    (rosidl_runtime_c__uint32__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__leg_path_off(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const uint32_t * item =
    ((const uint32_t *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_path_off(untyped_member, index));
  uint32_t * value =
    (uint32_t *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__leg_path_off(
  void * untyped_member, size_t index, const void * untyped_value)
{
  uint32_t * item =
    ((uint32_t *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_path_off(untyped_member, index));
  const uint32_t * value =
    (const uint32_t *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__leg_path_off(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__uint32__Sequence * member =
    (rosidl_runtime_c__uint32__Sequence *)(untyped_member);
  rosidl_runtime_c__uint32__Sequence__fini(member);
  return rosidl_runtime_c__uint32__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__leg_path_x(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_path_x(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_path_x(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__leg_path_x(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_path_x(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__leg_path_x(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_path_x(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__leg_path_x(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__leg_path_y(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_path_y(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_path_y(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__leg_path_y(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_path_y(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__leg_path_y(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_path_y(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__leg_path_y(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_message_member_array[7] = {
  {
    "available",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Response, available),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "ok",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Response, ok),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__ok,  // size() function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__ok,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__ok,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__ok,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__ok,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__ok  // resize(index) function pointer
  },
  {
    "reason",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Response, reason),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__reason,  // size() function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__reason,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__reason,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__reason,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__reason,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__reason  // resize(index) function pointer
  },
  {
    "leg_m",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Response, leg_m),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__leg_m,  // size() function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_m,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_m,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__leg_m,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__leg_m,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__leg_m  // resize(index) function pointer
  },
  {
    "leg_path_off",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT32,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Response, leg_path_off),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__leg_path_off,  // size() function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_path_off,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_path_off,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__leg_path_off,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__leg_path_off,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__leg_path_off  // resize(index) function pointer
  },
  {
    "leg_path_x",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Response, leg_path_x),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__leg_path_x,  // size() function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_path_x,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_path_x,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__leg_path_x,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__leg_path_x,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__leg_path_x  // resize(index) function pointer
  },
  {
    "leg_path_y",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__srv__NavCheck_Response, leg_path_y),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__size_function__NavCheck_Response__leg_path_y,  // size() function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_const_function__NavCheck_Response__leg_path_y,  // get_const(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__get_function__NavCheck_Response__leg_path_y,  // get(index) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__fetch_function__NavCheck_Response__leg_path_y,  // fetch(index, &value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__assign_function__NavCheck_Response__leg_path_y,  // assign(index, value) function pointer
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__resize_function__NavCheck_Response__leg_path_y  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_message_members = {
  "go2_msgs__srv",  // message namespace
  "NavCheck_Response",  // message name
  7,  // number of fields
  sizeof(go2_msgs__srv__NavCheck_Response),
  go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_message_member_array,  // message members
  go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_init_function,  // function to initialize message memory (memory has to be allocated)
  go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_message_type_support_handle = {
  0,
  &go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_go2_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, srv, NavCheck_Response)() {
  if (!go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_message_type_support_handle.typesupport_identifier) {
    go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &go2_msgs__srv__NavCheck_Response__rosidl_typesupport_introspection_c__NavCheck_Response_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "go2_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "go2_msgs/srv/detail/nav_check__rosidl_typesupport_introspection_c.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/service_introspection.h"

// this is intentionally not const to allow initialization later to prevent an initialization race
static rosidl_typesupport_introspection_c__ServiceMembers go2_msgs__srv__detail__nav_check__rosidl_typesupport_introspection_c__NavCheck_service_members = {
  "go2_msgs__srv",  // service namespace
  "NavCheck",  // service name
  // these two fields are initialized below on the first access
  NULL,  // request message
  // go2_msgs__srv__detail__nav_check__rosidl_typesupport_introspection_c__NavCheck_Request_message_type_support_handle,
  NULL  // response message
  // go2_msgs__srv__detail__nav_check__rosidl_typesupport_introspection_c__NavCheck_Response_message_type_support_handle
};

static rosidl_service_type_support_t go2_msgs__srv__detail__nav_check__rosidl_typesupport_introspection_c__NavCheck_service_type_support_handle = {
  0,
  &go2_msgs__srv__detail__nav_check__rosidl_typesupport_introspection_c__NavCheck_service_members,
  get_service_typesupport_handle_function,
};

// Forward declaration of request/response type support functions
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, srv, NavCheck_Request)();

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, srv, NavCheck_Response)();

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_go2_msgs
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, srv, NavCheck)() {
  if (!go2_msgs__srv__detail__nav_check__rosidl_typesupport_introspection_c__NavCheck_service_type_support_handle.typesupport_identifier) {
    go2_msgs__srv__detail__nav_check__rosidl_typesupport_introspection_c__NavCheck_service_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  rosidl_typesupport_introspection_c__ServiceMembers * service_members =
    (rosidl_typesupport_introspection_c__ServiceMembers *)go2_msgs__srv__detail__nav_check__rosidl_typesupport_introspection_c__NavCheck_service_type_support_handle.data;

  if (!service_members->request_members_) {
    service_members->request_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, srv, NavCheck_Request)()->data;
  }
  if (!service_members->response_members_) {
    service_members->response_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, srv, NavCheck_Response)()->data;
  }

  return &go2_msgs__srv__detail__nav_check__rosidl_typesupport_introspection_c__NavCheck_service_type_support_handle;
}
