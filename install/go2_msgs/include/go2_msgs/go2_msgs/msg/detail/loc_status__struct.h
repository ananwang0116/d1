// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:msg/LocStatus.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__LOC_STATUS__STRUCT_H_
#define GO2_MSGS__MSG__DETAIL__LOC_STATUS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'OK'.
enum
{
  go2_msgs__msg__LocStatus__OK = 0
};

/// Constant 'DEGRADED'.
enum
{
  go2_msgs__msg__LocStatus__DEGRADED = 1
};

/// Constant 'LOST'.
enum
{
  go2_msgs__msg__LocStatus__LOST = 2
};

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'reason'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/LocStatus in the package go2_msgs.
/**
  * /loc_status from loc_pose: the single judge of "is the localisation trustworthy" (spec 4).
 */
typedef struct go2_msgs__msg__LocStatus
{
  std_msgs__msg__Header header;
  uint8_t state;
  /// why not OK; empty when OK
  rosidl_runtime_c__String reason;
  /// age of the newest /kilo_odom
  double kilo_age_s;
  /// last /loc_map_score, NaN when unknown
  double map_score;
} go2_msgs__msg__LocStatus;

// Struct for a sequence of go2_msgs__msg__LocStatus.
typedef struct go2_msgs__msg__LocStatus__Sequence
{
  go2_msgs__msg__LocStatus * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__msg__LocStatus__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__MSG__DETAIL__LOC_STATUS__STRUCT_H_
