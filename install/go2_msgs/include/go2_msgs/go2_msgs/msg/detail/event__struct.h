// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:msg/Event.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__EVENT__STRUCT_H_
#define GO2_MSGS__MSG__DETAIL__EVENT__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'layer'
// Member 'name'
#include "rosidl_runtime_c/string.h"
// Member 'fields'
#include "diagnostic_msgs/msg/detail/key_value__struct.h"

/// Struct defined in msg/Event in the package go2_msgs.
/**
  * One decision or state change (spec P7 / section 8). Published on /<layer>_event and appended to <run>/events.log.
  * Text form: " <name> key=value key=value"
 */
typedef struct go2_msgs__msg__Event
{
  std_msgs__msg__Header header;
  /// dev | loc | per | mot | safe | task | run
  rosidl_runtime_c__String layer;
  /// upper-case event name, e.g. LIMIT, SKIP, START
  rosidl_runtime_c__String name;
  /// key = value pairs, keys carry units (gap_m, used_s)
  diagnostic_msgs__msg__KeyValue__Sequence fields;
} go2_msgs__msg__Event;

// Struct for a sequence of go2_msgs__msg__Event.
typedef struct go2_msgs__msg__Event__Sequence
{
  go2_msgs__msg__Event * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__msg__Event__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__MSG__DETAIL__EVENT__STRUCT_H_
