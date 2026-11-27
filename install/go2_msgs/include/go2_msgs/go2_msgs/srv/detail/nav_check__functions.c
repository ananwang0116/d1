// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from go2_msgs:srv/NavCheck.idl
// generated code does not contain a copyright notice
#include "go2_msgs/srv/detail/nav_check__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"

// Include directives for member types
// Member `x`
// Member `y`
// Member `radius_m`
// Member `path_off`
// Member `path_x`
// Member `path_y`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

bool
go2_msgs__srv__NavCheck_Request__init(go2_msgs__srv__NavCheck_Request * msg)
{
  if (!msg) {
    return false;
  }
  // x
  if (!rosidl_runtime_c__double__Sequence__init(&msg->x, 0)) {
    go2_msgs__srv__NavCheck_Request__fini(msg);
    return false;
  }
  // y
  if (!rosidl_runtime_c__double__Sequence__init(&msg->y, 0)) {
    go2_msgs__srv__NavCheck_Request__fini(msg);
    return false;
  }
  // radius_m
  if (!rosidl_runtime_c__double__Sequence__init(&msg->radius_m, 0)) {
    go2_msgs__srv__NavCheck_Request__fini(msg);
    return false;
  }
  // path_off
  if (!rosidl_runtime_c__uint32__Sequence__init(&msg->path_off, 0)) {
    go2_msgs__srv__NavCheck_Request__fini(msg);
    return false;
  }
  // path_x
  if (!rosidl_runtime_c__double__Sequence__init(&msg->path_x, 0)) {
    go2_msgs__srv__NavCheck_Request__fini(msg);
    return false;
  }
  // path_y
  if (!rosidl_runtime_c__double__Sequence__init(&msg->path_y, 0)) {
    go2_msgs__srv__NavCheck_Request__fini(msg);
    return false;
  }
  // use_start
  // start_x
  // start_y
  return true;
}

void
go2_msgs__srv__NavCheck_Request__fini(go2_msgs__srv__NavCheck_Request * msg)
{
  if (!msg) {
    return;
  }
  // x
  rosidl_runtime_c__double__Sequence__fini(&msg->x);
  // y
  rosidl_runtime_c__double__Sequence__fini(&msg->y);
  // radius_m
  rosidl_runtime_c__double__Sequence__fini(&msg->radius_m);
  // path_off
  rosidl_runtime_c__uint32__Sequence__fini(&msg->path_off);
  // path_x
  rosidl_runtime_c__double__Sequence__fini(&msg->path_x);
  // path_y
  rosidl_runtime_c__double__Sequence__fini(&msg->path_y);
  // use_start
  // start_x
  // start_y
}

bool
go2_msgs__srv__NavCheck_Request__are_equal(const go2_msgs__srv__NavCheck_Request * lhs, const go2_msgs__srv__NavCheck_Request * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // x
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->x), &(rhs->x)))
  {
    return false;
  }
  // y
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->y), &(rhs->y)))
  {
    return false;
  }
  // radius_m
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->radius_m), &(rhs->radius_m)))
  {
    return false;
  }
  // path_off
  if (!rosidl_runtime_c__uint32__Sequence__are_equal(
      &(lhs->path_off), &(rhs->path_off)))
  {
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
  // use_start
  if (lhs->use_start != rhs->use_start) {
    return false;
  }
  // start_x
  if (lhs->start_x != rhs->start_x) {
    return false;
  }
  // start_y
  if (lhs->start_y != rhs->start_y) {
    return false;
  }
  return true;
}

bool
go2_msgs__srv__NavCheck_Request__copy(
  const go2_msgs__srv__NavCheck_Request * input,
  go2_msgs__srv__NavCheck_Request * output)
{
  if (!input || !output) {
    return false;
  }
  // x
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->x), &(output->x)))
  {
    return false;
  }
  // y
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->y), &(output->y)))
  {
    return false;
  }
  // radius_m
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->radius_m), &(output->radius_m)))
  {
    return false;
  }
  // path_off
  if (!rosidl_runtime_c__uint32__Sequence__copy(
      &(input->path_off), &(output->path_off)))
  {
    return false;
  }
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
  // use_start
  output->use_start = input->use_start;
  // start_x
  output->start_x = input->start_x;
  // start_y
  output->start_y = input->start_y;
  return true;
}

