// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from robot_interfaces:msg/JointMITCommand.idl
// generated code does not contain a copyright notice

#ifndef ROBOT_INTERFACES__MSG__DETAIL__JOINT_MIT_COMMAND__STRUCT_H_
#define ROBOT_INTERFACES__MSG__DETAIL__JOINT_MIT_COMMAND__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'name'
#include "rosidl_runtime_c/string.h"
// Member 'position'
// Member 'velocity'
// Member 'kp'
// Member 'kd'
// Member 'tff'
#include "rosidl_runtime_c/primitives_sequence.h"

/// Struct defined in msg/JointMITCommand in the package robot_interfaces.
/**
  * MIT joint control command
 */
typedef struct robot_interfaces__msg__JointMITCommand
{
  /// 指令时间戳
  std_msgs__msg__Header header;
  /// 关节名称
  rosidl_runtime_c__String__Sequence name;
  /// 目标位置 (rad)
  rosidl_runtime_c__double__Sequence position;
  /// 目标速度 (rad/s)
  rosidl_runtime_c__double__Sequence velocity;
  /// 位置反馈增益 (Nm/rad)
  rosidl_runtime_c__double__Sequence kp;
  /// 速度反馈增益 (Nm*s/rad)
  rosidl_runtime_c__double__Sequence kd;
  /// 前馈力矩 (Nm)
  rosidl_runtime_c__double__Sequence tff;
} robot_interfaces__msg__JointMITCommand;

// Struct for a sequence of robot_interfaces__msg__JointMITCommand.
typedef struct robot_interfaces__msg__JointMITCommand__Sequence
{
  robot_interfaces__msg__JointMITCommand * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} robot_interfaces__msg__JointMITCommand__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROBOT_INTERFACES__MSG__DETAIL__JOINT_MIT_COMMAND__STRUCT_H_
