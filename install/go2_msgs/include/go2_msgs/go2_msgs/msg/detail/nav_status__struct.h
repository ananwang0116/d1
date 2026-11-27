// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:msg/NavStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__NAV_STATUS__STRUCT_H_
#define GO2_MSGS__MSG__DETAIL__NAV_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'IDLE'.
enum
{
  go2_msgs__msg__NavStatus__IDLE = 0
};

/// Constant 'FOLLOWING'.
enum
{
  go2_msgs__msg__NavStatus__FOLLOWING = 1
};

/// Constant 'ARRIVED'.
enum
{
  go2_msgs__msg__NavStatus__ARRIVED = 2
};

/// Constant 'FAILED'.
enum
{
  go2_msgs__msg__NavStatus__FAILED = 3
};

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'id'
// Member 'reason'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/NavStatus in the package go2_msgs.
/**
  * /mot_nav_status from mot_nav (10 Hz): what it is doing for the goal `id`.
 */
typedef struct go2_msgs__msg__NavStatus
{
  std_msgs__msg__Header header;
  rosidl_runtime_c__String id;
  uint8_t state;
  /// FAILED / waiting: no_map | no_pose | no_path | blocked | goal_blocked | start_blocked | ""
  rosidl_runtime_c__String reason;
  /// along the path, NaN when there is no path
  double remaining_m;
  /// distance from the body centre to the nearest wall / obstacle, NaN unknown
  double clearance_m;
  /// age of the path being followed, NaN when none
  double plan_age_s;
} go2_msgs__msg__NavStatus;

// Struct for a sequence of go2_msgs__msg__NavStatus.
typedef struct go2_msgs__msg__NavStatus__Sequence
{
  go2_msgs__msg__NavStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__msg__NavStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__MSG__DETAIL__NAV_STATUS__STRUCT_H_
