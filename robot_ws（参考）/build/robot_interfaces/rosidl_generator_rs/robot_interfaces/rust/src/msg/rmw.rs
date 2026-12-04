#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "robot_interfaces__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__robot_interfaces__msg__JointMITCommand() -> *const std::ffi::c_void;
}

#[link(name = "robot_interfaces__rosidl_generator_c")]
extern "C" {
    fn robot_interfaces__msg__JointMITCommand__init(msg: *mut JointMITCommand) -> bool;
    fn robot_interfaces__msg__JointMITCommand__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<JointMITCommand>, size: usize) -> bool;
    fn robot_interfaces__msg__JointMITCommand__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<JointMITCommand>);
    fn robot_interfaces__msg__JointMITCommand__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<JointMITCommand>, out_seq: *mut rosidl_runtime_rs::Sequence<JointMITCommand>) -> bool;
}

// Corresponds to robot_interfaces__msg__JointMITCommand
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// MIT joint control command

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct JointMITCommand {
    /// 指令时间戳
    pub header: std_msgs::msg::rmw::Header,

    /// 关节名称
    pub name: rosidl_runtime_rs::Sequence<rosidl_runtime_rs::String>,

    /// 目标位置 (rad)
    pub position: rosidl_runtime_rs::Sequence<f64>,

    /// 目标速度 (rad/s)
    pub velocity: rosidl_runtime_rs::Sequence<f64>,

    /// 位置反馈增益 (Nm/rad)
    pub kp: rosidl_runtime_rs::Sequence<f64>,

    /// 速度反馈增益 (Nm*s/rad)
    pub kd: rosidl_runtime_rs::Sequence<f64>,

    /// 前馈力矩 (Nm)
    pub tff: rosidl_runtime_rs::Sequence<f64>,

}



impl Default for JointMITCommand {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !robot_interfaces__msg__JointMITCommand__init(&mut msg as *mut _) {
        panic!("Call to robot_interfaces__msg__JointMITCommand__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for JointMITCommand {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_interfaces__msg__JointMITCommand__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_interfaces__msg__JointMITCommand__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { robot_interfaces__msg__JointMITCommand__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for JointMITCommand {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for JointMITCommand where Self: Sized {
  const TYPE_NAME: &'static str = "robot_interfaces/msg/JointMITCommand";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__robot_interfaces__msg__JointMITCommand() }
  }
}


