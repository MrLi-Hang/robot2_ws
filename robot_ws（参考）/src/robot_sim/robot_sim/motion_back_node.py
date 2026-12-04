from pathlib import Path
import xml.etree.ElementTree as ET
import numpy as np
import yaml
import pinocchio as pin
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import JointState
from robot_interfaces.msg import JointMITCommand


class MotionBackNode(Node):
    def __init__(self):
        super().__init__('motion_back_node')
        root = Path(__file__).resolve().parents[1]
        if not (root / 'models').is_dir():
            root = Path.home() / 'work/robot_ws/src/robot_sim'
        self.path = root / 'config/motion_back.yaml'
        self.model = pin.buildModelFromUrdf(str(root / 'models/complete_robot.urdf'))
        self.data = self.model.createData()
        self.model.gravity.linear = np.array([0., 0., -9.81])
        self.q = pin.neutral(self.model)
        self.joints = {}
        for i in range(1, self.model.njoints):
            j = self.model.joints[i]
            if j.nq != 1 or j.nv != 1:
                raise ValueError(f'Unsupported joint: {self.model.names[i]}')
            self.joints[self.model.names[i]] = (j.idx_q, j.idx_v)

        # 读取 MJCF 电机类型：48lite、58lite、rod。
        motors = ET.parse(root / 'models/complete_robot.xml').findall('./actuator/motor')
        self.types = {m.get('joint'): m.get('class') for m in motors}
        if (set(self.types) != set(self.joints) or len(motors) != len(self.types)
                or not set(self.types.values()) <= {'48lite', '58lite', 'rod'}):
            raise ValueError('Invalid URDF/MJCF joint mapping')
        self.params = self.last_text = None
        self.load_config()
        self.timer = self.create_timer(0.5, self.load_config)
        self.pub = self.create_publisher(JointMITCommand, '/joint_commands', 1)
        self.sub = self.create_subscription(JointState, '/joint_states', self.state_callback, 1)
        self.get_logger().info(f'Motion back: {len(self.joints)} joints')

    def load_config(self):
        # 每 500ms 检查 YAML；错误配置不会覆盖上一次有效参数。
        try:
            text = self.path.read_text(encoding='utf-8')
            if text == self.last_text:
                return
            self.last_text = text
            c = yaml.safe_load(text)
            angle = np.deg2rad(float(c['max_error_deg']))
            limit = float(c['max_return_torque'])
            scale = float(c['gravity_scale'])
            targets = {n: float(np.deg2rad(v)) for n, v in c['standard_angles_deg'].items()}
            overrides = c.get('joint_gravity_scale', {})
            scales = {n: float(overrides.get(n, scale)) for n in self.joints
                      if self.types[n] != 'rod'}
            if (set(targets) != set(self.joints) or not set(overrides) <= set(scales)
                    or not np.isfinite([angle, limit, scale, *targets.values(), *scales.values()]).all()
                    or angle <= 0 or limit < 0 or not 0 <= scale <= 2
                    or any(not 0 <= s <= 2 for s in scales.values())
                    or any(abs(q) > float(c['mit_limits'][self.types[n]]['position'])
                           for n, q in targets.items())):
                raise ValueError('Invalid return parameters or joint names')
            kp = limit / angle
            if not np.isfinite(kp):
                raise ValueError('Invalid spring stiffness')
            self.params = targets, scales, kp, limit
        except (OSError, ValueError, TypeError, KeyError, AttributeError, OverflowError, yaml.YAMLError) as e:
            if self.params is None:
                raise RuntimeError(f'Invalid YAML: {e}') from e
            self.get_logger().warning(f'YAML ignored: {e}')
            return
        self.get_logger().info('motion_back.yaml loaded')

    def state_callback(self, msg):
        n = len(msg.name)
        if (n != len(self.joints) or set(msg.name) != set(self.joints)
                or len(msg.position) != n or not np.isfinite(msg.position).all()):
            return
        # 所有关节（包括 rod）的实际角度都参与重力计算。
        for name, q in zip(msg.name, msg.position):
            self.q[self.joints[name][0]] = q
        gravity = pin.computeGeneralizedGravity(self.model, self.data, self.q)
        targets, scales, kp, limit = self.params
        cmd = JointMITCommand()
        cmd.header.stamp = self.get_clock().now().to_msg()
        cmd.name = list(msg.name)
        cmd.position = [targets[name] for name in msg.name]
        cmd.velocity = [0.0] * n
        cmd.kp = [0.0] * n
        cmd.kd = [0.0] * n
        cmd.tff = []

        for name, q in zip(msg.name, msg.position):
            if self.types[name] == 'rod':
                # rod 只发送目标位置和速度，三个力矩参数均为零。
                cmd.tff.append(0.0)
            else:
                # 普通电机：重力补偿 + 限幅回弹力矩，不增加主动阻尼。
                tau_g = scales[name] * gravity[self.joints[name][1]]
                tau_back = np.clip(kp * (targets[name] - q), -limit, limit)
                cmd.tff.append(float(tau_g + tau_back))
        if np.isfinite(cmd.tff).all():
            self.pub.publish(cmd)


def main(args=None):
    rclpy.init(args=args)
    node = None
    try:
        node = MotionBackNode()
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        if node is not None:
            node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
