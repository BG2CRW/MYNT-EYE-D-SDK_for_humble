// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from mynteye_wrapper_d:msg/Temp.idl
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__STRUCT_HPP_
#define MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__mynteye_wrapper_d__msg__Temp __attribute__((deprecated))
#else
# define DEPRECATED__mynteye_wrapper_d__msg__Temp __declspec(deprecated)
#endif

namespace mynteye_wrapper_d
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct Temp_
{
  using Type = Temp_<ContainerAllocator>;

  explicit Temp_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->data = 0.0f;
    }
  }

  explicit Temp_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->data = 0.0f;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _data_type =
    float;
  _data_type data;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__data(
    const float & _arg)
  {
    this->data = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    mynteye_wrapper_d::msg::Temp_<ContainerAllocator> *;
  using ConstRawPtr =
    const mynteye_wrapper_d::msg::Temp_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<mynteye_wrapper_d::msg::Temp_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<mynteye_wrapper_d::msg::Temp_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      mynteye_wrapper_d::msg::Temp_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<mynteye_wrapper_d::msg::Temp_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      mynteye_wrapper_d::msg::Temp_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<mynteye_wrapper_d::msg::Temp_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<mynteye_wrapper_d::msg::Temp_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<mynteye_wrapper_d::msg::Temp_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__mynteye_wrapper_d__msg__Temp
    std::shared_ptr<mynteye_wrapper_d::msg::Temp_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__mynteye_wrapper_d__msg__Temp
    std::shared_ptr<mynteye_wrapper_d::msg::Temp_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Temp_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->data != other.data) {
      return false;
    }
    return true;
  }
  bool operator!=(const Temp_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Temp_

// alias to use template instance with default allocator
using Temp =
  mynteye_wrapper_d::msg::Temp_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace mynteye_wrapper_d

#endif  // MYNTEYE_WRAPPER_D__MSG__DETAIL__TEMP__STRUCT_HPP_
