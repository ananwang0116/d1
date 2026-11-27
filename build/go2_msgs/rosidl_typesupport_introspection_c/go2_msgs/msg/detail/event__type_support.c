// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from go2_msgs:msg/Event.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "go2_msgs/msg/detail/event__rosidl_typesupport_introspection_c.h"
#include "go2_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "go2_msgs/msg/detail/event__functions.h"
#include "go2_msgs/msg/detail/event__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `layer`
// Member `name`
#include "rosidl_runtime_c/string_functions.h"
// Member `fields`
#include "diagnostic_msgs/msg/key_value.h"
// Member `fields`
#include "diagnostic_msgs/msg/detail/key_value__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  go2_msgs__msg__Event__init(message_memory);
}

void go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_fini_function(void * message_memory)
{
  go2_msgs__msg__Event__fini(message_memory);
}

size_t go2_msgs__msg__Event__rosidl_typesupport_introspection_c__size_function__Event__fields(
  const void * untyped_member)
{
  const diagnostic_msgs__msg__KeyValue__Sequence * member =
    (const diagnostic_msgs__msg__KeyValue__Sequence *)(untyped_member);
  return member->size;
}

const void * go2_msgs__msg__Event__rosidl_typesupport_introspection_c__get_const_function__Event__fields(
  const void * untyped_member, size_t index)
{
  const diagnostic_msgs__msg__KeyValue__Sequence * member =
    (const diagnostic_msgs__msg__KeyValue__Sequence *)(untyped_member);
  return &member->data[index];
}

void * go2_msgs__msg__Event__rosidl_typesupport_introspection_c__get_function__Event__fields(
  void * untyped_member, size_t index)
{
  diagnostic_msgs__msg__KeyValue__Sequence * member =
    (diagnostic_msgs__msg__KeyValue__Sequence *)(untyped_member);
  return &member->data[index];
}

void go2_msgs__msg__Event__rosidl_typesupport_introspection_c__fetch_function__Event__fields(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const diagnostic_msgs__msg__KeyValue * item =
    ((const diagnostic_msgs__msg__KeyValue *)
    go2_msgs__msg__Event__rosidl_typesupport_introspection_c__get_const_function__Event__fields(untyped_member, index));
  diagnostic_msgs__msg__KeyValue * value =
    (diagnostic_msgs__msg__KeyValue *)(untyped_value);
  *value = *item;
}

void go2_msgs__msg__Event__rosidl_typesupport_introspection_c__assign_function__Event__fields(
  void * untyped_member, size_t index, const void * untyped_value)
{
  diagnostic_msgs__msg__KeyValue * item =
    ((diagnostic_msgs__msg__KeyValue *)
    go2_msgs__msg__Event__rosidl_typesupport_introspection_c__get_function__Event__fields(untyped_member, index));
  const diagnostic_msgs__msg__KeyValue * value =
    (const diagnostic_msgs__msg__KeyValue *)(untyped_value);
  *item = *value;
}

bool go2_msgs__msg__Event__rosidl_typesupport_introspection_c__resize_function__Event__fields(
  void * untyped_member, size_t size)
{
  diagnostic_msgs__msg__KeyValue__Sequence * member =
    (diagnostic_msgs__msg__KeyValue__Sequence *)(untyped_member);
  diagnostic_msgs__msg__KeyValue__Sequence__fini(member);
  return diagnostic_msgs__msg__KeyValue__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_member_array[4] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__Event, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "layer",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__Event, layer),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "name",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__Event, name),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "fields",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(go2_msgs__msg__Event, fields),  // bytes offset in struct
    NULL,  // default value
    go2_msgs__msg__Event__rosidl_typesupport_introspection_c__size_function__Event__fields,  // size() function pointer
    go2_msgs__msg__Event__rosidl_typesupport_introspection_c__get_const_function__Event__fields,  // get_const(index) function pointer
    go2_msgs__msg__Event__rosidl_typesupport_introspection_c__get_function__Event__fields,  // get(index) function pointer
    go2_msgs__msg__Event__rosidl_typesupport_introspection_c__fetch_function__Event__fields,  // fetch(index, &value) function pointer
    go2_msgs__msg__Event__rosidl_typesupport_introspection_c__assign_function__Event__fields,  // assign(index, value) function pointer
    go2_msgs__msg__Event__rosidl_typesupport_introspection_c__resize_function__Event__fields  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_members = {
  "go2_msgs__msg",  // message namespace
  "Event",  // message name
  4,  // number of fields
  sizeof(go2_msgs__msg__Event),
  go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_member_array,  // message members
  go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_init_function,  // function to initialize message memory (memory has to be allocated)
  go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_type_support_handle = {
  0,
  &go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_go2_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, go2_msgs, msg, Event)() {
  go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_member_array[3].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, diagnostic_msgs, msg, KeyValue)();
  if (!go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_type_support_handle.typesupport_identifier) {
    go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &go2_msgs__msg__Event__rosidl_typesupport_introspection_c__Event_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
