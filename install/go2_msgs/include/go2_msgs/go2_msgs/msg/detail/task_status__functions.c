// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from go2_msgs:msg/TaskStatus.idl
// generated code does not contain a copyright notice
#include "go2_msgs/msg/detail/task_status__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `mission`
// Member `mode`
// Member `waypoint_state`
#include "rosidl_runtime_c/string_functions.h"

bool
go2_msgs__msg__TaskStatus__init(go2_msgs__msg__TaskStatus * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    go2_msgs__msg__TaskStatus__fini(msg);
    return false;
  }
  // mission
  if (!rosidl_runtime_c__String__init(&msg->mission)) {
    go2_msgs__msg__TaskStatus__fini(msg);
    return false;
  }
  // mode
  if (!rosidl_runtime_c__String__init(&msg->mode)) {
    go2_msgs__msg__TaskStatus__fini(msg);
    return false;
  }
  // waypoint_index
  // waypoint_count
  // waypoint_state
  if (!rosidl_runtime_c__String__init(&msg->waypoint_state)) {
    go2_msgs__msg__TaskStatus__fini(msg);
    return false;
  }
  // budget_used_s
  // tries
  // remaining_m
  return true;
}

void
go2_msgs__msg__TaskStatus__fini(go2_msgs__msg__TaskStatus * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // mission
  rosidl_runtime_c__String__fini(&msg->mission);
  // mode
  rosidl_runtime_c__String__fini(&msg->mode);
  // waypoint_index
  // waypoint_count
  // waypoint_state
  rosidl_runtime_c__String__fini(&msg->waypoint_state);
  // budget_used_s
  // tries
  // remaining_m
}

bool
go2_msgs__msg__TaskStatus__are_equal(const go2_msgs__msg__TaskStatus * lhs, const go2_msgs__msg__TaskStatus * rhs)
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
  // mission
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->mission), &(rhs->mission)))
  {
    return false;
  }
  // mode
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->mode), &(rhs->mode)))
  {
    return false;
  }
  // waypoint_index
  if (lhs->waypoint_index != rhs->waypoint_index) {
    return false;
  }
  // waypoint_count
  if (lhs->waypoint_count != rhs->waypoint_count) {
    return false;
  }
  // waypoint_state
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->waypoint_state), &(rhs->waypoint_state)))
  {
    return false;
  }
  // budget_used_s
  if (lhs->budget_used_s != rhs->budget_used_s) {
    return false;
  }
  // tries
  if (lhs->tries != rhs->tries) {
    return false;
  }
  // remaining_m
  if (lhs->remaining_m != rhs->remaining_m) {
    return false;
  }
  return true;
}

bool
go2_msgs__msg__TaskStatus__copy(
  const go2_msgs__msg__TaskStatus * input,
  go2_msgs__msg__TaskStatus * output)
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
  // mission
  if (!rosidl_runtime_c__String__copy(
      &(input->mission), &(output->mission)))
  {
    return false;
  }
  // mode
  if (!rosidl_runtime_c__String__copy(
      &(input->mode), &(output->mode)))
  {
    return false;
  }
  // waypoint_index
  output->waypoint_index = input->waypoint_index;
  // waypoint_count
  output->waypoint_count = input->waypoint_count;
  // waypoint_state
  if (!rosidl_runtime_c__String__copy(
      &(input->waypoint_state), &(output->waypoint_state)))
  {
    return false;
  }
  // budget_used_s
  output->budget_used_s = input->budget_used_s;
  // tries
  output->tries = input->tries;
  // remaining_m
  output->remaining_m = input->remaining_m;
  return true;
}

go2_msgs__msg__TaskStatus *
go2_msgs__msg__TaskStatus__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__TaskStatus * msg = (go2_msgs__msg__TaskStatus *)allocator.allocate(sizeof(go2_msgs__msg__TaskStatus), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(go2_msgs__msg__TaskStatus));
  bool success = go2_msgs__msg__TaskStatus__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
go2_msgs__msg__TaskStatus__destroy(go2_msgs__msg__TaskStatus * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    go2_msgs__msg__TaskStatus__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
go2_msgs__msg__TaskStatus__Sequence__init(go2_msgs__msg__TaskStatus__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__TaskStatus * data = NULL;

  if (size) {
    data = (go2_msgs__msg__TaskStatus *)allocator.zero_allocate(size, sizeof(go2_msgs__msg__TaskStatus), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = go2_msgs__msg__TaskStatus__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        go2_msgs__msg__TaskStatus__fini(&data[i - 1]);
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
go2_msgs__msg__TaskStatus__Sequence__fini(go2_msgs__msg__TaskStatus__Sequence * array)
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
      go2_msgs__msg__TaskStatus__fini(&array->data[i]);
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

go2_msgs__msg__TaskStatus__Sequence *
go2_msgs__msg__TaskStatus__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__TaskStatus__Sequence * array = (go2_msgs__msg__TaskStatus__Sequence *)allocator.allocate(sizeof(go2_msgs__msg__TaskStatus__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = go2_msgs__msg__TaskStatus__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
go2_msgs__msg__TaskStatus__Sequence__destroy(go2_msgs__msg__TaskStatus__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    go2_msgs__msg__TaskStatus__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
go2_msgs__msg__TaskStatus__Sequence__are_equal(const go2_msgs__msg__TaskStatus__Sequence * lhs, const go2_msgs__msg__TaskStatus__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!go2_msgs__msg__TaskStatus__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
go2_msgs__msg__TaskStatus__Sequence__copy(
  const go2_msgs__msg__TaskStatus__Sequence * input,
  go2_msgs__msg__TaskStatus__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(go2_msgs__msg__TaskStatus);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    go2_msgs__msg__TaskStatus * data =
      (go2_msgs__msg__TaskStatus *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!go2_msgs__msg__TaskStatus__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          go2_msgs__msg__TaskStatus__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!go2_msgs__msg__TaskStatus__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
