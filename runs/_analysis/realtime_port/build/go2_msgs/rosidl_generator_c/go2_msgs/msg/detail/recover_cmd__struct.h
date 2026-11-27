// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:msg/RecoverCmd.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__RECOVER_CMD__STRUCT_H_
#define GO2_MSGS__MSG__DETAIL__RECOVER_CMD__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'BACKUP'.
/**
  * value = distance to back up (positive)
 */
static const char * const go2_msgs__msg__RecoverCmd__BACKUP = "backup";

/// Constant 'TURN'.
/**
  * value = relative turn (+ = left)
 */
static const char * const go2_msgs__msg__RecoverCmd__TURN = "turn";

/// Constant 'TURN_TO'.
/**
  * value = absolute yaw in frame odom
 */
static const char * const go2_msgs__msg__RecoverCmd__TURN_TO = "turn_to";

/// Constant 'STOP'.
/**
  * abort the running motion
 */
static const char * const go2_msgs__msg__RecoverCmd__STOP = "stop";

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'id'
// Member 'action'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/RecoverCmd in the package go2_msgs.
/**
  * /mot_recover_cmd from task_executor to mot_recover (spec 6.3 recovery ladder). Result: event RECOVER_DONE id=.. result=..
 */
typedef struct go2_msgs__msg__RecoverCmd
{
  std_msgs__msg__Header header;
  /// chosen by the requester, echoed in the result event
  rosidl_runtime_c__String id;
  rosidl_runtime_c__String action;
  double value;
} go2_msgs__msg__RecoverCmd;

// Struct for a sequence of go2_msgs__msg__RecoverCmd.
typedef struct go2_msgs__msg__RecoverCmd__Sequence
{
  go2_msgs__msg__RecoverCmd * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__msg__RecoverCmd__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__MSG__DETAIL__RECOVER_CMD__STRUCT_H_
