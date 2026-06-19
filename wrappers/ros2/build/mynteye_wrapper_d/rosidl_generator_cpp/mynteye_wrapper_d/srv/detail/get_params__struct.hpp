// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from mynteye_wrapper_d:srv/GetParams.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__STRUCT_HPP_
#define MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__mynteye_wrapper_d__srv__GetParams_Request __attribute__((deprecated))
#else
# define DEPRECATED__mynteye_wrapper_d__srv__GetParams_Request __declspec(deprecated)
#endif

namespace mynteye_wrapper_d
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct GetParams_Request_
{
  using Type = GetParams_Request_<ContainerAllocator>;

  explicit GetParams_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->key = 0ul;
    }
  }

  explicit GetParams_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->key = 0ul;
    }
  }

  // field types and members
  using _key_type =
    uint32_t;
  _key_type key;

  // setters for named parameter idiom
  Type & set__key(
    const uint32_t & _arg)
  {
    this->key = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint32_t IMG_INTRINSICS =
    0u;
  static constexpr uint32_t IMG_EXTRINSICS_RTOL =
    1u;
  static constexpr uint32_t IMU_INTRINSICS =
    2u;
  static constexpr uint32_t IMU_EXTRINSICS =
    3u;

  // pointer types
  using RawPtr =
    mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__mynteye_wrapper_d__srv__GetParams_Request
    std::shared_ptr<mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__mynteye_wrapper_d__srv__GetParams_Request
    std::shared_ptr<mynteye_wrapper_d::srv::GetParams_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const GetParams_Request_ & other) const
  {
    if (this->key != other.key) {
      return false;
    }
    return true;
  }
  bool operator!=(const GetParams_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct GetParams_Request_

// alias to use template instance with default allocator
using GetParams_Request =
  mynteye_wrapper_d::srv::GetParams_Request_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint32_t GetParams_Request_<ContainerAllocator>::IMG_INTRINSICS;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint32_t GetParams_Request_<ContainerAllocator>::IMG_EXTRINSICS_RTOL;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint32_t GetParams_Request_<ContainerAllocator>::IMU_INTRINSICS;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint32_t GetParams_Request_<ContainerAllocator>::IMU_EXTRINSICS;
#endif  // __cplusplus < 201703L

}  // namespace srv

}  // namespace mynteye_wrapper_d


#ifndef _WIN32
# define DEPRECATED__mynteye_wrapper_d__srv__GetParams_Response __attribute__((deprecated))
#else
# define DEPRECATED__mynteye_wrapper_d__srv__GetParams_Response __declspec(deprecated)
#endif

namespace mynteye_wrapper_d
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct GetParams_Response_
{
  using Type = GetParams_Response_<ContainerAllocator>;

  explicit GetParams_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->value = "";
    }
  }

  explicit GetParams_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : value(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->value = "";
    }
  }

  // field types and members
  using _value_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _value_type value;

  // setters for named parameter idiom
  Type & set__value(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->value = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__mynteye_wrapper_d__srv__GetParams_Response
    std::shared_ptr<mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__mynteye_wrapper_d__srv__GetParams_Response
    std::shared_ptr<mynteye_wrapper_d::srv::GetParams_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const GetParams_Response_ & other) const
  {
    if (this->value != other.value) {
      return false;
    }
    return true;
  }
  bool operator!=(const GetParams_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct GetParams_Response_

// alias to use template instance with default allocator
using GetParams_Response =
  mynteye_wrapper_d::srv::GetParams_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace mynteye_wrapper_d

namespace mynteye_wrapper_d
{

namespace srv
{

struct GetParams
{
  using Request = mynteye_wrapper_d::srv::GetParams_Request;
  using Response = mynteye_wrapper_d::srv::GetParams_Response;
};

}  // namespace srv

}  // namespace mynteye_wrapper_d

#endif  // MYNTEYE_WRAPPER_D__SRV__DETAIL__GET_PARAMS__STRUCT_HPP_
