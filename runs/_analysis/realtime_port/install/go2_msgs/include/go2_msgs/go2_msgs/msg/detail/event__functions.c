// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from go2_msgs:msg/Event.idl
// generated code does not contain a copyright notice
#include "go2_msgs/msg/detail/event__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `layer`
// Member `name`
#include "rosidl_runtime_c/string_functions.h"
// Member `fields`
#include "diagnostic_msgs/msg/detail/key_value__functions.h"

bool
go2_msgs__msg__Event__init(go2_msgs__msg__Event * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    go2_msgs__msg__Event__fini(msg);
    return false;
  }
  // layer
  if (!rosidl_runtime_c__String__init(&msg->layer)) {
    go2_msgs__msg__Event__fini(msg);
    return false;
  }
  // name
  if (!rosidl_runtime_c__String__init(&msg->name)) {
    go2_msgs__msg__Event__fini(msg);
    return false;
  }
  // fields
  if (!diagnostic_msgs__msg__KeyValue__Sequence__init(&msg->fields, 0)) {
    go2_msgs__msg__Event__fini(msg);
    return false;
  }
  return true;
}

void
go2_msgs__msg__Event__fini(go2_msgs__msg__Event * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // layer
  rosidl_runtime_c__String__fini(&msg->layer);
  // name
  rosidl_runtime_c__String__fini(&msg->name);
  // fields
  diagnostic_msgs__msg__KeyValue__Sequence__fini(&msg->fields);
}

bool
go2_msgs__msg__Event__are_equal(const go2_msgs__msg__Event * lhs, const go2_msgs__msg__Event * rhs)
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
  // layer
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->layer), &(rhs->layer)))
  {
    return false;
  }
  // name
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->name), &(rhs->name)))
  {
    return false;
  }
  // fields
  if (!diagnostic_msgs__msg__KeyValue__Sequence__are_equal(
      &(lhs->fields), &(rhs->fields)))
  {
    return false;
  }
  return true;
}

bool
go2_msgs__msg__Event__copy(
  const go2_msgs__msg__Event * input,
  go2_msgs__msg__Event * output)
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
  // layer
  if (!rosidl_runtime_c__String__copy(
      &(input->layer), &(output->layer)))
  {
    return false;
  }
  // name
  if (!rosidl_runtime_c__String__copy(
      &(input->name), &(output->name)))
  {
    return false;
  }
  // fields
  if (!diagnostic_msgs__msg__KeyValue__Sequence__copy(
      &(input->fields), &(output->fields)))
  {
    return false;
  }
  return true;
}

go2_msgs__msg__Event *
go2_msgs__msg__Event__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__Event * msg = (go2_msgs__msg__Event *)allocator.allocate(sizeof(go2_msgs__msg__Event), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(go2_msgs__msg__Event));
  bool success = go2_msgs__msg__Event__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
go2_msgs__msg__Event__destroy(go2_msgs__msg__Event * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    go2_msgs__msg__Event__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
go2_msgs__msg__Event__Sequence__init(go2_msgs__msg__Event__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__Event * data = NULL;

  if (size) {
    data = (go2_msgs__msg__Event *)allocator.zero_allocate(size, sizeof(go2_msgs__msg__Event), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = go2_msgs__msg__Event__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        go2_msgs__msg__Event__fini(&data[i - 1]);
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
go2_msgs__msg__Event__Sequence__fini(go2_msgs__msg__Event__Sequence * array)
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
      go2_msgs__msg__Event__fini(&array->data[i]);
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

go2_msgs__msg__Event__Sequence *
go2_msgs__msg__Event__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  go2_msgs__msg__Event__Sequence * array = (go2_msgs__msg__Event__Sequence *)allocator.allocate(sizeof(go2_msgs__msg__Event__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = go2_msgs__msg__Event__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
go2_msgs__msg__Event__Sequence__destroy(go2_msgs__msg__Event__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    go2_msgs__msg__Event__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
go2_msgs__msg__Event__Sequence__are_equal(const go2_msgs__msg__Event__Sequence * lhs, const go2_msgs__msg__Event__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!go2_msgs__msg__Event__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
go2_msgs__msg__Event__Sequence__copy(
  const go2_msgs__msg__Event__Sequence * input,
  go2_msgs__msg__Event__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(go2_msgs__msg__Event);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    go2_msgs__msg__Event * data =
      (go2_msgs__msg__Event *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!go2_msgs__msg__Event__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          go2_msgs__msg__Event__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!go2_msgs__msg__Event__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
