// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from mynteye_wrapper_d:msg/Temp.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "mynteye_wrapper_d/msg/detail/temp__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace mynteye_wrapper_d
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void Temp_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) mynteye_wrapper_d::msg::Temp(_init);
}

void Temp_fini_function(void * message_memory)
{
  auto typed_message = static_cast<mynteye_wrapper_d::msg::Temp *>(message_memory);
  typed_message->~Temp();
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember Temp_message_member_array[2] = {
  {
    "header",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<std_msgs::msg::Header>(),  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mynteye_wrapper_d::msg::Temp, header),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "data",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mynteye_wrapper_d::msg::Temp, data),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers Temp_message_members = {
  "mynteye_wrapper_d::msg",  // message namespace
  "Temp",  // message name
  2,  // number of fields
  sizeof(mynteye_wrapper_d::msg::Temp),
  Temp_message_member_array,  // message members
  Temp_init_function,  // function to initialize message memory (memory has to be allocated)
  Temp_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t Temp_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &Temp_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace mynteye_wrapper_d


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<mynteye_wrapper_d::msg::Temp>()
{
  return &::mynteye_wrapper_d::msg::rosidl_typesupport_introspection_cpp::Temp_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, mynteye_wrapper_d, msg, Temp)() {
  return &::mynteye_wrapper_d::msg::rosidl_typesupport_introspection_cpp::Temp_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
