// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from mynteye_wrapper_d:srv/GetParams.idl
// generated code does not contain a copyright notice
#include "mynteye_wrapper_d/srv/detail/get_params__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"

bool
mynteye_wrapper_d__srv__GetParams_Request__init(mynteye_wrapper_d__srv__GetParams_Request * msg)
{
  if (!msg) {
    return false;
  }
  // key
  return true;
}

void
mynteye_wrapper_d__srv__GetParams_Request__fini(mynteye_wrapper_d__srv__GetParams_Request * msg)
{
  if (!msg) {
    return;
  }
  // key
}

bool
mynteye_wrapper_d__srv__GetParams_Request__are_equal(const mynteye_wrapper_d__srv__GetParams_Request * lhs, const mynteye_wrapper_d__srv__GetParams_Request * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // key
  if (lhs->key != rhs->key) {
    return false;
  }
  return true;
}

bool
mynteye_wrapper_d__srv__GetParams_Request__copy(
  const mynteye_wrapper_d__srv__GetParams_Request * input,
  mynteye_wrapper_d__srv__GetParams_Request * output)
{
  if (!input || !output) {
    return false;
  }
  // key
  output->key = input->key;
  return true;
}

mynteye_wrapper_d__srv__GetParams_Request *
mynteye_wrapper_d__srv__GetParams_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mynteye_wrapper_d__srv__GetParams_Request * msg = (mynteye_wrapper_d__srv__GetParams_Request *)allocator.allocate(sizeof(mynteye_wrapper_d__srv__GetParams_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(mynteye_wrapper_d__srv__GetParams_Request));
  bool success = mynteye_wrapper_d__srv__GetParams_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
mynteye_wrapper_d__srv__GetParams_Request__destroy(mynteye_wrapper_d__srv__GetParams_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    mynteye_wrapper_d__srv__GetParams_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
mynteye_wrapper_d__srv__GetParams_Request__Sequence__init(mynteye_wrapper_d__srv__GetParams_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mynteye_wrapper_d__srv__GetParams_Request * data = NULL;

  if (size) {
    data = (mynteye_wrapper_d__srv__GetParams_Request *)allocator.zero_allocate(size, sizeof(mynteye_wrapper_d__srv__GetParams_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = mynteye_wrapper_d__srv__GetParams_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        mynteye_wrapper_d__srv__GetParams_Request__fini(&data[i - 1]);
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
mynteye_wrapper_d__srv__GetParams_Request__Sequence__fini(mynteye_wrapper_d__srv__GetParams_Request__Sequence * array)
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
      mynteye_wrapper_d__srv__GetParams_Request__fini(&array->data[i]);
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

mynteye_wrapper_d__srv__GetParams_Request__Sequence *
mynteye_wrapper_d__srv__GetParams_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mynteye_wrapper_d__srv__GetParams_Request__Sequence * array = (mynteye_wrapper_d__srv__GetParams_Request__Sequence *)allocator.allocate(sizeof(mynteye_wrapper_d__srv__GetParams_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = mynteye_wrapper_d__srv__GetParams_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
mynteye_wrapper_d__srv__GetParams_Request__Sequence__destroy(mynteye_wrapper_d__srv__GetParams_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    mynteye_wrapper_d__srv__GetParams_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
mynteye_wrapper_d__srv__GetParams_Request__Sequence__are_equal(const mynteye_wrapper_d__srv__GetParams_Request__Sequence * lhs, const mynteye_wrapper_d__srv__GetParams_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!mynteye_wrapper_d__srv__GetParams_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
mynteye_wrapper_d__srv__GetParams_Request__Sequence__copy(
  const mynteye_wrapper_d__srv__GetParams_Request__Sequence * input,
  mynteye_wrapper_d__srv__GetParams_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(mynteye_wrapper_d__srv__GetParams_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    mynteye_wrapper_d__srv__GetParams_Request * data =
      (mynteye_wrapper_d__srv__GetParams_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!mynteye_wrapper_d__srv__GetParams_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          mynteye_wrapper_d__srv__GetParams_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!mynteye_wrapper_d__srv__GetParams_Request__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `value`
#include "rosidl_runtime_c/string_functions.h"

bool
mynteye_wrapper_d__srv__GetParams_Response__init(mynteye_wrapper_d__srv__GetParams_Response * msg)
{
  if (!msg) {
    return false;
  }
  // value
  if (!rosidl_runtime_c__String__init(&msg->value)) {
    mynteye_wrapper_d__srv__GetParams_Response__fini(msg);
    return false;
  }
  return true;
}

void
mynteye_wrapper_d__srv__GetParams_Response__fini(mynteye_wrapper_d__srv__GetParams_Response * msg)
{
  if (!msg) {
    return;
  }
  // value
  rosidl_runtime_c__String__fini(&msg->value);
}

bool
mynteye_wrapper_d__srv__GetParams_Response__are_equal(const mynteye_wrapper_d__srv__GetParams_Response * lhs, const mynteye_wrapper_d__srv__GetParams_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // value
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->value), &(rhs->value)))
  {
    return false;
  }
  return true;
}

bool
mynteye_wrapper_d__srv__GetParams_Response__copy(
  const mynteye_wrapper_d__srv__GetParams_Response * input,
  mynteye_wrapper_d__srv__GetParams_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // value
  if (!rosidl_runtime_c__String__copy(
      &(input->value), &(output->value)))
  {
    return false;
  }
  return true;
}

mynteye_wrapper_d__srv__GetParams_Response *
mynteye_wrapper_d__srv__GetParams_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mynteye_wrapper_d__srv__GetParams_Response * msg = (mynteye_wrapper_d__srv__GetParams_Response *)allocator.allocate(sizeof(mynteye_wrapper_d__srv__GetParams_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(mynteye_wrapper_d__srv__GetParams_Response));
  bool success = mynteye_wrapper_d__srv__GetParams_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
mynteye_wrapper_d__srv__GetParams_Response__destroy(mynteye_wrapper_d__srv__GetParams_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    mynteye_wrapper_d__srv__GetParams_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
mynteye_wrapper_d__srv__GetParams_Response__Sequence__init(mynteye_wrapper_d__srv__GetParams_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mynteye_wrapper_d__srv__GetParams_Response * data = NULL;

  if (size) {
    data = (mynteye_wrapper_d__srv__GetParams_Response *)allocator.zero_allocate(size, sizeof(mynteye_wrapper_d__srv__GetParams_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = mynteye_wrapper_d__srv__GetParams_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        mynteye_wrapper_d__srv__GetParams_Response__fini(&data[i - 1]);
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
mynteye_wrapper_d__srv__GetParams_Response__Sequence__fini(mynteye_wrapper_d__srv__GetParams_Response__Sequence * array)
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
      mynteye_wrapper_d__srv__GetParams_Response__fini(&array->data[i]);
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

mynteye_wrapper_d__srv__GetParams_Response__Sequence *
mynteye_wrapper_d__srv__GetParams_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  mynteye_wrapper_d__srv__GetParams_Response__Sequence * array = (mynteye_wrapper_d__srv__GetParams_Response__Sequence *)allocator.allocate(sizeof(mynteye_wrapper_d__srv__GetParams_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = mynteye_wrapper_d__srv__GetParams_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
mynteye_wrapper_d__srv__GetParams_Response__Sequence__destroy(mynteye_wrapper_d__srv__GetParams_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    mynteye_wrapper_d__srv__GetParams_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
mynteye_wrapper_d__srv__GetParams_Response__Sequence__are_equal(const mynteye_wrapper_d__srv__GetParams_Response__Sequence * lhs, const mynteye_wrapper_d__srv__GetParams_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!mynteye_wrapper_d__srv__GetParams_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
mynteye_wrapper_d__srv__GetParams_Response__Sequence__copy(
  const mynteye_wrapper_d__srv__GetParams_Response__Sequence * input,
  mynteye_wrapper_d__srv__GetParams_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(mynteye_wrapper_d__srv__GetParams_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    mynteye_wrapper_d__srv__GetParams_Response * data =
      (mynteye_wrapper_d__srv__GetParams_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!mynteye_wrapper_d__srv__GetParams_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          mynteye_wrapper_d__srv__GetParams_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!mynteye_wrapper_d__srv__GetParams_Response__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
