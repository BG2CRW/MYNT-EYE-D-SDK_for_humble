// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from mynteye_wrapper_d:srv/GetParams.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__STRUCT_H_
#define MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'IMG_INTRINSICS'.
enum
{
  mynteye_wrapper_d__srv__GetParams_Request__IMG_INTRINSICS = 0ul
};

/// Constant 'IMG_EXTRINSICS_RTOL'.
enum
{
  mynteye_wrapper_d__srv__GetParams_Request__IMG_EXTRINSICS_RTOL = 1ul
};

/// Constant 'IMU_INTRINSICS'.
enum
{
  mynteye_wrapper_d__srv__GetParams_Request__IMU_INTRINSICS = 2ul
};

/// Constant 'IMU_EXTRINSICS'.
enum
{
  mynteye_wrapper_d__srv__GetParams_Request__IMU_EXTRINSICS = 3ul
};

/// Struct defined in srv/GetParams in the package mynteye_wrapper_d.
typedef struct mynteye_wrapper_d__srv__GetParams_Request
{
  uint32_t key;
} mynteye_wrapper_d__srv__GetParams_Request;

// Struct for a sequence of mynteye_wrapper_d__srv__GetParams_Request.
typedef struct mynteye_wrapper_d__srv__GetParams_Request__Sequence
{
  mynteye_wrapper_d__srv__GetParams_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} mynteye_wrapper_d__srv__GetParams_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'value'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/GetParams in the package mynteye_wrapper_d.
typedef struct mynteye_wrapper_d__srv__GetParams_Response
{
  rosidl_runtime_c__String value;
} mynteye_wrapper_d__srv__GetParams_Response;

// Struct for a sequence of mynteye_wrapper_d__srv__GetParams_Response.
typedef struct mynteye_wrapper_d__srv__GetParams_Response__Sequence
{
  mynteye_wrapper_d__srv__GetParams_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} mynteye_wrapper_d__srv__GetParams_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__STRUCT_H_
