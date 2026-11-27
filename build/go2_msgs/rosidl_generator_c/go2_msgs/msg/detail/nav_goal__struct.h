// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from go2_msgs:msg/NavGoal.idl
// generated code does not contain a copyright notice

#ifndef GO2_MSGS__MSG__DETAIL__NAV_GOAL__STRUCT_H_
#define GO2_MSGS__MSG__DETAIL__NAV_GOAL__STRUCT_H_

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
// Member 'id'
#include "rosidl_runtime_c/string.h"
// Member 'path_x'
// Member 'path_y'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/NavGoal in the package go2_msgs.
/**
  * /mot_nav_goal from task_executor to mot_nav (replaces the Nav2 ComputePathToPose / FollowPath actions).
  * One goal at a time. Re-send it about once a second as a keep-alive: mot_nav treats a goal that was not refreshed for
  * goal_timeout_s as cancelled (the executor died -> the dog stops). A new `id` forces a fresh plan; active=false cancels.
  *
  * Two kinds of goal:
  *   point goal  (follow_path=false): plan with A* from the dog to (x, y).
  *   path goal   (follow_path=true):  follow the taught polyline path_x/path_y (map frame) as it is: no A* on it. A far-off dog
  *               first joins it (A* to the nearest path point); a blocked stretch is detoured (A* to a later path point).
  *               (x, y) is the path's last point.
  * After arriving (body centre within radius_m), use_yaw=true makes mot_nav turn on the spot to `yaw` and only then report ARRIVED.
 */
typedef struct go2_msgs__msg__NavGoal
{
  std_msgs__msg__Header header;
  rosidl_runtime_c__String id;
  bool active;
  /// frame map
  double x;
  double y;
  /// arrived = body centre within this radius
  double radius_m;
  /// 100 = speeds.yaml limits; the executor lowers it while localisation is DEGRADED
  double speed_pct;
  bool use_yaw;
  /// frame map, only when use_yaw
  double yaw;
  bool follow_path;
  rosidl_runtime_c__double__Sequence path_x;
  rosidl_runtime_c__double__Sequence path_y;
} go2_msgs__msg__NavGoal;

// Struct for a sequence of go2_msgs__msg__NavGoal.
typedef struct go2_msgs__msg__NavGoal__Sequence
{
  go2_msgs__msg__NavGoal * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} go2_msgs__msg__NavGoal__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // GO2_MSGS__MSG__DETAIL__NAV_GOAL__STRUCT_H_
