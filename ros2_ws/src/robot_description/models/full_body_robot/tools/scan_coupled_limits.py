#!/usr/bin/env python3
"""Scan 37-joint 1D & 2D reachable collision-free workspaces for full_body_robot and update limits/URDFs."""

import argparse
from collections import deque
import json
import math
from pathlib import Path
import xml.etree.ElementTree as ET

import numpy as np
import yaml

from web_host.motion_simulation import load_mujoco
from robot_transmission.coupled_limits import CoupledLimits

MODEL_DIR = Path(__file__).resolve().parents[1]
MJCF_PATH = MODEL_DIR / 'mujoco/full_body_robot.xml'
MJCF_TORQUE_PATH = MODEL_DIR / 'mujoco/full_body_robot.torque.xml'
SIM_LIMITS_PATH = MODEL_DIR / 'config/simulation_limits.yaml'
PREVIEW_LIMITS_PATH = MODEL_DIR / 'config/motion_preview_limits.yaml'
COUPLED_LIMITS_PATH = MODEL_DIR / 'config/coupled_limits.yaml'
URDF_PATHS = (
    MODEL_DIR / 'urdf/full_body_robot.urdf',
    MODEL_DIR / 'urdf/full_body_robot.mapping.urdf',
)

GROUPS = {
    'waist': ['waist_pitch', 'waist_roll'],
    'hips': ['pelvis_roll', 'pelvis_pitch'],
    'left_shoulder': ['left_scapula_yaw', 'left_scapula_roll'],
    'right_shoulder': ['right_scapula_yaw', 'right_scapula_roll'],
    'left_wrist': ['left_wrist_pitch', 'left_wrist_roll'],
    'right_wrist': ['right_wrist_pitch', 'right_wrist_roll'],
}
MAX_DIRECT_RAD = math.radians(178.0)
MAX_DIFF_RAD = math.radians(90.0)
MAX_CRANK_RAD = math.radians(75.0)
STEP_RAD = math.radians(1.0)
CLEARANCE_RAD = math.radians(1.0)


def _bound_pair(entry):
    if isinstance(entry, dict):
        return float(entry['lower']), float(entry['upper'])
    return float(entry[0]), float(entry[1])


def _connected_zero_component(valid: np.ndarray, r_zero: int, c_zero: int) -> np.ndarray:
    """Keep only the 4-connected component containing (r_zero, c_zero)."""
    rows, cols = valid.shape
    keep = np.zeros_like(valid, dtype=bool)
    if not valid[r_zero, c_zero]:
        raise RuntimeError(f'Zero pose ({r_zero}, {c_zero}) is not reachable')
    queue = deque([(r_zero, c_zero)])
    keep[r_zero, c_zero] = True
    while queue:
        r, c = queue.popleft()
        for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1)):
            nr, nc = r + dr, c + dc
            if 0 <= nr < rows and 0 <= nc < cols and valid[nr, nc] and not keep[nr, nc]:
                keep[nr, nc] = True
                queue.append((nr, nc))
    return keep


