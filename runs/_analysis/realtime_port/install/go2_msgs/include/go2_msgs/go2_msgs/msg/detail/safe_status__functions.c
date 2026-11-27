// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from go2_msgs:msg/SafeStatus.idl
// generated code does not contain a copyright notice
#include "go2_msgs/msg/detail/safe_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `direction`
// Member `reason`
#include "rosidl_runtime_c/string_functions.h"

bool
go2_msgs__msg__SafeStatus__init(go2_msgs__msg__SafeStatus * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    go2_msgs__msg__SafeStatus__fini(msg);
    return false;
  }
  // limiting
  // direction
  if (!rosidl_runtime_c__String__init(&msg->direction)) {
    go2_msgs__msg__SafeStatus__fini(msg);
    return false;
  }
  // reason
  if (!rosidl_runtime_c__String__init(&msg->reason)) {
    go2_msgs__msg__SafeStatus__fini(msg);
    return false;
  }
  // gap_m
  // brake_distance_m
  // cmd_in
  // cmd_out
  return true;
}

void
go2_msgs__msg__SafeStatus__fini(go2_msgs__msg__SafeStatus * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // limiting
  // direction
  rosidl_runtime_c__String__fini(&msg->direction);
  // reason
  rosidl_runtime_c__String__fini(&msg->reason);
  // gap_m
  // brake_distance_m
  // cmd_in
  // cmd_out
}

bool
go2_msgs__msg__SafeStatus__are_equal(const go2_msgs__msg__SafeStatus * lhs, const go2_msgs__msg__SafeStatus * rhs)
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
  // limiting
  if (lhs->limiting != rhs->limiting) {
    return false;
  }
  // direction
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->direction), &(rhs->direction)))
  {
    return false;
  }
  // reason
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->reason), &(rhs->reason)))
  {
    return false;
  }
  // gap_m
  if (lhs->gap_m != rhs->gap_m) {
    return false;
  }
  // brake_distance_m
  if (lhs->brake_distance_m != rhs->brake_distance_m) {
    return false;
  }
  // cmd_in
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->cmd_in[i] != rhs->cmd_in[i]) {
      return false;
    }
  }
  // cmd_out
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->cmd_out[i] != rhs->cmd_out[i]) {
      return false;
    }
  }
  return true;
}

bool
go2_msgs__msg__SafeStatus__copy(
  const go2_msgs__msg__SafeStatus * input,
  go2_msgs__msg__SafeStatus * output)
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
  // limiting
  output->limiting = input->limiting;
  // direction
  if (!rosidl_runtime_c__String__copy(
      &(input->direction), &(output->direction)))
  {
    return false;
  }
  // reason
  if (!rosidl_runtime_c__String__copy(
      &(input->reason), &(output->reason)))
  {
    return false;
  }
  // gap_m
  output->gap_m = input->gap_m;
  // brake_distance_m
  output->brake_distance_m = input->brake_distance_m;
  // cmd_in
  for (size_t i = 0; i < 3; ++i) {
    output->cmd_in[i] = input->cmd_in[i];
  }
  // cmd_out
  for (size_t i = 0; i < 3; ++i) {
    output->cmd_out[i] = input->cmd_out[i];
  }
  return true;
}

go2_msgs__msg__SafeStatus *
go2_msgs__msg__SafeStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__SafeStatus * msg = (go2_msgs__msg__SafeStatus *)allocator.allocate(sizeof(go2_msgs__msg__SafeStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(go2_msgs__msg__SafeStatus));
  bool success = go2_msgs__msg__SafeStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
go2_msgs__msg__SafeStatus__destroy(go2_msgs__msg__SafeStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    go2_msgs__msg__SafeStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
go2_msgs__msg__SafeStatus__Sequence__init(go2_msgs__msg__SafeStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__SafeStatus * data = NULL;

  if (size) {
    data = (go2_msgs__msg__SafeStatus *)allocator.zero_allocate(size, sizeof(go2_msgs__msg__SafeStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = go2_msgs__msg__SafeStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        go2_msgs__msg__SafeStatus__fini(&data[i - 1]);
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
go2_msgs__msg__SafeStatus__Sequence__fini(go2_msgs__msg__SafeStatus__Sequence * array)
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
      go2_msgs__msg__SafeStatus__fini(&array->data[i]);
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

go2_msgs__msg__SafeStatus__Sequence *
go2_msgs__msg__SafeStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__SafeStatus__Sequence * array = (go2_msgs__msg__SafeStatus__Sequence *)allocator.allocate(sizeof(go2_msgs__msg__SafeStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = go2_msgs__msg__SafeStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
go2_msgs__msg__SafeStatus__Sequence__destroy(go2_msgs__msg__SafeStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    go2_msgs__msg__SafeStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
go2_msgs__msg__SafeStatus__Sequence__are_equal(const go2_msgs__msg__SafeStatus__Sequence * lhs, const go2_msgs__msg__SafeStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!go2_msgs__msg__SafeStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
go2_msgs__msg__SafeStatus__Sequence__copy(
  const go2_msgs__msg__SafeStatus__Sequence * input,
  go2_msgs__msg__SafeStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(go2_msgs__msg__SafeStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    go2_msgs__msg__SafeStatus * data =
      (go2_msgs__msg__SafeStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!go2_msgs__msg__SafeStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          go2_msgs__msg__SafeStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!go2_msgs__msg__SafeStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
