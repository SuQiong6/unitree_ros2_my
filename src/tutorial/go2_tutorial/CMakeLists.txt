cmake_minimum_required(VERSION 3.8)
project(go2_tutorial)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(unitree_api REQUIRED)
find_package(unitree_go REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(go2_tutorial_inter REQUIRED)
find_package(tf2 REQUIRED)
find_package(rcl_interfaces REQUIRED)
find_package(pid REQUIRED)
find_package(math_compute REQUIRED)

add_executable(go2_ctrl src/go2_ctrl.cpp)
add_executable(go2_state src/go2_state.cpp)
add_executable(go2_cruising_server src/go2_cruising_server.cpp)
add_executable(go2_cruising_client src/go2_cruising_client.cpp)
add_executable(go2_nav_server src/go2_nav_server.cpp)
add_executable(go2_nav_client src/go2_nav_client.cpp)

target_include_directories(go2_ctrl PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)
target_include_directories(go2_cruising_server PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)
target_include_directories(go2_nav_server PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)
target_include_directories(go2_nav_client PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)

target_compile_features(go2_ctrl PUBLIC c_std_99 cxx_std_17)
target_compile_features(go2_state PUBLIC c_std_99 cxx_std_17)
target_compile_features(go2_cruising_server PUBLIC c_std_99 cxx_std_17)
target_compile_features(go2_cruising_client PUBLIC c_std_99 cxx_std_17)
target_compile_features(go2_nav_server PUBLIC c_std_99 cxx_std_17)
target_compile_features(go2_nav_client PUBLIC c_std_99 cxx_std_17)

ament_target_dependencies(
        go2_ctrl
        "rclcpp"
        "unitree_api"
)

ament_target_dependencies(
        go2_state
        "rclcpp"
        "unitree_api"
        "nav_msgs"
)
ament_target_dependencies(
        go2_cruising_server
        "rclcpp"
        "unitree_api"
        "geometry_msgs"
        "nav_msgs"
        "go2_tutorial_inter"
)
ament_target_dependencies(
        go2_cruising_client
        "rclcpp"
        "unitree_api"
        "geometry_msgs"
        "nav_msgs"
        "go2_tutorial_inter"
)
ament_target_dependencies(
        go2_nav_server
        "rclcpp"
        "nav_msgs"
        "geometry_msgs"
        "go2_tutorial_inter"
        "rclcpp_action"
        "tf2"
        "pid"
        "math_compute"
)
ament_target_dependencies(
        go2_nav_client
        "rclcpp"
        "nav_msgs"
        "geometry_msgs"
        "go2_tutorial_inter"
        "rclcpp_action"
        "tf2"
        "rcl_interfaces"
        "math_compute"
)


install(TARGETS go2_ctrl go2_state go2_cruising_server go2_cruising_client go2_nav_server go2_nav_client
        DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY launch params DESTINATION share/${PROJECT_NAME}/)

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
