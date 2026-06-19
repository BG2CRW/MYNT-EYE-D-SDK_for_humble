// generated from rosidl_typesupport_cpp/resource/idl__type_support.cpp.em
// with input from mynteye_wrapper_d:srv/GetParams.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "mynteye_wrapper_d/srv/detail/get_params__struct.hpp"
#include "rosidl_typesupport_cpp/identifier.hpp"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
#include "rosidl_typesupport_cpp/visibility_control.h"
#include "rosidl_typesupport_interface/macros.h"

namespace mynteye_wrapper_d
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _GetParams_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _GetParams_Request_type_support_ids_t;

static const _GetParams_Request_type_support_ids_t _GetParams_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _GetParams_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _GetParams_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _GetParams_Request_type_support_symbol_names_t _GetParams_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, mynteye_wrapper_d, srv, GetParams_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, mynteye_wrapper_d, srv, GetParams_Request)),
  }
};

typedef struct _GetParams_Request_type_support_data_t
{
  void * data[2];
} _GetParams_Request_type_support_data_t;

static _GetParams_Request_type_support_data_t _GetParams_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _GetParams_Request_message_typesupport_map = {
  2,
  "mynteye_wrapper_d",
  &_GetParams_Request_message_typesupport_ids.typesupport_identifier[0],
  &_GetParams_Request_message_typesupport_symbol_names.symbol_name[0],
  &_GetParams_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t GetParams_Request_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_GetParams_Request_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace mynteye_wrapper_d

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<mynteye_wrapper_d::srv::GetParams_Request>()
{
  return &::mynteye_wrapper_d::srv::rosidl_typesupport_cpp::GetParams_Request_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, mynteye_wrapper_d, srv, GetParams_Request)() {
  return get_message_type_support_handle<mynteye_wrapper_d::srv::GetParams_Request>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "mynteye_wrapper_d/srv/detail/get_params__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_cpp/message_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace mynteye_wrapper_d
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _GetParams_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _GetParams_Response_type_support_ids_t;

static const _GetParams_Response_type_support_ids_t _GetParams_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _GetParams_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _GetParams_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _GetParams_Response_type_support_symbol_names_t _GetParams_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, mynteye_wrapper_d, srv, GetParams_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, mynteye_wrapper_d, srv, GetParams_Response)),
  }
};

typedef struct _GetParams_Response_type_support_data_t
{
  void * data[2];
} _GetParams_Response_type_support_data_t;

static _GetParams_Response_type_support_data_t _GetParams_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _GetParams_Response_message_typesupport_map = {
  2,
  "mynteye_wrapper_d",
  &_GetParams_Response_message_typesupport_ids.typesupport_identifier[0],
  &_GetParams_Response_message_typesupport_symbol_names.symbol_name[0],
  &_GetParams_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t GetParams_Response_message_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_GetParams_Response_message_typesupport_map),
  ::rosidl_typesupport_cpp::get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace mynteye_wrapper_d

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<mynteye_wrapper_d::srv::GetParams_Response>()
{
  return &::mynteye_wrapper_d::srv::rosidl_typesupport_cpp::GetParams_Response_message_type_support_handle;
}

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_cpp, mynteye_wrapper_d, srv, GetParams_Response)() {
  return get_message_type_support_handle<mynteye_wrapper_d::srv::GetParams_Response>();
}

#ifdef __cplusplus
}
#endif
}  // namespace rosidl_typesupport_cpp

// already included above
// #include "cstddef"
#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "mynteye_wrapper_d/srv/detail/get_params__struct.hpp"
// already included above
// #include "rosidl_typesupport_cpp/identifier.hpp"
#include "rosidl_typesupport_cpp/service_type_support.hpp"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_cpp/service_type_support_dispatch.hpp"
// already included above
// #include "rosidl_typesupport_cpp/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace mynteye_wrapper_d
{

namespace srv
{

namespace rosidl_typesupport_cpp
{

typedef struct _GetParams_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _GetParams_type_support_ids_t;

static const _GetParams_type_support_ids_t _GetParams_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_cpp",  // ::rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
    "rosidl_typesupport_introspection_cpp",  // ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  }
};

typedef struct _GetParams_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _GetParams_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _GetParams_type_support_symbol_names_t _GetParams_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, mynteye_wrapper_d, srv, GetParams)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, mynteye_wrapper_d, srv, GetParams)),
  }
};

typedef struct _GetParams_type_support_data_t
{
  void * data[2];
} _GetParams_type_support_data_t;

static _GetParams_type_support_data_t _GetParams_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _GetParams_service_typesupport_map = {
  2,
  "mynteye_wrapper_d",
  &_GetParams_service_typesupport_ids.typesupport_identifier[0],
  &_GetParams_service_typesupport_symbol_names.symbol_name[0],
  &_GetParams_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t GetParams_service_type_support_handle = {
  ::rosidl_typesupport_cpp::typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_GetParams_service_typesupport_map),
  ::rosidl_typesupport_cpp::get_service_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_cpp

}  // namespace srv

}  // namespace mynteye_wrapper_d

namespace rosidl_typesupport_cpp
{

template<>
ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
get_service_type_support_handle<mynteye_wrapper_d::srv::GetParams>()
{
  return &::mynteye_wrapper_d::srv::rosidl_typesupport_cpp::GetParams_service_type_support_handle;
}

}  // namespace rosidl_typesupport_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_CPP_PUBLIC
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_cpp, mynteye_wrapper_d, srv, GetParams)() {
  return ::rosidl_typesupport_cpp::get_service_type_support_handle<mynteye_wrapper_d::srv::GetParams>();
}

#ifdef __cplusplus
}
#endif
