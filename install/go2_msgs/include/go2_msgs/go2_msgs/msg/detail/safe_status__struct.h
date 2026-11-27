// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:msg/SafeStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__SAFE_STATUS__STRUCT_H_
#define GO2_MSGS__MSG__DETAIL__SAFE_STATUS__STRUCT_H_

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
// Member 'direction'
// Member 'reason'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/SafeStatus in the package go2_msgs.
/**
  * /safe_status from safe_gate: what was limited and why (spec 2, L4). safe_gate only limits, never creates motion.
 */
typedef struct go2_msgs__msg__SafeStatus
{
  std_msgs__msg__Header header;
  /// true while any component of the command is reduced
  bool limiting;
  /// front | back | left | right | turn | all | ""
  rosidl_runtime_c__String direction;
  /// obstacle | stale_scan | loc_lost | dev_fault | no_input | ""
  rosidl_runtime_c__String reason;
  /// free distance in the limited direction, NaN when unknown
  double gap_m;
  /// distance needed to stop from the incoming speed
  double brake_distance_m;
  /// vx_mps vy_mps wz_radps from /mot_cmd_vel
  double cmd_in[3];
  /// vx_mps vy_mps wz_radps on /safe_cmd_vel
  double cmd_out[3];
} go2_msgs__msg__SafeStatus;

// Struct for a sequence of go2_msgs__msg__SafeStatus.
typedef struct go2_msgs__msg__SafeStatus__Sequence
{
  go2_msgs__msg__SafeStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__msg__SafeStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__MSG__DETAIL__SAFE_STATUS__STRUCT_H_
