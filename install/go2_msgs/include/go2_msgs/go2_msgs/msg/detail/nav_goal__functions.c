// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from go2_msgs:msg/NavGoal.idl
// generated code does not contain a copyright notice
#include "go2_msgs/msg/detail/nav_goal__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `id`
#include "rosidl_runtime_c/string_functions.h"
// Member `path_x`
// Member `path_y`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
go2_msgs__msg__NavGoal__init(go2_msgs__msg__NavGoal * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    go2_msgs__msg__NavGoal__fini(msg);
    return false;
  }
  // id
  if (!rosidl_runtime_c__String__init(&msg->id)) {
    go2_msgs__msg__NavGoal__fini(msg);
    return false;
  }
  // active
  // x
  // y
  // radius_m
  // speed_pct
  // use_yaw
  // yaw
  // follow_path
  // path_x
  if (!rosidl_runtime_c__double__Sequence__init(&msg->path_x, 0)) {
    go2_msgs__msg__NavGoal__fini(msg);
    return false;
  }
  // path_y
  if (!rosidl_runtime_c__double__Sequence__init(&msg->path_y, 0)) {
    go2_msgs__msg__NavGoal__fini(msg);
    return false;
  }
  return true;
}

void
go2_msgs__msg__NavGoal__fini(go2_msgs__msg__NavGoal * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // id
  rosidl_runtime_c__String__fini(&msg->id);
  // active
  // x
  // y
  // radius_m
  // speed_pct
  // use_yaw
  // yaw
  // follow_path
  // path_x
  rosidl_runtime_c__double__Sequence__fini(&msg->path_x);
  // path_y
  rosidl_runtime_c__double__Sequence__fini(&msg->path_y);
}

bool
go2_msgs__msg__NavGoal__are_equal(const go2_msgs__msg__NavGoal * lhs, const go2_msgs__msg__NavGoal * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // id
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->id), &(rhs->id)))
  {
    return false;
  }
  // active
  if (lhs->active != rhs->active) {
    return false;
  }
  // x
  if (lhs->x != rhs->x) {
    return false;
  }
  // y
  if (lhs->y != rhs->y) {
    return false;
  }
  // radius_m
  if (lhs->radius_m != rhs->radius_m) {
    return false;
  }
  // speed_pct
  if (lhs->speed_pct != rhs->speed_pct) {
    return false;
  }
  // use_yaw
  if (lhs->use_yaw != rhs->use_yaw) {
    return false;
  }
  // yaw
  if (lhs->yaw != rhs->yaw) {
    return false;
  }
  // follow_path
  if (lhs->follow_path != rhs->follow_path) {
    return false;
  }
  // path_x
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->path_x), &(rhs->path_x)))
  {
    return false;
  }
  // path_y
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->path_y), &(rhs->path_y)))
  {
    return false;
  }
  return true;
}

bool
go2_msgs__msg__NavGoal__copy(
  const go2_msgs__msg__NavGoal * input,
  go2_msgs__msg__NavGoal * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // id
  if (!rosidl_runtime_c__String__copy(
      &(input->id), &(output->id)))
  {
    return false;
  }
  // active
  output->active = input->active;
  // x
  output->x = input->x;
  // y
  output->y = input->y;
  // radius_m
  output->radius_m = input->radius_m;
  // speed_pct
  output->speed_pct = input->speed_pct;
  // use_yaw
  output->use_yaw = input->use_yaw;
  // yaw
  output->yaw = input->yaw;
  // follow_path
  output->follow_path = input->follow_path;
  // path_x
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->path_x), &(output->path_x)))
  {
    return false;
  }
  // path_y
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->path_y), &(output->path_y)))
  {
    return false;
  }
  return true;
}

go2_msgs__msg__NavGoal *
go2_msgs__msg__NavGoal__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__NavGoal * msg = (go2_msgs__msg__NavGoal *)allocator.allocate(sizeof(go2_msgs__msg__NavGoal), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(go2_msgs__msg__NavGoal));
  bool success = go2_msgs__msg__NavGoal__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
go2_msgs__msg__NavGoal__destroy(go2_msgs__msg__NavGoal * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    go2_msgs__msg__NavGoal__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
go2_msgs__msg__NavGoal__Sequence__init(go2_msgs__msg__NavGoal__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__NavGoal * data = NULL;

  if (size) {
    data = (go2_msgs__msg__NavGoal *)allocator.zero_allocate(size, sizeof(go2_msgs__msg__NavGoal), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = go2_msgs__msg__NavGoal__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        go2_msgs__msg__NavGoal__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
go2_msgs__msg__NavGoal__Sequence__fini(go2_msgs__msg__NavGoal__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      go2_msgs__msg__NavGoal__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

go2_msgs__msg__NavGoal__Sequence *
go2_msgs__msg__NavGoal__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__NavGoal__Sequence * array = (go2_msgs__msg__NavGoal__Sequence *)allocator.allocate(sizeof(go2_msgs__msg__NavGoal__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = go2_msgs__msg__NavGoal__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
go2_msgs__msg__NavGoal__Sequence__destroy(go2_msgs__msg__NavGoal__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    go2_msgs__msg__NavGoal__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
go2_msgs__msg__NavGoal__Sequence__are_equal(const go2_msgs__msg__NavGoal__Sequence * lhs, const go2_msgs__msg__NavGoal__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!go2_msgs__msg__NavGoal__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
go2_msgs__msg__NavGoal__Sequence__copy(
  const go2_msgs__msg__NavGoal__Sequence * input,
  go2_msgs__msg__NavGoal__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(go2_msgs__msg__NavGoal);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    go2_msgs__msg__NavGoal * data =
      (go2_msgs__msg__NavGoal *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!go2_msgs__msg__NavGoal__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          go2_msgs__msg__NavGoal__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!go2_msgs__msg__NavGoal__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