def _update_urdf_limits(urdf_path: Path, joint_limits: dict[str, dict[str, float]]) -> None:
    tree = ET.parse(urdf_path)
    root = tree.getroot()
    for joint in root.findall('joint'):
        if joint.get('type') == 'fixed':
            continue
        jn = joint.get('name')
        if jn not in joint_limits:
            continue
        lim = joint.find('limit')
        if lim is not None:
            lim.set('lower', str(joint_limits[jn]['lower']))
            lim.set('upper', str(joint_limits[jn]['upper']))
    ET.indent(tree, space='  ')
    tree.write(urdf_path, encoding='utf-8', xml_declaration=False)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--pinocchio-limits', type=Path, default=None,
                        help='Optional JSON mapping joint_name -> [lower, upper] from Pinocchio 1D scan')
    args = parser.parse_args(argv)

    mujoco = load_mujoco()
    from robot_transmission.mujoco_positions import JointPositionTargets

    root = ET.parse(MJCF_PATH).getroot()
    cfg = json.loads(root.find("custom/text[@name='robot_sim_joint_position']").get('data'))
    cfg['coupled_limits'] = {}
    for jn in cfg['joint_limits']:
        cfg['joint_limits'][jn] = [-math.pi, math.pi]
    mj_model = mujoco.MjModel.from_xml_path(str(MJCF_PATH))
    for act_id in range(mj_model.nu):
        aname = mj_model.actuator(act_id).name
        if aname in cfg.get('flanges', {}):
            mj_model.actuator_ctrlrange[act_id] = [-math.pi, math.pi]
            mj_model.jnt_range[mj_model.actuator_trnid[act_id, 0]] = [-math.pi, math.pi]
    jpt = JointPositionTargets(mj_model, cfg)
    data = mujoco.MjData(mj_model)
    joint_list = list(jpt.joints)

    mj_t = mujoco.MjModel.from_xml_path(str(MJCF_TORQUE_PATH))
    data_t = mujoco.MjData(mj_t)
    t_qadr = {jn: int(mj_t.joint(jn).qposadr[0]) for jn in joint_list}

    raw_limits = yaml.safe_load(SIM_LIMITS_PATH.read_text(encoding='utf-8'))['joint_limits']
    if args.pinocchio_limits is not None:
        pin_raw = json.loads(args.pinocchio_limits.read_text(encoding='utf-8'))
        pin_limits = {name: _bound_pair(bound) for name, bound in pin_raw.items()}
    else:
        pin_limits = {name: _bound_pair(bound) for name, bound in raw_limits.items()}

    coupled_joint_names = {jn for pair in GROUPS.values() for jn in pair}
    joint_limits: dict[str, dict[str, float]] = {}

    # 1. Scan 25 direct-drive joints (MuJoCo self-collision intersected with Pinocchio native-mesh limits)
    for jn in joint_list:
        if jn in coupled_joint_names:
            continue
        qadr = t_qadr[jn]
        p_lo, p_hi = pin_limits.get(jn, (-MAX_DIRECT_RAD, MAX_DIRECT_RAD))
        mj_bounds = []
        for sgn in (-1.0, 1.0):
            last_free = 0.0
            ang = STEP_RAD
            hit = False
            while ang <= MAX_DIRECT_RAD + 1e-9:
                cur = min(ang, MAX_DIRECT_RAD)
                data_t.qpos[:] = 0.0
                data_t.qpos[qadr] = sgn * cur
                mujoco.mj_forward(mj_t, data_t)
                if data_t.ncon > 0:
                    hit = True
                    break
                last_free = cur
                ang += STEP_RAD
            bound = max(0.0, last_free - CLEARANCE_RAD) if hit else MAX_DIRECT_RAD
            mj_bounds.append(sgn * bound)
        lo = max(p_lo, mj_bounds[0], -MAX_DIRECT_RAD)
        hi = min(p_hi, mj_bounds[1], MAX_DIRECT_RAD)
        joint_limits[jn] = {'lower': round(float(lo), 6), 'upper': round(float(hi), 6)}

    # 2. Scan 6 differential groups (closed-loop reachability + |crank| <= 75 deg + self-collision)
    base_q = np.zeros(len(joint_list), dtype=float)
    coupled_limits = {}
    flange_limits = {}
    flange_qadr = {
        mj_model.joint(mj_model.actuator_trnid[act, 0]).name: mj_model.jnt_qposadr[mj_model.actuator_trnid[act, 0]]
        for act in jpt.rods
    }

    for gname, (j0, j1) in GROUPS.items():
        idx0, idx1 = joint_list.index(j0), joint_list.index(j1)
        p0_lo, p0_hi = pin_limits.get(j0, (-MAX_DIFF_RAD, MAX_DIFF_RAD))
        p1_lo, p1_hi = pin_limits.get(j1, (-MAX_DIFF_RAD, MAX_DIFF_RAD))
        lo0, hi0 = max(-MAX_DIFF_RAD, p0_lo), min(MAX_DIFF_RAD, p0_hi)
        lo1, hi1 = max(-MAX_DIFF_RAD, p1_lo), min(MAX_DIFF_RAD, p1_hi)

        k0_min, k0_max = math.ceil(lo0 / STEP_RAD), math.floor(hi0 / STEP_RAD)
        k1_min, k1_max = math.ceil(lo1 / STEP_RAD), math.floor(hi1 / STEP_RAD)
        v0 = np.array([k * STEP_RAD for k in range(k0_min, k0_max + 1)], dtype=float)
        v1 = np.array([k * STEP_RAD for k in range(k1_min, k1_max + 1)], dtype=float)
        r_zero, c_zero = -k0_min, -k1_min

        group_flanges = {fn: adr for fn, adr in flange_qadr.items() if fn.startswith(f'{gname}_')}
        flange_vals = {fn: [] for fn in group_flanges}

        valid = np.zeros((len(v0), len(v1)), dtype=bool)
        qadr0, qadr1 = t_qadr[j0], t_qadr[j1]
        for r, a in enumerate(v0):
            for c, b in enumerate(v1):
                q = base_q.copy()
                q[idx0], q[idx1] = a, b
                try:
                    jpt.set_configuration(data, q)
                except ValueError:
                    continue
                if any(abs(float(data.qpos[adr])) > MAX_CRANK_RAD for adr in group_flanges.values()):
                    continue
                data_t.qpos[:] = 0.0
                data_t.qpos[qadr0] = a
                data_t.qpos[qadr1] = b
                mujoco.mj_forward(mj_t, data_t)
                if data_t.ncon > 0:
                    continue
                valid[r, c] = True
                for fn, adr in group_flanges.items():
                    flange_vals[fn].append(float(data.qpos[adr]))

        keep = _connected_zero_component(valid, r_zero, c_zero)
        rs, cs = np.where(keep)
        r0, r1 = int(rs.min()), int(rs.max())
        c0, c1 = int(cs.min()), int(cs.max())
        trimmed = keep[r0:r1 + 1, c0:c1 + 1]

        coupled_limits[gname] = {
            'joints': [j0, j1],
            'lower': [float(v0[r0]), float(v1[c0])],
            'step': float(STEP_RAD),
            'valid_rows': [''.join('1' if cell else '0' for cell in row) for row in trimmed],
        }
        joint_limits[j0] = {
            'lower': round(float(v0[r0]), 6),
            'upper': round(float(v0[r1]), 6),
        }
        joint_limits[j1] = {
            'lower': round(float(v1[c0]), 6),
            'upper': round(float(v1[c1]), 6),
        }
        for fn, vals in flange_vals.items():
            f_lo = min(0.0, min(vals) - 0.02)
            f_hi = max(0.0, max(vals) + 0.02)
            flange_limits[fn] = {'lower': round(f_lo, 6), 'upper': round(f_hi, 6)}
        print(
            f'{gname:15s} {j0}=[{math.degrees(v0[r0]):+.1f}°, {math.degrees(v0[r1]):+.1f}°] '
            f'{j1}=[{math.degrees(v1[c0]):+.1f}°, {math.degrees(v1[c1]):+.1f}°] '
            f'grid={trimmed.shape[0]}x{trimmed.shape[1]} valid={int(trimmed.sum())}'
        )

    ordered_limits = {jn: joint_limits[jn] for jn in joint_list}
    CoupledLimits(coupled_limits, list(ordered_limits)).validate(dict.fromkeys(ordered_limits, 0.0))

    payload = {
        'joint_limits': ordered_limits,
        'coupled_limits': coupled_limits,
        'flange_limits': flange_limits,
    }
    dumped = yaml.safe_dump(payload, sort_keys=False)
    SIM_LIMITS_PATH.write_text(dumped, encoding='utf-8')
    PREVIEW_LIMITS_PATH.write_text(dumped, encoding='utf-8')
    COUPLED_LIMITS_PATH.write_text(
        '# 真机耦合工作空间限位（来自称重版三维碰撞最宽松包络）。\n' + dumped,
        encoding='utf-8',
    )
    for upath in URDF_PATHS:
        _update_urdf_limits(upath, ordered_limits)
    print('Updated simulation_limits.yaml, motion_preview_limits.yaml, coupled_limits.yaml, and URDFs')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
