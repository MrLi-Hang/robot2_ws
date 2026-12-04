cmake_minimum_required(VERSION 3.8)

project(robot_interfaces)

# 查找依赖
find_package(ament_cmake REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# 生成自定义消息接口
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/JointMITCommand.msg"
  DEPENDENCIES std_msgs
)

# 导出消息运行时依赖
ament_export_dependencies(rosidl_default_runtime)

ament_package()