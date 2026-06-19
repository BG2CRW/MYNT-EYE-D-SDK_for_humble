// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from mynteye_wrapper_d:msg/Temp.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__TRAITS_HPP_
#define MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "mynteye_wrapper_d/msg/detail/temp__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace mynteye_wrapper_d
{

namespace msg
{

inline void to_flow_style_yaml(
  const Temp & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: data
  {
    out << "data: ";
    rosidl_generator_traits::value_to_yaml(msg.data, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Temp & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: data
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "data: ";
    rosidl_generator_traits::value_to_yaml(msg.data, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Temp & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace mynteye_wrapper_d

namespace rosidl_generator_traits
{

[[deprecated("use mynteye_wrapper_d::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const mynteye_wrapper_d::msg::Temp & msg,
  std::ostream & out, size_t indentation = 0)
{
  mynteye_wrapper_d::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use mynteye_wrapper_d::msg::to_yaml() instead")]]
inline std::string to_yaml(const mynteye_wrapper_d::msg::Temp & msg)
{
  return mynteye_wrapper_d::msg::to_yaml(msg);
}

template<>
inline const char * data_type<mynteye_wrapper_d::msg::Temp>()
{
  return "mynteye_wrapper_d::msg::Temp";
}

template<>
inline const char * name<mynteye_wrapper_d::msg::Temp>()
{
  return "mynteye_wrapper_d/msg/Temp";
}

template<>
struct has_fixed_size<mynteye_wrapper_d::msg::Temp>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<mynteye_wrapper_d::msg::Temp>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<mynteye_wrapper_d::msg::Temp>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__TRAITS_HPP_
