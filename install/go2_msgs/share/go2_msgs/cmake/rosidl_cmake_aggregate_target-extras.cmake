# generated from rosidl_cmake/cmake/rosidl_cmake_aggregate_target-extras.cmake.in

# Create a convenience aggregate target go2_msgs::go2_msgs
# that links all generated interface targets, so downstream packages can use
# a single modern CMake target name instead of ${go2_msgs_TARGETS}.
if(go2_msgs_TARGETS AND NOT TARGET go2_msgs::go2_msgs)
  add_library(go2_msgs::go2_msgs INTERFACE IMPORTED)
  set_target_properties(go2_msgs::go2_msgs PROPERTIES
    INTERFACE_LINK_LIBRARIES "${go2_msgs_TARGETS}")
endif()
