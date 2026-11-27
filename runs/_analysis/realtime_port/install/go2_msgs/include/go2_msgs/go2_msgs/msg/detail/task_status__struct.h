// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:msg/TaskStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__TASK_STATUS__STRUCT_H_
#define GO2_MSGS__MSG__DETAIL__TASK_STATUS__STRUCT_H_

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
// Member 'mission'
// Member 'mode'
// Member 'waypoint_state'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/TaskStatus in the package go2_msgs.
/**
  * /task_status from task_executor.
 */
typedef struct go2_msgs__msg__TaskStatus
{
  std_msgs__msg__Header header;
  /// mission name, "" for a single goal
  rosidl_runtime_c__String mission;
  /// idle | collecting | once | loop
  rosidl_runtime_c__String mode;
  /// -1 when idle
  int32_t waypoint_index;
  int32_t waypoint_count;
  /// PENDING | APPROACH | RECOVER | ARRIVED | SKIPPED
  rosidl_runtime_c__String waypoint_state;
  double budget_used_s;
  int32_t tries;
  /// along the path, NaN when unknown
  double remaining_m;
} go2_msgs__msg__TaskStatus;

// Struct for a sequence of go2_msgs__msg__TaskStatus.
typedef struct go2_msgs__msg__TaskStatus__Sequence
{
  go2_msgs__msg__TaskStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__msg__TaskStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__MSG__DETAIL__TASK_STATUS__STRUCT_H_
