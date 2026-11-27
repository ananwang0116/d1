// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:srv/NavCheck.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__SRV__DETAIL__NAV_CHECK__STRUCT_H_
#define GO2_MSGS__SRV__DETAIL__NAV_CHECK__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'x'
// Member 'y'
// Member 'radius_m'
// Member 'path_off'
// Member 'path_x'
// Member 'path_y'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in srv/NavCheck in the package go2_msgs.
typedef struct go2_msgs__srv__NavCheck_Request
{
  rosidl_runtime_c__double__Sequence x;
  rosidl_runtime_c__double__Sequence y;
  rosidl_runtime_c__double__Sequence radius_m;
  rosidl_runtime_c__uint32__Sequence path_off;
  rosidl_runtime_c__double__Sequence path_x;
  rosidl_runtime_c__double__Sequence path_y;
  bool use_start;
  double start_x;
  double start_y;
} go2_msgs__srv__NavCheck_Request;

// Struct for a sequence of go2_msgs__srv__NavCheck_Request.
typedef struct go2_msgs__srv__NavCheck_Request__Sequence
{
  go2_msgs__srv__NavCheck_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__srv__NavCheck_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'ok'
// Member 'leg_m'
// Member 'leg_path_off'
// Member 'leg_path_x'
// Member 'leg_path_y'
// already included above
// #include "rosidl_runtime_c/primitives_sequence.h"
// Member 'reason'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/NavCheck in the package go2_msgs.
typedef struct go2_msgs__srv__NavCheck_Response
{
  /// false when no costmap has arrived yet (reason[] is then empty)
  bool available;
  rosidl_runtime_c__boolean__Sequence ok;
  /// "" when ok, else a short problem text
  rosidl_runtime_c__String__Sequence reason;
  /// length of the A* leg to this waypoint (0 for the first one without use_start)
  rosidl_runtime_c__double__Sequence leg_m;
  /// Geometry of those A* legs, for display only (the web console draws the later legs of a route): leg k is
  /// leg_path_x/y[leg_path_off[k] : leg_path_off[k+1]] (leg_path_off has n+1 entries; an empty range = no leg for that waypoint).
  rosidl_runtime_c__uint32__Sequence leg_path_off;
  rosidl_runtime_c__double__Sequence leg_path_x;
  rosidl_runtime_c__double__Sequence leg_path_y;
} go2_msgs__srv__NavCheck_Response;

// Struct for a sequence of go2_msgs__srv__NavCheck_Response.
typedef struct go2_msgs__srv__NavCheck_Response__Sequence
{
  go2_msgs__srv__NavCheck_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__srv__NavCheck_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__SRV__DETAIL__NAV_CHECK__STRUCT_H_
