# robot_sim

## 1. 节点说明

### motion_back_node.py

- 订阅：`/joint_states`
  - 类型：`sensor_msgs/msg/JointState`
- 发布：`/joint_commands`
  - 类型：`robot_interfaces/msg/JointMITCommand`
- 功能：48lite、58lite 重力补偿和回正控制；rod 下发目标位置和速度。

### mujoco_node.py

- 订阅：`/joint_commands`
  - 类型：`robot_interfaces/msg/JointMITCommand`
- 发布：`/joint_states`
  - 类型：`sensor_msgs/msg/JointState`
- 功能：执行 MIT 指令，rod 使用固定 Kp、Kd 进行位置控制；运行 MuJoCo 仿真并反馈关节状态。

## 2. 关节分类（共 37 个）

### 48lite（14 个）

| 左侧关节            | 右侧关节             |
| ------------------- | -------------------- |
| `left_scapula_yaw`  | `right_scapula_yaw`  |
| `left_shoulder_yaw` | `right_shoulder_yaw` |
| `left_elbow_pitch`  | `right_elbow_pitch`  |
| `left_forearm_yaw`  | `right_forearm_yaw`  |
| `left_knee_pitch`   | `right_knee_pitch`   |
| `left_shank_yaw`    | `right_shank_yaw`    |
| `left_ankle_pitch`  | `right_ankle_pitch`  |

### 58lite（9 个）

| 左侧关节              | 右侧关节               |
| --------------------- | ---------------------- |
| `left_shoulder_pitch` | `right_shoulder_pitch` |
| `left_shoulder_roll`  | `right_shoulder_roll`  |
| `left_hip_pitch`      | `right_hip_pitch`      |
| `left_hip_yaw`        | `right_hip_yaw`        |

公共关节：

- `waist_yaw`

### rod（14 个）

| 左侧关节            | 右侧关节             |
| ------------------- | -------------------- |
| `left_scapula_roll` | `right_scapula_roll` |
| `left_wrist_pitch`  | `right_wrist_pitch`  |
| `left_wrist_roll`   | `right_wrist_roll`   |
| `left_hip_roll`     | `right_hip_roll`     |
| `left_ankle_roll`   | `right_ankle_roll`   |

公共关节：

- `waist_roll`
- `waist_pitch`
- `pelvis_roll`
- `pelvis_pitch`
