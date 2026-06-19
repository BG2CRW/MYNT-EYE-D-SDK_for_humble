// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from mynteye_wrapper_d:msg/Temp.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__BUILDER_HPP_
#define MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "mynteye_wrapper_d/msg/detail/temp__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace mynteye_wrapper_d
{

namespace msg
{

namespace builder
{

class Init_Temp_data
{
public:
  explicit Init_Temp_data(::mynteye_wrapper_d::msg::Temp & msg)
  : msg_(msg)
  {}
  ::mynteye_wrapper_d::msg::Temp data(::mynteye_wrapper_d::msg::Temp::_data_type arg)
  {
    msg_.data = std::move(arg);
    return std::move(msg_);
  }

private:
  ::mynteye_wrapper_d::msg::Temp msg_;
};

class Init_Temp_header
{
public:
  Init_Temp_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Temp_data header(::mynteye_wrapper_d::msg::Temp::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_Temp_data(msg_);
  }

private:
  ::mynteye_wrapper_d::msg::Temp msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::mynteye_wrapper_d::msg::Temp>()
{
  return mynteye_wrapper_d::msg::builder::Init_Temp_header();
}

}  // namespace mynteye_wrapper_d

#endif  // MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__BUILDER_HPP_
