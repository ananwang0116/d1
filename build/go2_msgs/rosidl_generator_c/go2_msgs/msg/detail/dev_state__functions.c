// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from go2_msgs:msg/DevState.idl
// generated code does not contain a copyright notice
#include "go2_msgs/msg/detail/dev_state__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `fault_reason`
#include "rosidl_runtime_c/string_functions.h"

bool
go2_msgs__msg__DevState__init(go2_msgs__msg__DevState * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    go2_msgs__msg__DevState__fini(msg);
    return false;
  }
  // error_code
  // state_age_s
  // fault
  // fault_reason
  if (!rosidl_runtime_c__String__init(&msg->fault_reason)) {
    go2_msgs__msg__DevState__fini(msg);
    return false;
  }
  // battery_v
  // max_motor_temp_c
  // gait_type
  // mode
  // body_height_m
  // position_m
  // velocity_mps
  // yaw_speed_radps
  // roll_rad
  // pitch_rad
  // yaw_rad
  // foot_force
  return true;
}

void
go2_msgs__msg__DevState__fini(go2_msgs__msg__DevState * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // error_code
  // state_age_s
  // fault
  // fault_reason
  rosidl_runtime_c__String__fini(&msg->fault_reason);
  // battery_v
  // max_motor_temp_c
  // gait_type
  // mode
  // body_height_m
  // position_m
  // velocity_mps
  // yaw_speed_radps
  // roll_rad
  // pitch_rad
  // yaw_rad
  // foot_force
}

bool
go2_msgs__msg__DevState__are_equal(const go2_msgs__msg__DevState * lhs, const go2_msgs__msg__DevState * rhs)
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
  // error_code
  if (lhs->error_code != rhs->error_code) {
    return false;
  }
  // state_age_s
  if (lhs->state_age_s != rhs->state_age_s) {
    return false;
  }
  // fault
  if (lhs->fault != rhs->fault) {
    return false;
  }
  // fault_reason
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->fault_reason), &(rhs->fault_reason)))
  {
    return false;
  }
  // battery_v
  if (lhs->battery_v != rhs->battery_v) {
    return false;
  }
  // max_motor_temp_c
  if (lhs->max_motor_temp_c != rhs->max_motor_temp_c) {
    return false;
  }
  // gait_type
  if (lhs->gait_type != rhs->gait_type) {
    return false;
  }
  // mode
  if (lhs->mode != rhs->mode) {
    return false;
  }
  // body_height_m
  if (lhs->body_height_m != rhs->body_height_m) {
    return false;
  }
  // position_m
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->position_m[i] != rhs->position_m[i]) {
      return false;
    }
  }
  // velocity_mps
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->velocity_mps[i] != rhs->velocity_mps[i]) {
      return false;
    }
  }
  // yaw_speed_radps
  if (lhs->yaw_speed_radps != rhs->yaw_speed_radps) {
    return false;
  }
  // roll_rad
  if (lhs->roll_rad != rhs->roll_rad) {
    return false;
  }
  // pitch_rad
  if (lhs->pitch_rad != rhs->pitch_rad) {
    return false;
  }
  // yaw_rad
  if (lhs->yaw_rad != rhs->yaw_rad) {
    return false;
  }
  // foot_force
  for (size_t i = 0; i < 4; ++i) {
    if (lhs->foot_force[i] != rhs->foot_force[i]) {
      return false;
    }
  }
  return true;
}

bool
go2_msgs__msg__DevState__copy(
  const go2_msgs__msg__DevState * input,
  go2_msgs__msg__DevState * output)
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
  // error_code
  output->error_code = input->error_code;
  // state_age_s
  output->state_age_s = input->state_age_s;
  // fault
  output->fault = input->fault;
  // fault_reason
  if (!rosidl_runtime_c__String__copy(
      &(input->fault_reason), &(output->fault_reason)))
  {
    return false;
  }
  // battery_v
  output->battery_v = input->battery_v;
  // max_motor_temp_c
  output->max_motor_temp_c = input->max_motor_temp_c;
  // gait_type
  output->gait_type = input->gait_type;
  // mode
  output->mode = input->mode;
  // body_height_m
  output->body_height_m = input->body_height_m;
  // position_m
  for (size_t i = 0; i < 3; ++i) {
    output->position_m[i] = input->position_m[i];
  }
  // velocity_mps
  for (size_t i = 0; i < 3; ++i) {
    output->velocity_mps[i] = input->velocity_mps[i];
  }
  // yaw_speed_radps
  output->yaw_speed_radps = input->yaw_speed_radps;
  // roll_rad
  output->roll_rad = input->roll_rad;
  // pitch_rad
  output->pitch_rad = input->pitch_rad;
  // yaw_rad
  output->yaw_rad = input->yaw_rad;
  // foot_force
  for (size_t i = 0; i < 4; ++i) {
    output->foot_force[i] = input->foot_force[i];
  }
  return true;
}

go2_msgs__msg__DevState *
go2_msgs__msg__DevState__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__DevState * msg = (go2_msgs__msg__DevState *)allocator.allocate(sizeof(go2_msgs__msg__DevState), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(go2_msgs__msg__DevState));
  bool success = go2_msgs__msg__DevState__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
go2_msgs__msg__DevState__destroy(go2_msgs__msg__DevState * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    go2_msgs__msg__DevState__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
go2_msgs__msg__DevState__Sequence__init(go2_msgs__msg__DevState__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__DevState * data = NULL;

  if (size) {
    data = (go2_msgs__msg__DevState *)allocator.zero_allocate(size, sizeof(go2_msgs__msg__DevState), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = go2_msgs__msg__DevState__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        go2_msgs__msg__DevState__fini(&data[i - 1]);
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
go2_msgs__msg__DevState__Sequence__fini(go2_msgs__msg__DevState__Sequence * array)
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
      go2_msgs__msg__DevState__fini(&array->data[i]);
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

go2_msgs__msg__DevState__Sequence *
go2_msgs__msg__DevState__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__DevState__Sequence * array = (go2_msgs__msg__DevState__Sequence *)allocator.allocate(sizeof(go2_msgs__msg__DevState__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = go2_msgs__msg__DevState__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
go2_msgs__msg__DevState__Sequence__destroy(go2_msgs__msg__DevState__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    go2_msgs__msg__DevState__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
go2_msgs__msg__DevState__Sequence__are_equal(const go2_msgs__msg__DevState__Sequence * lhs, const go2_msgs__msg__DevState__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!go2_msgs__msg__DevState__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
go2_msgs__msg__DevState__Sequence__copy(
  const go2_msgs__msg__DevState__Sequence * input,
  go2_msgs__msg__DevState__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(go2_msgs__msg__DevState);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    go2_msgs__msg__DevState * data =
      (go2_msgs__msg__DevState *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!go2_msgs__msg__DevState__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          go2_msgs__msg__DevState__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!go2_msgs__msg__DevState__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
