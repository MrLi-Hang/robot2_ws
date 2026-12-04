from pathlib import Path
import time
import xml.etree.ElementTree as ET
import numpy as np
import yaml
import mujoco
import mujoco.viewer
import rclpy
from rclpy.node import Node
from sensor_msgs.msg import JointState
from robot_interfaces.msg import JointMITCommand


class MujocoNode(Node):
    def __init__(self):
        super().__init__('mujoco_node')
        root = Path(__file__).resolve().parents[1]
        if not (root / 'models').is_dir():
            root = Path.home() / 'work/robot_ws/src/robot_sim'
        path = root / 'models/complete_robot.xml'
        self.path = root / 'config/motion_back.yaml'
        self.model = mujoco.MjModel.from_xml_path(str(path))
        self.data = mujoco.MjData(self.model)
        ids = self.model.actuator_trnid[:, 0]
        self.names = [self.model.joint(int(j)).name for j in ids]
        self.q_ids = self.model.jnt_qposadr[ids]
        self.v_ids = self.model.jnt_dofadr[ids]
        self.name_to_id = {n: i for i, n in enumerate(self.names)}
        types = {m.get('joint'): m.get('class') for m in ET.parse(path).findall('./actuator/motor')}
        if set(types) != set(self.names) or len(self.names) != len(self.name_to_id):
            raise ValueError('Invalid actuator mapping')
        self.rod = np.array([types[n] == 'rod' for n in self.names])

        # MIT 参数量程及电机最终输出力矩限制。
        cfg = yaml.safe_load(self.path.read_text(encoding='utf-8'))
        fields = ('position', 'velocity', 'kp', 'kd', 'tff')
        self.cmd_max = np.array([[cfg['mit_limits'][types[n]][f] for f in fields]
                                 for n in self.names], dtype=float)
        if not np.isfinite(self.cmd_max).all() or (self.cmd_max <= 0).any():
            raise ValueError('Invalid MIT limits')
        self.cmd_min = -self.cmd_max.copy()
        self.cmd_min[:, 2:4] = 0.0
        self.tau_min = self.model.actuator_ctrlrange[:, 0]
        self.tau_max = self.model.actuator_ctrlrange[:, 1]
        self.rod_gains = self.last_text = None
        self.load_rod_gains()
        self.timer = self.create_timer(0.5, self.load_rod_gains)

        # 保持原来的 1ms 控制周期、200Hz 状态发布、50Hz Viewer 刷新。
        loop = cfg['loop']
        self.period = float(loop['control_period'])
        self.timeout = float(loop['command_timeout'])
        self.state_divider = int(loop['state_divider'])
        self.viewer_divider = int(loop['viewer_divider'])
        if (not np.isfinite([self.period, self.timeout]).all()
                or min(self.period, self.timeout, self.state_divider, self.viewer_divider) <= 0
                or self.state_divider != loop['state_divider']
                or self.viewer_divider != loop['viewer_divider']):
            raise ValueError('Invalid loop configuration')
        self.steps = round(self.period / self.model.opt.timestep)
        if self.steps < 1 or abs(self.steps * self.model.opt.timestep - self.period) > 1e-10:
            raise ValueError('control_period must be a multiple of the model timestep')
        self.cmd = np.zeros((len(self.names), 5))
        self.active = np.zeros(len(self.names), dtype=bool)
        self.last_cmd = None
        self.pub = self.create_publisher(JointState, '/joint_states', 1)
        self.sub = self.create_subscription(JointMITCommand, '/joint_commands', self.command_callback, 1)
        mujoco.mj_forward(self.model, self.data)
        self.get_logger().info(f'MuJoCo ready: {len(self.names)} joints, {self.rod.sum()} rod')

    def load_rod_gains(self):
        # rod 增益支持热加载，普通电机不受影响。
        try:
            text = self.path.read_text(encoding='utf-8')
            if text == self.last_text:
                return
            self.last_text = text
            c = yaml.safe_load(text)['rod']
            gains = np.array([c['kp'], c['kd']], dtype=float)
            if (not np.isfinite(gains).all() or (gains < 0).any()
                    or (gains > self.cmd_max[self.rod, 2:4]).any()):
                raise ValueError('Invalid rod kp/kd')
        except (OSError, ValueError, TypeError, KeyError, OverflowError, yaml.YAMLError) as e:
            if self.rod_gains is None:
                raise RuntimeError(f'Invalid rod YAML: {e}') from e
            self.get_logger().warning(f'YAML ignored: {e}')
            return
        if self.rod_gains is None or not np.array_equal(self.rod_gains, gains):
            self.rod_gains = gains
            self.get_logger().info(f'rod kp={gains[0]}, kd={gains[1]}')

    def command_callback(self, msg):
        fields = [msg.position, msg.velocity, msg.kp, msg.kd, msg.tff]
        n = len(msg.name)
        if (not n or any(len(f) != n for f in fields) or len(set(msg.name)) != n
                or any(name not in self.name_to_id for name in msg.name)):
            return
        ids = [self.name_to_id[name] for name in msg.name]
        values = np.column_stack(fields)
        if not np.isfinite(values).all():
            return
        self.cmd.fill(0.0)
        self.active[:] = False
        self.active[ids] = True
        self.cmd[ids] = np.clip(values, self.cmd_min[ids], self.cmd_max[ids])
        self.last_cmd = time.monotonic()

    def mit_control(self):
        q = self.data.qpos[self.q_ids]
        v = self.data.qvel[self.v_ids]
        qd, vd, kp, kd, tff = self.cmd.T.copy()

        # 48lite、58lite 直接使用上层的五个 MIT 参数。
        # rod 使用上层位置、速度，Kp/Kd 改为底层固定值，Tff=0。
        mask = self.rod & self.active
        kp[mask], kd[mask] = self.rod_gains
        tff[mask] = 0.0
        tau = kp * (qd - q) + kd * (vd - v) + tff
        tau[~self.active] = 0.0
        self.data.ctrl[:] = np.clip(tau, self.tau_min, self.tau_max)

    def publish_state(self):
        msg = JointState()
        msg.header.stamp = self.get_clock().now().to_msg()
        msg.name = self.names
        msg.position = self.data.qpos[self.q_ids].tolist()
        msg.velocity = self.data.qvel[self.v_ids].tolist()
        msg.effort = self.data.qfrc_actuator[self.v_ids].tolist()
        self.pub.publish(msg)

    def run(self):
        count = 0
        with mujoco.viewer.launch_passive(self.model, self.data) as viewer:
            next_time = time.monotonic()
            while rclpy.ok() and viewer.is_running():
                rclpy.spin_once(self, timeout_sec=0)
                if self.last_cmd is not None and time.monotonic() - self.last_cmd < self.timeout:
                    self.mit_control()
                    old_time = self.data.time
                    mujoco.mj_step(self.model, self.data, nstep=self.steps)
                    if (not np.isfinite(self.data.qacc).all()
                            or abs(self.data.time - old_time - self.steps * self.model.opt.timestep) > 1e-8):
                        raise RuntimeError('Simulation unstable')
                elif self.data.ctrl.any():
                    # 指令超时：清零输出并暂停仿真。
                    self.data.ctrl[:] = 0.0
                    mujoco.mj_forward(self.model, self.data)
                if count % self.state_divider == 0:
                    self.publish_state()
                if count % self.viewer_divider == 0:
                    viewer.sync(state_only=True)
                count += 1
                next_time += self.period
                delay = next_time - time.monotonic()
                if delay > 0:
                    time.sleep(delay)
                elif delay < -self.period:
                    next_time = time.monotonic()


def main(args=None):
    rclpy.init(args=args)
    node = None
    try:
        node = MujocoNode()
        node.run()
    except KeyboardInterrupt:
        pass
    finally:
        if node is not None:
            node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
