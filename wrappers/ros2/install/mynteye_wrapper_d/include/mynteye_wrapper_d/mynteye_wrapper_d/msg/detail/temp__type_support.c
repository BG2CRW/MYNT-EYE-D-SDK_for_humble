// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from mynteye_wrapper_d:msg/Temp.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "mynteye_wrapper_d/msg/detail/temp__rosidl_typesupport_introspection_c.h"
#include "mynteye_wrapper_d/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "mynteye_wrapper_d/msg/detail/temp__functions.h"
#include "mynteye_wrapper_d/msg/detail/temp__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  mynteye_wrapper_d__msg__Temp__init(message_memory);
}

void mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_fini_function(void * message_memory)
{
  mynteye_wrapper_d__msg__Temp__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_message_member_array[2] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mynteye_wrapper_d__msg__Temp, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "data",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(mynteye_wrapper_d__msg__Temp, data),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_message_members = {
  "mynteye_wrapper_d__msg",  // message namespace
  "Temp",  // message name
  2,  // number of fields
  sizeof(mynteye_wrapper_d__msg__Temp),
  mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_message_member_array,  // message members
  mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_init_function,  // function to initialize message memory (memory has to be allocated)
  mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_message_type_support_handle = {
  0,
  &mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_mynteye_wrapper_d
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, mynteye_wrapper_d, msg, Temp)() {
  mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  if (!mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_message_type_support_handle.typesupport_identifier) {
    mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &mynteye_wrapper_d__msg__Temp__rosidl_typesupport_introspection_c__Temp_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