go2_msgs__srv__NavCheck_Request *
go2_msgs__srv__NavCheck_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__srv__NavCheck_Request * msg = (go2_msgs__srv__NavCheck_Request *)allocator.allocate(sizeof(go2_msgs__srv__NavCheck_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(go2_msgs__srv__NavCheck_Request));
  bool success = go2_msgs__srv__NavCheck_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
go2_msgs__srv__NavCheck_Request__destroy(go2_msgs__srv__NavCheck_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    go2_msgs__srv__NavCheck_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
go2_msgs__srv__NavCheck_Request__Sequence__init(go2_msgs__srv__NavCheck_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__srv__NavCheck_Request * data = NULL;

  if (size) {
    data = (go2_msgs__srv__NavCheck_Request *)allocator.zero_allocate(size, sizeof(go2_msgs__srv__NavCheck_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = go2_msgs__srv__NavCheck_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        go2_msgs__srv__NavCheck_Request__fini(&data[i - 1]);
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
go2_msgs__srv__NavCheck_Request__Sequence__fini(go2_msgs__srv__NavCheck_Request__Sequence * array)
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
      go2_msgs__srv__NavCheck_Request__fini(&array->data[i]);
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

go2_msgs__srv__NavCheck_Request__Sequence *
go2_msgs__srv__NavCheck_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__srv__NavCheck_Request__Sequence * array = (go2_msgs__srv__NavCheck_Request__Sequence *)allocator.allocate(sizeof(go2_msgs__srv__NavCheck_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = go2_msgs__srv__NavCheck_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
go2_msgs__srv__NavCheck_Request__Sequence__destroy(go2_msgs__srv__NavCheck_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    go2_msgs__srv__NavCheck_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
go2_msgs__srv__NavCheck_Request__Sequence__are_equal(const go2_msgs__srv__NavCheck_Request__Sequence * lhs, const go2_msgs__srv__NavCheck_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!go2_msgs__srv__NavCheck_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
go2_msgs__srv__NavCheck_Request__Sequence__copy(
  const go2_msgs__srv__NavCheck_Request__Sequence * input,
  go2_msgs__srv__NavCheck_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(go2_msgs__srv__NavCheck_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    go2_msgs__srv__NavCheck_Request * data =
      (go2_msgs__srv__NavCheck_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!go2_msgs__srv__NavCheck_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          go2_msgs__srv__NavCheck_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!go2_msgs__srv__NavCheck_Request__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `ok`
// Member `leg_m`
// Member `leg_path_off`
// Member `leg_path_x`
// Member `leg_path_y`
// already included above
// #include "rosidl_runtime_c/primitives_sequence_functions.h"
// Member `reason`
#include "rosidl_runtime_c/string_functions.h"

bool
go2_msgs__srv__NavCheck_Response__init(go2_msgs__srv__NavCheck_Response * msg)
{
  if (!msg) {
    return false;
  }
  // available
  // ok
  if (!rosidl_runtime_c__boolean__Sequence__init(&msg->ok, 0)) {
    go2_msgs__srv__NavCheck_Response__fini(msg);
    return false;
  }
  // reason
  if (!rosidl_runtime_c__String__Sequence__init(&msg->reason, 0)) {
    go2_msgs__srv__NavCheck_Response__fini(msg);
    return false;
  }
  // leg_m
  if (!rosidl_runtime_c__double__Sequence__init(&msg->leg_m, 0)) {
    go2_msgs__srv__NavCheck_Response__fini(msg);
    return false;
  }
  // leg_path_off
  if (!rosidl_runtime_c__uint32__Sequence__init(&msg->leg_path_off, 0)) {
    go2_msgs__srv__NavCheck_Response__fini(msg);
    return false;
  }
  // leg_path_x
  if (!rosidl_runtime_c__double__Sequence__init(&msg->leg_path_x, 0)) {
    go2_msgs__srv__NavCheck_Response__fini(msg);
    return false;
  }
  // leg_path_y
  if (!rosidl_runtime_c__double__Sequence__init(&msg->leg_path_y, 0)) {
    go2_msgs__srv__NavCheck_Response__fini(msg);
    return false;
  }
  return true;
}

void
go2_msgs__srv__NavCheck_Response__fini(go2_msgs__srv__NavCheck_Response * msg)
{
  if (!msg) {
    return;
  }
  // available
  // ok
  rosidl_runtime_c__boolean__Sequence__fini(&msg->ok);
  // reason
  rosidl_runtime_c__String__Sequence__fini(&msg->reason);
  // leg_m
  rosidl_runtime_c__double__Sequence__fini(&msg->leg_m);
  // leg_path_off
  rosidl_runtime_c__uint32__Sequence__fini(&msg->leg_path_off);
  // leg_path_x
  rosidl_runtime_c__double__Sequence__fini(&msg->leg_path_x);
  // leg_path_y
  rosidl_runtime_c__double__Sequence__fini(&msg->leg_path_y);
}

bool
go2_msgs__srv__NavCheck_Response__are_equal(const go2_msgs__srv__NavCheck_Response * lhs, const go2_msgs__srv__NavCheck_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // available
  if (lhs->available != rhs->available) {
    return false;
  }
  // ok
  if (!rosidl_runtime_c__boolean__Sequence__are_equal(
      &(lhs->ok), &(rhs->ok)))
  {
    return false;
  }
  // reason
  if (!rosidl_runtime_c__String__Sequence__are_equal(
      &(lhs->reason), &(rhs->reason)))
  {
    return false;
  }
  // leg_m
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->leg_m), &(rhs->leg_m)))
  {
    return false;
  }
  // leg_path_off
  if (!rosidl_runtime_c__uint32__Sequence__are_equal(
      &(lhs->leg_path_off), &(rhs->leg_path_off)))
  {
    return false;
  }
  // leg_path_x
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->leg_path_x), &(rhs->leg_path_x)))
  {
    return false;
  }
  // leg_path_y
  if (!rosidl_runtime_c__double__Sequence__are_equal(
      &(lhs->leg_path_y), &(rhs->leg_path_y)))
  {
    return false;
  }
  return true;
}

bool
go2_msgs__srv__NavCheck_Response__copy(
  const go2_msgs__srv__NavCheck_Response * input,
  go2_msgs__srv__NavCheck_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // available
  output->available = input->available;
  // ok
  if (!rosidl_runtime_c__boolean__Sequence__copy(
      &(input->ok), &(output->ok)))
  {
    return false;
  }
  // reason
  if (!rosidl_runtime_c__String__Sequence__copy(
      &(input->reason), &(output->reason)))
  {
    return false;
  }
  // leg_m
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->leg_m), &(output->leg_m)))
  {
    return false;
  }
  // leg_path_off
  if (!rosidl_runtime_c__uint32__Sequence__copy(
      &(input->leg_path_off), &(output->leg_path_off)))
  {
    return false;
  }
  // leg_path_x
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->leg_path_x), &(output->leg_path_x)))
  {
    return false;
  }
  // leg_path_y
  if (!rosidl_runtime_c__double__Sequence__copy(
      &(input->leg_path_y), &(output->leg_path_y)))
  {
    return false;
  }
  return true;
}

go2_msgs__srv__NavCheck_Response *
go2_msgs__srv__NavCheck_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__srv__NavCheck_Response * msg = (go2_msgs__srv__NavCheck_Response *)allocator.allocate(sizeof(go2_msgs__srv__NavCheck_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(go2_msgs__srv__NavCheck_Response));
  bool success = go2_msgs__srv__NavCheck_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
go2_msgs__srv__NavCheck_Response__destroy(go2_msgs__srv__NavCheck_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    go2_msgs__srv__NavCheck_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
go2_msgs__srv__NavCheck_Response__Sequence__init(go2_msgs__srv__NavCheck_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__srv__NavCheck_Response * data = NULL;

  if (size) {
    data = (go2_msgs__srv__NavCheck_Response *)allocator.zero_allocate(size, sizeof(go2_msgs__srv__NavCheck_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = go2_msgs__srv__NavCheck_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        go2_msgs__srv__NavCheck_Response__fini(&data[i - 1]);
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
go2_msgs__srv__NavCheck_Response__Sequence__fini(go2_msgs__srv__NavCheck_Response__Sequence * array)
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
      go2_msgs__srv__NavCheck_Response__fini(&array->data[i]);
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

go2_msgs__srv__NavCheck_Response__Sequence *
go2_msgs__srv__NavCheck_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__srv__NavCheck_Response__Sequence * array = (go2_msgs__srv__NavCheck_Response__Sequence *)allocator.allocate(sizeof(go2_msgs__srv__NavCheck_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = go2_msgs__srv__NavCheck_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
go2_msgs__srv__NavCheck_Response__Sequence__destroy(go2_msgs__srv__NavCheck_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    go2_msgs__srv__NavCheck_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
go2_msgs__srv__NavCheck_Response__Sequence__are_equal(const go2_msgs__srv__NavCheck_Response__Sequence * lhs, const go2_msgs__srv__NavCheck_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!go2_msgs__srv__NavCheck_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
go2_msgs__srv__NavCheck_Response__Sequence__copy(
  const go2_msgs__srv__NavCheck_Response__Sequence * input,
  go2_msgs__srv__NavCheck_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(go2_msgs__srv__NavCheck_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    go2_msgs__srv__NavCheck_Response * data =
      (go2_msgs__srv__NavCheck_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!go2_msgs__srv__NavCheck_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          go2_msgs__srv__NavCheck_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!go2_msgs__srv__NavCheck_Response__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
