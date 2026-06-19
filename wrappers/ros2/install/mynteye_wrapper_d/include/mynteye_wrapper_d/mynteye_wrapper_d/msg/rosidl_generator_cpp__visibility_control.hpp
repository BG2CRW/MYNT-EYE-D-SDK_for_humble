// generated from rosidl_generator_cpp/resource/rosidl_generator_cpp__visibility_control.hpp.in
// generated code does not contain a copyright notice

#ifndef MYNTEYE_WRAPPER_D__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_
#define MYNTEYE_WRAPPER_D__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_

#ifdef __cplusplus
extern "C"
{
#endif

// This logic was borrowed (then namespaced) from the examples on the gcc wiki:
//     https://gcc.gnu.org/wiki/Visibility

#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define ROSIDL_GENERATOR_CPP_EXPORT_mynteye_wrapper_d __attribute__ ((dllexport))
    #define ROSIDL_GENERATOR_CPP_IMPORT_mynteye_wrapper_d __attribute__ ((dllimport))
  #else
    #define ROSIDL_GENERATOR_CPP_EXPORT_mynteye_wrapper_d __declspec(dllexport)
    #define ROSIDL_GENERATOR_CPP_IMPORT_mynteye_wrapper_d __declspec(dllimport)
  #endif
  #ifdef ROSIDL_GENERATOR_CPP_BUILDING_DLL_mynteye_wrapper_d
    #define ROSIDL_GENERATOR_CPP_PUBLIC_mynteye_wrapper_d ROSIDL_GENERATOR_CPP_EXPORT_mynteye_wrapper_d
  #else
    #define ROSIDL_GENERATOR_CPP_PUBLIC_mynteye_wrapper_d ROSIDL_GENERATOR_CPP_IMPORT_mynteye_wrapper_d
  #endif
#else
  #define ROSIDL_GENERATOR_CPP_EXPORT_mynteye_wrapper_d __attribute__ ((visibility("default")))
  #define ROSIDL_GENERATOR_CPP_IMPORT_mynteye_wrapper_d
  #if __GNUC__ >= 4
    #define ROSIDL_GENERATOR_CPP_PUBLIC_mynteye_wrapper_d __attribute__ ((visibility("default")))
  #else
    #define ROSIDL_GENERATOR_CPP_PUBLIC_mynteye_wrapper_d
  #endif
#endif

#ifdef __cplusplus
}
#endif

#endif  // MYNTEYE_WRAPPER_D__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_
