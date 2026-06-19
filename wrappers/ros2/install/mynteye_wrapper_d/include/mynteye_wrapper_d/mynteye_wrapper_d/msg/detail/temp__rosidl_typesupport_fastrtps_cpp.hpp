// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__rosidl_typesupport_fastrtps_cpp.hpp.em
// with input from mynteye_wrapper_d:msg/Temp.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
#define MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_

#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_interface/macros.h"
#include "mynteye_wrapper_d/msg/rosidl_typesupport_fastrtps_cpp__visibility_control.h"
#include "mynteye_wrapper_d/msg/detail/temp__struct.hpp"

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

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
cdr_serialize(
  const mynteye_wrapper_d::msg::Temp & ros_message,
  eprosima::fastcdr::Cdr & cdr);

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  mynteye_wrapper_d::msg::Temp & ros_message);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
get_serialized_size(
  const mynteye_wrapper_d::msg::Temp & ros_message,
  size_t current_alignment);

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
max_serialized_size_Temp(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace mynteye_wrapper_d

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_mynteye_wrapper_d
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, mynteye_wrapper_d, msg, Temp)();

#ifdef __cplusplus
}
#endif

#endif  // MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__ROSIDL_TYPESUPPORT_FASTRTPS_CPP_HPP_
