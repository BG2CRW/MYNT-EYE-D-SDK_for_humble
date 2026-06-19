// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from mynteye_wrapper_d:srv/GetParams.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__BUILDER_HPP_
#define MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "mynteye_wrapper_d/srv/detail/get_params__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace mynteye_wrapper_d
{

namespace srv
{

namespace builder
{

class Init_GetParams_Request_key
{
public:
  Init_GetParams_Request_key()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::mynteye_wrapper_d::srv::GetParams_Request key(::mynteye_wrapper_d::srv::GetParams_Request::_key_type arg)
  {
    msg_.key = std::move(arg);
    return std::move(msg_);
  }

private:
  ::mynteye_wrapper_d::srv::GetParams_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::mynteye_wrapper_d::srv::GetParams_Request>()
{
  return mynteye_wrapper_d::srv::builder::Init_GetParams_Request_key();
}

}  // namespace mynteye_wrapper_d


namespace mynteye_wrapper_d
{

namespace srv
{

namespace builder
{

class Init_GetParams_Response_value
{
public:
  Init_GetParams_Response_value()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::mynteye_wrapper_d::srv::GetParams_Response value(::mynteye_wrapper_d::srv::GetParams_Response::_value_type arg)
  {
    msg_.value = std::move(arg);
    return std::move(msg_);
  }

private:
  ::mynteye_wrapper_d::srv::GetParams_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::mynteye_wrapper_d::srv::GetParams_Response>()
{
  return mynteye_wrapper_d::srv::builder::Init_GetParams_Response_value();
}

}  // namespace mynteye_wrapper_d

#endif  // MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__BUILDER_HPP_
