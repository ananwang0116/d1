// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:msg/TaskCmd.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__TASK_CMD__STRUCT_H_
#define GO2_MSGS__MSG__DETAIL__TASK_CMD__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'COLLECT'.
/**
  * start collecting waypoints from /goal_pose
 */
static const char * const go2_msgs__msg__TaskCmd__COLLECT = "collect";

/// Constant 'RUN_ONCE'.
static const char * const go2_msgs__msg__TaskCmd__RUN_ONCE = "run_once";

/// Constant 'RUN_LOOP'.
static const char * const go2_msgs__msg__TaskCmd__RUN_LOOP = "run_loop";

/// Constant 'UNDO'.
/**
  * drop the last collected waypoint
 */
static const char * const go2_msgs__msg__TaskCmd__UNDO = "undo";

/// Constant 'CLEAR'.
static const char * const go2_msgs__msg__TaskCmd__CLEAR = "clear";

/// Constant 'CANCEL'.
/**
  * stop the current task (the dog stops; the remote is the e-stop)
 */
static const char * const go2_msgs__msg__TaskCmd__CANCEL = "cancel";

/// Constant 'SAVE'.
/**
  * arg = mission name
 */
static const char * const go2_msgs__msg__TaskCmd__SAVE = "save";

/// Constant 'LOAD'.
/**
  * arg = mission name
 */
static const char * const go2_msgs__msg__TaskCmd__LOAD = "load";

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'command'
// Member 'arg'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/TaskCmd in the package go2_msgs.
/**
  * /task_cmd from task_cli to task_executor. task_cli only sends; every judgement is in task_executor (spec 6.5).
 */
typedef struct go2_msgs__msg__TaskCmd
{
  std_msgs__msg__Header header;
  rosidl_runtime_c__String command;
  rosidl_runtime_c__String arg;
} go2_msgs__msg__TaskCmd;

// Struct for a sequence of go2_msgs__msg__TaskCmd.
typedef struct go2_msgs__msg__TaskCmd__Sequence
{
  go2_msgs__msg__TaskCmd * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__msg__TaskCmd__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__MSG__DETAIL__TASK_CMD__STRUCT_H_
