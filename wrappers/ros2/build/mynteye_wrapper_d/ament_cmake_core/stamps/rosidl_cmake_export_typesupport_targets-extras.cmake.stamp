# generated from
# rosidl_cmake/cmake/template/rosidl_cmake_export_typesupport_targets.cmake.in

set(_exported_typesupport_targets
  "__rosidl_generator_c:mynteye_wrapper_d__rosidl_generator_c;__rosidl_typesupport_fastrtps_c:mynteye_wrapper_d__rosidl_typesupport_fastrtps_c;__rosidl_generator_cpp:mynteye_wrapper_d__rosidl_generator_cpp;__rosidl_typesupport_fastrtps_cpp:mynteye_wrapper_d__rosidl_typesupport_fastrtps_cpp;__rosidl_typesupport_introspection_c:mynteye_wrapper_d__rosidl_typesupport_introspection_c;__rosidl_typesupport_c:mynteye_wrapper_d__rosidl_typesupport_c;__rosidl_typesupport_introspection_cpp:mynteye_wrapper_d__rosidl_typesupport_introspection_cpp;__rosidl_typesupport_cpp:mynteye_wrapper_d__rosidl_typesupport_cpp;__rosidl_generator_py:mynteye_wrapper_d__rosidl_generator_py")

# populate mynteye_wrapper_d_TARGETS_<suffix>
if(NOT _exported_typesupport_targets STREQUAL "")
  # loop over typesupport targets
  foreach(_tuple ${_exported_typesupport_targets})
    string(REPLACE ":" ";" _tuple "${_tuple}")
    list(GET _tuple 0 _suffix)
    list(GET _tuple 1 _target)

    set(_target "mynteye_wrapper_d::${_target}")
    if(NOT TARGET "${_target}")
      # the exported target must exist
      message(WARNING "Package 'mynteye_wrapper_d' exports the typesupport target '${_target}' which doesn't exist")
    else()
      list(APPEND mynteye_wrapper_d_TARGETS${_suffix} "${_target}")
    endif()
  endforeach()
endif()
