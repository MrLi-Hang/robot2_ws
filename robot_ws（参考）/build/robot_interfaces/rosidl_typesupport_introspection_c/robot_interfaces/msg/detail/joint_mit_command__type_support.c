// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from robot_interfaces:msg/JointMITCommand.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "robot_interfaces/msg/detail/joint_mit_command__rosidl_typesupport_introspection_c.h"
#include "robot_interfaces/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "robot_interfaces/msg/detail/joint_mit_command__functions.h"
#include "robot_interfaces/msg/detail/joint_mit_command__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `name`
#include "rosidl_runtime_c/string_functions.h"
// Member `position`
// Member `velocity`
// Member `kp`
// Member `kd`
// Member `tff`
#include "rosidl_runtime_c/primitives_sequence_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  robot_interfaces__msg__JointMITCommand__init(message_memory);
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_fini_function(void * message_memory)
{
  robot_interfaces__msg__JointMITCommand__fini(message_memory);
}

size_t robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__name(
  const void * untyped_member)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return member->size;
}

const void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__name(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__name(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__name(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const rosidl_runtime_c__String * item =
    ((const rosidl_runtime_c__String *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__name(untyped_member, index));
  rosidl_runtime_c__String * value =
    (rosidl_runtime_c__String *)(untyped_value);
  *value = *item;
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__name(
  void * untyped_member, size_t index, const void * untyped_value)
{
  rosidl_runtime_c__String * item =
    ((rosidl_runtime_c__String *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__name(untyped_member, index));
  const rosidl_runtime_c__String * value =
    (const rosidl_runtime_c__String *)(untyped_value);
  *item = *value;
}

bool robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__name(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  rosidl_runtime_c__String__Sequence__fini(member);
  return rosidl_runtime_c__String__Sequence__init(member, size);
}

size_t robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__position(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__position(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__position(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__position(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__position(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__position(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__position(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__position(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__velocity(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__velocity(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__velocity(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__velocity(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__velocity(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__velocity(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__velocity(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__velocity(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__kp(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__kp(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__kp(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__kp(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__kp(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__kp(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__kp(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__kp(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__kd(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__kd(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__kd(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__kd(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__kd(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__kd(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__kd(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__kd(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

size_t robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__tff(
  const void * untyped_member)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return member->size;
}

const void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__tff(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__double__Sequence * member =
    (const rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void * robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__tff(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  return &member->data[index];
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__tff(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__tff(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__tff(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__tff(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

bool robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__tff(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__double__Sequence * member =
    (rosidl_runtime_c__double__Sequence *)(untyped_member);
  rosidl_runtime_c__double__Sequence__fini(member);
  return rosidl_runtime_c__double__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_message_member_array[7] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_interfaces__msg__JointMITCommand, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "name",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_interfaces__msg__JointMITCommand, name),  // bytes offset in struct
    NULL,  // default value
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__name,  // size() function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__name,  // get_const(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__name,  // get(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__name,  // fetch(index, &value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__name,  // assign(index, value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__name  // resize(index) function pointer
  },
  {
    "position",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_interfaces__msg__JointMITCommand, position),  // bytes offset in struct
    NULL,  // default value
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__position,  // size() function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__position,  // get_const(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__position,  // get(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__position,  // fetch(index, &value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__position,  // assign(index, value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__position  // resize(index) function pointer
  },
  {
    "velocity",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_interfaces__msg__JointMITCommand, velocity),  // bytes offset in struct
    NULL,  // default value
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__velocity,  // size() function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__velocity,  // get_const(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__velocity,  // get(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__velocity,  // fetch(index, &value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__velocity,  // assign(index, value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__velocity  // resize(index) function pointer
  },
  {
    "kp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_interfaces__msg__JointMITCommand, kp),  // bytes offset in struct
    NULL,  // default value
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__kp,  // size() function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__kp,  // get_const(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__kp,  // get(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__kp,  // fetch(index, &value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__kp,  // assign(index, value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__kp  // resize(index) function pointer
  },
  {
    "kd",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_interfaces__msg__JointMITCommand, kd),  // bytes offset in struct
    NULL,  // default value
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__kd,  // size() function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__kd,  // get_const(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__kd,  // get(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__kd,  // fetch(index, &value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__kd,  // assign(index, value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__kd  // resize(index) function pointer
  },
  {
    "tff",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(robot_interfaces__msg__JointMITCommand, tff),  // bytes offset in struct
    NULL,  // default value
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__size_function__JointMITCommand__tff,  // size() function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_const_function__JointMITCommand__tff,  // get_const(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__get_function__JointMITCommand__tff,  // get(index) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__fetch_function__JointMITCommand__tff,  // fetch(index, &value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__assign_function__JointMITCommand__tff,  // assign(index, value) function pointer
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__resize_function__JointMITCommand__tff  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_message_members = {
  "robot_interfaces__msg",  // message namespace
  "JointMITCommand",  // message name
  7,  // number of fields
  sizeof(robot_interfaces__msg__JointMITCommand),
  robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_message_member_array,  // message members
  robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_init_function,  // function to initialize message memory (memory has to be allocated)
  robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_message_type_support_handle = {
  0,
  &robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_robot_interfaces
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, robot_interfaces, msg, JointMITCommand)() {
  robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  if (!robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_message_type_support_handle.typesupport_identifier) {
    robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &robot_interfaces__msg__JointMITCommand__rosidl_typesupport_introspection_c__JointMITCommand_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
