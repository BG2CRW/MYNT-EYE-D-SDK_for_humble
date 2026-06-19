// generated from rosidl_typesupport_cpp/resource/idl__type_support.cpp.em
// with input from mynteye_wrapper_d:msg/Temp.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "mynteye_wrapper_d/msg/detail/temp__struct.hpp"
#include "rosidl_typesupport_cpp/identifier.hpp"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
#include "rosidl_typesupport_cpp/visibility_control.h"
#include "rosidl_typesupport_interface/macros.h"

namespace mynteye_wrapper_d
{

namespace msg
{

namespace rosidl_typesupport_cpp
{

typedef struct _Temp_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _Temp_type_support_ids_t;

static const _Temp_type_support_ids_t _Temp_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _Temp_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _Temp_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _Temp_type_support_symbol_names_t _Temp_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, mynteye_wrapper_d, msg, Temp)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, mynteye_wrapper_d, msg, Temp)),
  }
};

typedef struct _Temp_type_support_data_t
{
  void * data[2];
} _Temp_type_support_data_t;

static _Temp_type_support_data_t _Temp_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _Temp_message_typesupport_map = {
  2,
  "mynteye_wrapper_d",
  &_Temp_message_typesupport_ids.typesupport_identifier[0],
  &_Temp_message_typesupport_symbol_names.symbol_name[0],
  &_Temp_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t Temp_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_Temp_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace msg

}  // namespace mynteye_wrapper_d

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<mynteye_wrapper_d::msg::Temp>()
{
  return &::mynteye_wrapper_d::msg::rosidl_typesupport_cpp::Temp_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, mynteye_wrapper_d, msg, Temp)() {
  return get_message_type_support_handle<mynteye_wrapper_d::msg::Temp>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp
