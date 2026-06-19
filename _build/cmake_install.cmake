# Install script for directory: /home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "1")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set default install directory permissions.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/include;/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/include")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install" TYPE DIRECTORY FILES
    "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/include"
    "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_build/include"
    FILES_MATCHING REGEX "/[^/]*\\.h$" REGEX "/[^/]*\\.hpp$")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/3rdparty")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib" TYPE DIRECTORY FILES "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_output/lib/3rdparty" FILES_MATCHING REGEX "/[^/]*\\.so[^/]*$" REGEX "/[^/]*\\.dll$" REGEX "/[^/]*\\.dylib$")
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  foreach(file
      "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so.1.9.0"
      "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so.1"
      )
    if(EXISTS "${file}" AND
       NOT IS_SYMLINK "${file}")
      file(RPATH_CHECK
           FILE "${file}"
           RPATH "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/3rdparty:/usr/lib/x86_64-linux-gnu")
    endif()
  endforeach()
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so.1.9.0;/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so.1")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib" TYPE SHARED_LIBRARY FILES
    "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_output/lib/libmynteye_depth.so.1.9.0"
    "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_output/lib/libmynteye_depth.so.1"
    )
  foreach(file
      "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so.1.9.0"
      "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so.1"
      )
    if(EXISTS "${file}" AND
       NOT IS_SYMLINK "${file}")
      file(RPATH_CHANGE
           FILE "${file}"
           OLD_RPATH "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/3rdparty/eSPDI/linux/x64:/tmp/mynteye-deps/lib/x86_64-linux-gnu:"
           NEW_RPATH "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/3rdparty:/usr/lib/x86_64-linux-gnu")
      if(CMAKE_INSTALL_DO_STRIP)
        execute_process(COMMAND "/usr/bin/strip" "${file}")
      endif()
    endif()
  endforeach()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so"
         RPATH "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/3rdparty:/usr/lib/x86_64-linux-gnu")
  endif()
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib" TYPE SHARED_LIBRARY FILES "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_output/lib/libmynteye_depth.so")
  if(EXISTS "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so")
    file(RPATH_CHANGE
         FILE "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so"
         OLD_RPATH "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/3rdparty/eSPDI/linux/x64:/tmp/mynteye-deps/lib/x86_64-linux-gnu:"
         NEW_RPATH "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/3rdparty:/usr/lib/x86_64-linux-gnu")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/libmynteye_depth.so")
    endif()
  endif()
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-config.cmake;/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-config-version.cmake")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed" TYPE FILE FILES
    "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_build/mynteyed-config.cmake"
    "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_build/mynteyed-config-version.cmake"
    )
endif()

if("x${CMAKE_INSTALL_COMPONENT}x" STREQUAL "xUnspecifiedx" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-targets.cmake")
    file(DIFFERENT EXPORT_FILE_CHANGED FILES
         "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-targets.cmake"
         "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_build/CMakeFiles/Export/_home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-targets.cmake")
    if(EXPORT_FILE_CHANGED)
      file(GLOB OLD_CONFIG_FILES "$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-targets-*.cmake")
      if(OLD_CONFIG_FILES)
        message(STATUS "Old export file \"$ENV{DESTDIR}/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-targets.cmake\" will be replaced.  Removing files [${OLD_CONFIG_FILES}].")
        file(REMOVE ${OLD_CONFIG_FILES})
      endif()
    endif()
  endif()
  list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
   "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-targets.cmake")
  if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
    message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
  endif()
  file(INSTALL DESTINATION "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed" TYPE FILE FILES "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_build/CMakeFiles/Export/_home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-targets.cmake")
  if("${CMAKE_INSTALL_CONFIG_NAME}" MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
    list(APPEND CMAKE_ABSOLUTE_DESTINATION_FILES
     "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-targets-release.cmake")
    if(CMAKE_WARN_ON_ABSOLUTE_INSTALL_DESTINATION)
      message(WARNING "ABSOLUTE path INSTALL DESTINATION : ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
    endif()
    if(CMAKE_ERROR_ON_ABSOLUTE_INSTALL_DESTINATION)
      message(FATAL_ERROR "ABSOLUTE path INSTALL DESTINATION forbidden (by caller): ${CMAKE_ABSOLUTE_DESTINATION_FILES}")
    endif()
    file(INSTALL DESTINATION "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed" TYPE FILE FILES "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_build/CMakeFiles/Export/_home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_install/lib/cmake/mynteyed/mynteyed-targets-release.cmake")
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT)
  set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
file(WRITE "/home/chaofan/mynteye_driver/src/MYNT-EYE-D-SDK/_build/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
