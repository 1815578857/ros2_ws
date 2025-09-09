cmake_minimum_required(VERSION 3.8)
project(cv)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(OpenCV REQUIRED)

# Create executable
add_executable(cv_node src/cv_node.cpp)
add_executable(face_detection_node src/face_detection_node.cpp)
ament_target_dependencies(cv_node rclcpp std_msgs sensor_msgs cv_bridge)
ament_target_dependencies(face_detection_node rclcpp std_msgs sensor_msgs cv_bridge)

# Link OpenCV libraries
target_link_libraries(cv_node ${OpenCV_LIBS})
target_link_libraries(face_detection_node ${OpenCV_LIBS})

# Include OpenCV headers
target_include_directories(cv_node PRIVATE ${OpenCV_INCLUDE_DIRS})
target_include_directories(face_detection_node PRIVATE ${OpenCV_INCLUDE_DIRS})

# Install executable
install(TARGETS
  cv_node
  face_detection_node
  DESTINATION lib/${PROJECT_NAME}
)

# Install launch files
install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME}/
)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

ament_package()
