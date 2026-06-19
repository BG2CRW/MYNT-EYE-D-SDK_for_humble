// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from mynteye_wrapper_d:msg/Temp.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__STRUCT_H_
#define MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__STRUCT_H_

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

/// Struct defined in msg/Temp in the package mynteye_wrapper_d.
typedef struct mynteye_wrapper_d__msg__Temp
{
  std_msgs__msg__Header header;
  float data;
} mynteye_wrapper_d__msg__Temp;

// Struct for a sequence of mynteye_wrapper_d__msg__Temp.
typedef struct mynteye_wrapper_d__msg__Temp__Sequence
{
  mynteye_wrapper_d__msg__Temp * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} mynteye_wrapper_d__msg__Temp__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__STRUCT_H_
