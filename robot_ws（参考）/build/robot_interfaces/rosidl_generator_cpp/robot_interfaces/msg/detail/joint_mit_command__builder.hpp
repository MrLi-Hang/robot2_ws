// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from robot_interfaces:msg/JointMITCommand.idl
// generated code does not contain a copyright notice

#ifndef ROBOT_INTERFACES__MSG__DETAIL__JOINT_MIT_COMMAND__BUILDER_HPP_
#define ROBOT_INTERFACES__MSG__DETAIL__JOINT_MIT_COMMAND__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "robot_interfaces/msg/detail/joint_mit_command__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace robot_interfaces
{

namespace msg
{

namespace builder
{

class Init_JointMITCommand_tff
{
public:
  explicit Init_JointMITCommand_tff(::robot_interfaces::msg::JointMITCommand & msg)
  : msg_(msg)
  {}
  ::robot_interfaces::msg::JointMITCommand tff(::robot_interfaces::msg::JointMITCommand::_tff_type arg)
  {
    msg_.tff = std::move(arg);
    return std::move(msg_);
  }

private:
  ::robot_interfaces::msg::JointMITCommand msg_;
};

class Init_JointMITCommand_kd
{
public:
  explicit Init_JointMITCommand_kd(::robot_interfaces::msg::JointMITCommand & msg)
  : msg_(msg)
  {}
  Init_JointMITCommand_tff kd(::robot_interfaces::msg::JointMITCommand::_kd_type arg)
  {
    msg_.kd = std::move(arg);
    return Init_JointMITCommand_tff(msg_);
  }

private:
  ::robot_interfaces::msg::JointMITCommand msg_;
};

class Init_JointMITCommand_kp
{
public:
  explicit Init_JointMITCommand_kp(::robot_interfaces::msg::JointMITCommand & msg)
  : msg_(msg)
  {}
  Init_JointMITCommand_kd kp(::robot_interfaces::msg::JointMITCommand::_kp_type arg)
  {
    msg_.kp = std::move(arg);
    return Init_JointMITCommand_kd(msg_);
  }

private:
  ::robot_interfaces::msg::JointMITCommand msg_;
};

class Init_JointMITCommand_velocity
{
public:
  explicit Init_JointMITCommand_velocity(::robot_interfaces::msg::JointMITCommand & msg)
  : msg_(msg)
  {}
  Init_JointMITCommand_kp velocity(::robot_interfaces::msg::JointMITCommand::_velocity_type arg)
  {
    msg_.velocity = std::move(arg);
    return Init_JointMITCommand_kp(msg_);
  }

private:
  ::robot_interfaces::msg::JointMITCommand msg_;
};

class Init_JointMITCommand_position
{
public:
  explicit Init_JointMITCommand_position(::robot_interfaces::msg::JointMITCommand & msg)
  : msg_(msg)
  {}
  Init_JointMITCommand_velocity position(::robot_interfaces::msg::JointMITCommand::_position_type arg)
  {
    msg_.position = std::move(arg);
    return Init_JointMITCommand_velocity(msg_);
  }

private:
  ::robot_interfaces::msg::JointMITCommand msg_;
};

class Init_JointMITCommand_name
{
public:
  explicit Init_JointMITCommand_name(::robot_interfaces::msg::JointMITCommand & msg)
  : msg_(msg)
  {}
  Init_JointMITCommand_position name(::robot_interfaces::msg::JointMITCommand::_name_type arg)
  {
    msg_.name = std::move(arg);
    return Init_JointMITCommand_position(msg_);
  }

private:
  ::robot_interfaces::msg::JointMITCommand msg_;
};

class Init_JointMITCommand_header
{
public:
  Init_JointMITCommand_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_JointMITCommand_name header(::robot_interfaces::msg::JointMITCommand::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_JointMITCommand_name(msg_);
  }

private:
  ::robot_interfaces::msg::JointMITCommand msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::robot_interfaces::msg::JointMITCommand>()
{
  return robot_interfaces::msg::builder::Init_JointMITCommand_header();
}

}  // namespace robot_interfaces

#endif  // ROBOT_INTERFACES__MSG__DETAIL__JOINT_MIT_COMMAND__BUILDER_HPP_
