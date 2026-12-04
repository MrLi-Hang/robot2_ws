#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to robot_interfaces__msg__JointMITCommand
/// MIT joint control command

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct JointMITCommand {
    /// 指令时间戳
    pub header: std_msgs::msg::Header,

    /// 关节名称
    pub name: Vec<std::string::String>,

    /// 目标位置 (rad)
    pub position: Vec<f64>,

    /// 目标速度 (rad/s)
    pub velocity: Vec<f64>,

    /// 位置反馈增益 (Nm/rad)
    pub kp: Vec<f64>,

    /// 速度反馈增益 (Nm*s/rad)
    pub kd: Vec<f64>,

    /// 前馈力矩 (Nm)
    pub tff: Vec<f64>,

}



impl Default for JointMITCommand {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::JointMITCommand::default())
  }
}

impl rosidl_runtime_rs::Message for JointMITCommand {
  type RmwMsg = super::msg::rmw::JointMITCommand;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Owned(msg.header)).into_owned(),
        name: msg.name
          .into_iter()
          .map(|elem| elem.as_str().into())
          .collect(),
        position: msg.position.as_slice().into(),
        velocity: msg.velocity.as_slice().into(),
        kp: msg.kp.as_slice().into(),
        kd: msg.kd.as_slice().into(),
        tff: msg.tff.as_slice().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        header: std_msgs::msg::Header::into_rmw_message(std::borrow::Cow::Borrowed(&msg.header)).into_owned(),
        name: msg.name
          .iter()
          .map(|elem| elem.as_str().into())
          .collect(),
        position: msg.position.as_slice().into(),
        velocity: msg.velocity.as_slice().into(),
        kp: msg.kp.as_slice().into(),
        kd: msg.kd.as_slice().into(),
        tff: msg.tff.as_slice().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      header: std_msgs::msg::Header::from_rmw_message(msg.header),
      name: msg.name
          .into_iter()
          .map(|elem| elem.to_string())
          .collect(),
      position: msg.position.into(),
      velocity: msg.velocity.into(),
      kp: msg.kp.into(),
      kd: msg.kd.into(),
      tff: msg.tff.into(),
    }
  }
}


