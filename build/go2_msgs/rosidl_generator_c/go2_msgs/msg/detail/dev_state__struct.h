// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:msg/DevState.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__DEV_STATE__STRUCT_H_
#define GO2_MSGS__MSG__DETAIL__DEV_STATE__STRUCT_H_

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
// Member 'fault_reason'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/DevState in the package go2_msgs.
/**
  * /dev_state: the dog's state from dev_bridge (replaces /bridge_status + /bridge_sport_state, which were
  * index-addressed Float64MultiArray arrays and were misread once). Named fields only.
 */
typedef struct go2_msgs__msg__DevState
{
  std_msgs__msg__Header header;
  /// health
  /// SportModeState.error_code; 100 is this dog's normal idle value (whitelisted)
  int32_t error_code;
  /// age of the newest rt/sportmodestate sample
  double state_age_s;
  /// true = the dog must not be driven
  bool fault;
  /// empty when fault == false
  rosidl_runtime_c__String fault_reason;
  double battery_v;
  double max_motor_temp_c;
  /// the dog's own estimate (independent reference for Leg-KILO; never used for localisation)
  uint8_t gait_type;
  uint8_t mode;
  double body_height_m;
  double position_m[3];
  double velocity_mps[3];
  double yaw_speed_radps;
  double roll_rad;
  double pitch_rad;
  double yaw_rad;
  /// raw units; always 0 on this dog so far
  double foot_force[4];
} go2_msgs__msg__DevState;

// Struct for a sequence of go2_msgs__msg__DevState.
typedef struct go2_msgs__msg__DevState__Sequence
{
  go2_msgs__msg__DevState * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__msg__DevState__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__MSG__DETAIL__DEV_STATE__STRUCT_H_
