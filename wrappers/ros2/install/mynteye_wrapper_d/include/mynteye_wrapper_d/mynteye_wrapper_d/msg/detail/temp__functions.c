// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from mynteye_wrapper_d:msg/Temp.idl
// generated code does not contain a copyright notice
#include "mynteye_wrapper_d/msg/detail/temp__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"

bool
mynteye_wrapper_d__msg__Temp__init(mynteye_wrapper_d__msg__Temp * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    mynteye_wrapper_d__msg__Temp__fini(msg);
    return false;
  }
  // data
  return true;
}

void
mynteye_wrapper_d__msg__Temp__fini(mynteye_wrapper_d__msg__Temp * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // data
}

bool
mynteye_wrapper_d__msg__Temp__are_equal(const mynteye_wrapper_d__msg__Temp * lhs, const mynteye_wrapper_d__msg__Temp * rhs)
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
  // data
  if (lhs->data != rhs->data) {
    return false;
  }
  return true;
}

bool
mynteye_wrapper_d__msg__Temp__copy(
  const mynteye_wrapper_d__msg__Temp * input,
  mynteye_wrapper_d__msg__Temp * output)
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
  // data
  output->data = input->data;
  return true;
}

mynteye_wrapper_d__msg__Temp *
mynteye_wrapper_d__msg__Temp__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mynteye_wrapper_d__msg__Temp * msg = (mynteye_wrapper_d__msg__Temp *)allocator.allocate(sizeof(mynteye_wrapper_d__msg__Temp), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(mynteye_wrapper_d__msg__Temp));
  bool success = mynteye_wrapper_d__msg__Temp__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
mynteye_wrapper_d__msg__Temp__destroy(mynteye_wrapper_d__msg__Temp * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    mynteye_wrapper_d__msg__Temp__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
mynteye_wrapper_d__msg__Temp__Sequence__init(mynteye_wrapper_d__msg__Temp__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mynteye_wrapper_d__msg__Temp * data = NULL;

  if (size) {
    data = (mynteye_wrapper_d__msg__Temp *)allocator.zero_allocate(size, sizeof(mynteye_wrapper_d__msg__Temp), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = mynteye_wrapper_d__msg__Temp__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        mynteye_wrapper_d__msg__Temp__fini(&data[i - 1]);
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
mynteye_wrapper_d__msg__Temp__Sequence__fini(mynteye_wrapper_d__msg__Temp__Sequence * array)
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
      mynteye_wrapper_d__msg__Temp__fini(&array->data[i]);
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

mynteye_wrapper_d__msg__Temp__Sequence *
mynteye_wrapper_d__msg__Temp__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mynteye_wrapper_d__msg__Temp__Sequence * array = (mynteye_wrapper_d__msg__Temp__Sequence *)allocator.allocate(sizeof(mynteye_wrapper_d__msg__Temp__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = mynteye_wrapper_d__msg__Temp__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
mynteye_wrapper_d__msg__Temp__Sequence__destroy(mynteye_wrapper_d__msg__Temp__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    mynteye_wrapper_d__msg__Temp__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
mynteye_wrapper_d__msg__Temp__Sequence__are_equal(const mynteye_wrapper_d__msg__Temp__Sequence * lhs, const mynteye_wrapper_d__msg__Temp__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!mynteye_wrapper_d__msg__Temp__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
mynteye_wrapper_d__msg__Temp__Sequence__copy(
  const mynteye_wrapper_d__msg__Temp__Sequence * input,
  mynteye_wrapper_d__msg__Temp__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(mynteye_wrapper_d__msg__Temp);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    mynteye_wrapper_d__msg__Temp * data =
      (mynteye_wrapper_d__msg__Temp *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!mynteye_wrapper_d__msg__Temp__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          mynteye_wrapper_d__msg__Temp__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!mynteye_wrapper_d__msg__Temp__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
