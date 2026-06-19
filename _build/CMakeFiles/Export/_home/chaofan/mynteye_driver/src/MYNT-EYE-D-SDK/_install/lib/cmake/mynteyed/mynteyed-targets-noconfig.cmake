#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "mynteye_depth" for configuration ""
set_property(TARGET mynteye_depth APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(mynteye_depth PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so.1.9.0"
  IMPORTED_SONAME_NOCONFIG "libmynteye_depth.so.1"
  )

list(APPEND _IMPORT_CHECK_TARGETS mynteye_depth )
list(APPEND _IMPORT_CHECK_FILES_FOR_mynteye_depth "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so.1.9.0" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
