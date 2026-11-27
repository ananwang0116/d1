# CMake generated Testfile for 
# Source directory: /home/an/go2_v3/src/go2_nav
# Build directory: /home/an/go2_v3/runs/_analysis/realtime_port/build/go2_nav
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(test_nav_logic "/usr/bin/python3" "-u" "/opt/ros/humble/share/ament_cmake_test/cmake/run_test.py" "/home/an/go2_v3/runs/_analysis/realtime_port/build/go2_nav/test_results/go2_nav/test_nav_logic.gtest.xml" "--package-name" "go2_nav" "--output-file" "/home/an/go2_v3/runs/_analysis/realtime_port/build/go2_nav/ament_cmake_gtest/test_nav_logic.txt" "--command" "/home/an/go2_v3/runs/_analysis/realtime_port/build/go2_nav/test_nav_logic" "--gtest_output=xml:/home/an/go2_v3/runs/_analysis/realtime_port/build/go2_nav/test_results/go2_nav/test_nav_logic.gtest.xml")
set_tests_properties(test_nav_logic PROPERTIES  LABELS "gtest" REQUIRED_FILES "/home/an/go2_v3/runs/_analysis/realtime_port/build/go2_nav/test_nav_logic" TIMEOUT "60" WORKING_DIRECTORY "/home/an/go2_v3/runs/_analysis/realtime_port/build/go2_nav" _BACKTRACE_TRIPLES "/opt/ros/humble/share/ament_cmake_test/cmake/ament_add_test.cmake;125;add_test;/opt/ros/humble/share/ament_cmake_gtest/cmake/ament_add_gtest_test.cmake;86;ament_add_test;/opt/ros/humble/share/ament_cmake_gtest/cmake/ament_add_gtest.cmake;93;ament_add_gtest_test;/home/an/go2_v3/src/go2_nav/CMakeLists.txt;30;ament_add_gtest;/home/an/go2_v3/src/go2_nav/CMakeLists.txt;0;")
subdirs("gtest")
