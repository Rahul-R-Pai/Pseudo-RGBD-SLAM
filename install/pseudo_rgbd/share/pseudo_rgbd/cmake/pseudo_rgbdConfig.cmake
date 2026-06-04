# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_pseudo_rgbd_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED pseudo_rgbd_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(pseudo_rgbd_FOUND FALSE)
  elseif(NOT pseudo_rgbd_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(pseudo_rgbd_FOUND FALSE)
  endif()
  return()
endif()
set(_pseudo_rgbd_CONFIG_INCLUDED TRUE)

# output package information
if(NOT pseudo_rgbd_FIND_QUIETLY)
  message(STATUS "Found pseudo_rgbd: 0.0.0 (${pseudo_rgbd_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'pseudo_rgbd' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT pseudo_rgbd_DEPRECATED_QUIET)
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(pseudo_rgbd_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${pseudo_rgbd_DIR}/${_extra}")
endforeach()
