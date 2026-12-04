# generated from
# rosidl_cmake/cmake/template/rosidl_cmake_export_typesupport_libraries.cmake.in

set(_exported_typesupport_libraries
  "__rosidl_typesupport_fastrtps_c:robot_interfaces__rosidl_typesupport_fastrtps_c;__rosidl_typesupport_fastrtps_cpp:robot_interfaces__rosidl_typesupport_fastrtps_cpp")

# populate robot_interfaces_LIBRARIES_<suffix>
if(NOT _exported_typesupport_libraries STREQUAL "")
  # loop over typesupport libraries
  foreach(_tuple ${_exported_typesupport_libraries})
    string(REPLACE ":" ";" _tuple "${_tuple}")
    list(GET _tuple 0 _suffix)
    list(GET _tuple 1 _library)

    if(NOT IS_ABSOLUTE "${_library}")
      # search for library target relative to this CMake file
      unset(_robot_interfaces_exported_typesupport_library)
      unset(_robot_interfaces_exported_typesupport_library CACHE)
      find_library(
        _robot_interfaces_exported_typesupport_library NAMES "${_library}"
        PATHS "${robot_interfaces_DIR}/../../../lib"
        NO_DEFAULT_PATH NO_CMAKE_FIND_ROOT_PATH
      )

      if(NOT _robot_interfaces_exported_typesupport_library)
        # the library wasn't found
        message(FATAL_ERROR
          "Package 'robot_interfaces' exports the typesupport library '${_library}' which couldn't be found")
      elseif(NOT IS_ABSOLUTE "${_robot_interfaces_exported_typesupport_library}")
        # the found library must be an absolute path
        message(FATAL_ERROR
          "Package 'robot_interfaces' found the typesupport library '${_library}' at '${_robot_interfaces_exported_typesupport_library}' "
          "which is not an absolute path")
      elseif(NOT EXISTS "${_robot_interfaces_exported_typesupport_library}")
        # the found library must exist
        message(FATAL_ERROR
          "Package 'robot_interfaces' found the typesupport library '${_robot_interfaces_exported_typesupport_library}' which doesn't exist")
      else()
        list(APPEND robot_interfaces_LIBRARIES${_suffix} ${_cfg} "${_robot_interfaces_exported_typesupport_library}")
      endif()

      unset(_robot_interfaces_exported_typesupport_library)
      unset(_robot_interfaces_exported_typesupport_library CACHE)

    else()
      if(NOT EXISTS "${_library}")
        # the found library must exist
        message(WARNING "Package 'robot_interfaces' exports the typesupport library '${_library}' which doesn't exist")
      else()
        list(APPEND robot_interfaces_LIBRARIES${_suffix} "${_library}")
      endif()
    endif()
  endforeach()
endif()
