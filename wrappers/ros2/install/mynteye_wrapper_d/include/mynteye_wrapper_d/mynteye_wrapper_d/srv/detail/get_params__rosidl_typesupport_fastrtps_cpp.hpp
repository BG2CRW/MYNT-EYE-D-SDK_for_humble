// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__rosidl_typesupport_fastrtps_cpp.hpp.em
// with input from mynteye_wrapper_d:srv/GetParams.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "mynteye_wrapper_d/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"
#include "mynteye_wrapper_d/srv/detail/get_params__struct.hpp"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

#include "fastcdr/Cdr.h"

namespace mynteye_wrapper_d
{

namespace srv
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
cdr_serialize(
  const mynteye_wrapper_d::srv::GetParams_Request & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  mynteye_wrapper_d::srv::GetParams_Request & ros_message);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
get_serialized_size(
  const mynteye_wrapper_d::srv::GetParams_Request & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
max_serialized_size_GetParams_Request(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace srv

}  // namespace mynteye_wrapper_d

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, mynteye_wrapper_d, srv, GetParams_Request)();

#ifdef __cplusplus
}
#endif

// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"
// already included above
// #include "mynteye_wrapper_d/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"
// already included above
// #include "mynteye_wrapper_d/srv/detail/get_params__struct.hpp"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

// already included above
// #include "fastcdr/Cdr.h"

namespace mynteye_wrapper_d
{

namespace srv
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
cdr_serialize(
  const mynteye_wrapper_d::srv::GetParams_Response & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  mynteye_wrapper_d::srv::GetParams_Response & ros_message);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
get_serialized_size(
  const mynteye_wrapper_d::srv::GetParams_Response & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
max_serialized_size_GetParams_Response(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace srv

}  // namespace mynteye_wrapper_d

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, mynteye_wrapper_d, srv, GetParams_Response)();

#ifdef __cplusplus
}
#endif

#include "rmw/types.h"
#include "rosidl_typesupport_cpp/service_type_support.hpp"
// already included above
// #include "rosidl_typesupport_interface/macros.h"
// already included above
// #include "mynteye_wrapper_d/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
const rosidl_service_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, mynteye_wrapper_d, srv, GetParams)();

#ifdef __cplusplus
}
#endif

#endif  // MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
