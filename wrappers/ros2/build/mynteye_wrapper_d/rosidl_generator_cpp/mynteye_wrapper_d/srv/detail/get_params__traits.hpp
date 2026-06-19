// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from mynteye_wrapper_d:srv/GetParams.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__TRAITS_HPP_
#define MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "mynteye_wrapper_d/srv/detail/get_params__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace mynteye_wrapper_d
{

namespace srv
{

inline void to_flow_style_yaml(
  const GetParams_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: key
  {
    out << "key: ";
    rosidl_generator_traits::value_to_yaml(msg.key, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const GetParams_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: key
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "key: ";
    rosidl_generator_traits::value_to_yaml(msg.key, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const GetParams_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace mynteye_wrapper_d

namespace rosidl_generator_traits
{

[[deprecated("use mynteye_wrapper_d::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const mynteye_wrapper_d::srv::GetParams_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  mynteye_wrapper_d::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use mynteye_wrapper_d::srv::to_yaml() instead")]]
inline std::string to_yaml(const mynteye_wrapper_d::srv::GetParams_Request & msg)
{
  return mynteye_wrapper_d::srv::to_yaml(msg);
}

template<>
inline const char * data_type<mynteye_wrapper_d::srv::GetParams_Request>()
{
  return "mynteye_wrapper_d::srv::GetParams_Request";
}

template<>
inline const char * name<mynteye_wrapper_d::srv::GetParams_Request>()
{
  return "mynteye_wrapper_d/srv/GetParams_Request";
}

template<>
struct has_fixed_size<mynteye_wrapper_d::srv::GetParams_Request>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<mynteye_wrapper_d::srv::GetParams_Request>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<mynteye_wrapper_d::srv::GetParams_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace mynteye_wrapper_d
{

namespace srv
{

inline void to_flow_style_yaml(
  const GetParams_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: value
  {
    out << "value: ";
    rosidl_generator_traits::value_to_yaml(msg.value, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const GetParams_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: value
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "value: ";
    rosidl_generator_traits::value_to_yaml(msg.value, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const GetParams_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace mynteye_wrapper_d

namespace rosidl_generator_traits
{

[[deprecated("use mynteye_wrapper_d::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const mynteye_wrapper_d::srv::GetParams_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  mynteye_wrapper_d::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use mynteye_wrapper_d::srv::to_yaml() instead")]]
inline std::string to_yaml(const mynteye_wrapper_d::srv::GetParams_Response & msg)
{
  return mynteye_wrapper_d::srv::to_yaml(msg);
}

template<>
inline const char * data_type<mynteye_wrapper_d::srv::GetParams_Response>()
{
  return "mynteye_wrapper_d::srv::GetParams_Response";
}

template<>
inline const char * name<mynteye_wrapper_d::srv::GetParams_Response>()
{
  return "mynteye_wrapper_d/srv/GetParams_Response";
}

template<>
struct has_fixed_size<mynteye_wrapper_d::srv::GetParams_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<mynteye_wrapper_d::srv::GetParams_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<mynteye_wrapper_d::srv::GetParams_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<mynteye_wrapper_d::srv::GetParams>()
{
  return "mynteye_wrapper_d::srv::GetParams";
}

template<>
inline const char * name<mynteye_wrapper_d::srv::GetParams>()
{
  return "mynteye_wrapper_d/srv/GetParams";
}

template<>
struct has_fixed_size<mynteye_wrapper_d::srv::GetParams>
  : std::integral_constant<
    bool,
    has_fixed_size<mynteye_wrapper_d::srv::GetParams_Request>::value &&
    has_fixed_size<mynteye_wrapper_d::srv::GetParams_Response>::value
  >
{
};

template<>
struct has_bounded_size<mynteye_wrapper_d::srv::GetParams>
  : std::integral_constant<
    bool,
    has_bounded_size<mynteye_wrapper_d::srv::GetParams_Request>::value &&
    has_bounded_size<mynteye_wrapper_d::srv::GetParams_Response>::value
  >
{
};

template<>
struct is_service<mynteye_wrapper_d::srv::GetParams>
  : std::true_type
{
};

template<>
struct is_service_request<mynteye_wrapper_d::srv::GetParams_Request>
  : std::true_type
{
};

template<>
struct is_service_response<mynteye_wrapper_d::srv::GetParams_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__TRAITS_HPP_
