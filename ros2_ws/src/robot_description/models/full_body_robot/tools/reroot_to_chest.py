#!/usr/bin/env python3
"""Re-root full_body_robot URDFs from Base_link to chest (waist_roll), matching robot_ws reference."""
from __future__ import annotations

from copy import deepcopy
import hashlib
import math
from pathlib import Path
import struct
import xml.etree.ElementTree as ET

import numpy as np
from scipy.spatial.transform import Rotation

MODEL = Path(__file__).resolve().parents[1]
REPO_SRC = MODEL.parents[2]
URDF_MAIN = MODEL / 'urdf/full_body_robot.urdf'
URDF_TARGETS = [
    MODEL / 'urdf/full_body_robot.urdf',
    MODEL / 'urdf/full_body_robot.mapping.urdf',
    MODEL / 'urdf/full_body_robot.standing.urdf',
]
GENERIC_PROFILES = REPO_SRC / 'bvh_broadcaster/config/generic_profiles.yaml'


def _parse_origin(el: ET.Element | None) -> tuple[np.ndarray, Rotation]:
    if el is None:
        return np.zeros(3), Rotation.identity()
    xyz = np.fromstring(el.get('xyz', '0 0 0'), sep=' ')
    rpy = np.fromstring(el.get('rpy', '0 0 0'), sep=' ')
    return xyz, Rotation.from_euler('xyz', rpy, degrees=False)


def _fmt(values) -> str:
    return ' '.join(f'{float(v):.12g}' for v in values)


def _read_stl_min_z(stl_path: Path, rotation: np.ndarray, translation: np.ndarray) -> float:
    data = stl_path.read_bytes()
    if len(data) < 84:
        raise ValueError(f'Invalid binary STL: {stl_path}')
    tri_count = struct.unpack_from('<I', data, 80)[0]
    expected = 84 + tri_count * 50
    if len(data) != expected:
        raise ValueError(f'Non-binary or corrupt STL ({len(data)} != {expected}): {stl_path}')
    dt = np.dtype([('n', '<f4', 3), ('v', '<f4', (3, 3)), ('attr', '<u2')])
    recs = np.frombuffer(data, dtype=dt, offset=84, count=tri_count)
    pts = recs['v'].reshape(-1, 3).astype(np.float64)
    world_z = pts @ rotation[2, :] + translation[2]
    return float(world_z.min())


def _compute_world_frames(root: ET.Element) -> dict[str, tuple[np.ndarray, Rotation]]:
    by_parent: dict[str, list[ET.Element]] = {}
    for j in root.findall('joint'):
        by_parent.setdefault(j.find('parent').get('link'), []).append(j)
    frames: dict[str, tuple[np.ndarray, Rotation]] = {'Base_link': (np.zeros(3), Rotation.identity())}
    stack = ['Base_link']
    while stack:
        p = stack.pop()
        p_pos, p_rot = frames[p]
        for j in by_parent.get(p, []):
            c = j.find('child').get('link')
            pos, rot = _parse_origin(j.find('origin'))
            frames[c] = (p_pos + p_rot.apply(pos), p_rot * rot)
            stack.append(c)
    return frames


def _reverse_with_axis_frame(
    root: ET.Element,
    joints_by_name: dict[str, ET.Element],
    joint_name: str,
    parent_after: str,
    child_after: str,
    axis_frame_name: str | None,
) -> None:
    j = joints_by_name[joint_name]
    t_old, r_old = _parse_origin(j.find('origin'))
    ax_old = np.fromstring(j.find('axis').get('xyz'), sep=' ')
    ax_old = ax_old / np.linalg.norm(ax_old)

    r_inv = r_old.inv()
    ax_new = -r_old.apply(ax_old)
    ax_new = ax_new / np.linalg.norm(ax_new)
    rpy_inv = r_inv.as_euler('xyz', degrees=False)

    if axis_frame_name is None:
        if np.linalg.norm(t_old) > 1e-12:
            raise ValueError(f'{joint_name} has non-zero translation {t_old}; requires axis_frame')
        j.find('parent').set('link', parent_after)
        j.find('child').set('link', child_after)
        j.find('origin').set('xyz', _fmt(-r_inv.apply(t_old)))
        j.find('origin').set('rpy', _fmt(rpy_inv))
        j.find('axis').set('xyz', _fmt(ax_new))
        return

    # Insert massless axis frame between revolute joint and child_after link
    link_el = ET.Element('link', name=axis_frame_name)
    links = root.findall('link')
    insert_idx = list(root).index(links[-1]) + 1
    root.insert(insert_idx, link_el)

    j.find('parent').set('link', parent_after)
    j.find('child').set('link', axis_frame_name)
    j.find('origin').set('xyz', '0 0 0')
    j.find('origin').set('rpy', _fmt(rpy_inv))
    j.find('axis').set('xyz', _fmt(ax_new))

    fixed_j = ET.Element('joint', name=f'{joint_name}_axis_to_link', type='fixed')
    ET.SubElement(fixed_j, 'parent', link=axis_frame_name)
    ET.SubElement(fixed_j, 'child', link=child_after)
    ET.SubElement(fixed_j, 'origin', xyz=_fmt(-t_old), rpy='0 0 0')
    root.insert(list(root).index(j) + 1, fixed_j)


def main() -> int:
    old_sha = hashlib.sha256(URDF_MAIN.read_bytes()).hexdigest()
    tree = ET.parse(URDF_MAIN)
    root = tree.getroot()

    if root.find("link[@name='world']") is not None and root.find("joint[@name='world_to_waist_roll']") is not None:
        print('full_body_robot.urdf is already rooted at world -> waist_roll; nothing to do.')
        return 0

    joints_by_name = {j.get('name'): j for j in root.findall('joint')}
    links_by_name = {l.get('name'): l for l in root.findall('link')}
    for jn, expected_parent, expected_child in (
        ('waist_yaw', 'Base_link', 'waist_yaw'),
        ('waist_pitch', 'waist_yaw', 'waist_pitch'),
        ('waist_roll', 'waist_pitch', 'waist_roll'),
    ):
        j = joints_by_name.get(jn)
        if j is None or j.find('parent').get('link') != expected_parent or j.find('child').get('link') != expected_child:
            raise ValueError(f'Unexpected {jn} topology; expected {expected_parent} -> {expected_child}')

    # Compute world poses & foot lift so lowest foot visual vertex sits at Z = 0
    frames = _compute_world_frames(root)
    foot_min_z = float('inf')
    for foot in ('left_ankle_roll', 'right_ankle_roll'):
        l_pos, l_rot = frames[foot]
        for vis in links_by_name[foot].findall('visual'):
            mesh_el = vis.find('geometry/mesh')
            if mesh_el is None:
                continue
            rel = mesh_el.get('filename').split('models/full_body_robot/')[-1]
            v_pos, v_rot = _parse_origin(vis.find('origin'))
            w_rot = (l_rot * v_rot).as_matrix()
            w_pos = l_pos + l_rot.apply(v_pos)
            foot_min_z = min(foot_min_z, _read_stl_min_z(MODEL / rel, w_rot, w_pos))
    lift_z = -foot_min_z if math.isfinite(foot_min_z) else 0.0

    wr_pos, wr_rot = frames['waist_roll']
    world_to_wr_pos = wr_pos + np.array([0.0, 0.0, lift_z])
    world_to_wr_rpy = wr_rot.as_euler('xyz', degrees=False)

    # Reverse waist_roll -> waist_pitch -> waist_yaw -> Base_link
    _reverse_with_axis_frame(root, joints_by_name, 'waist_roll', 'waist_roll', 'waist_pitch', None)
    _reverse_with_axis_frame(root, joints_by_name, 'waist_pitch', 'waist_pitch', 'waist_yaw', 'waist_pitch_axis_frame')
    _reverse_with_axis_frame(root, joints_by_name, 'waist_yaw', 'waist_yaw', 'Base_link', 'waist_yaw_axis_frame')

    # Add world link and world_to_waist_roll fixed joint at the top
    world_link = ET.Element('link', name='world')
    world_joint = ET.Element('joint', name='world_to_waist_roll', type='fixed')
    ET.SubElement(world_joint, 'parent', link='world')
    ET.SubElement(world_joint, 'child', link='waist_roll')
    ET.SubElement(world_joint, 'origin', xyz=_fmt(world_to_wr_pos), rpy=_fmt(world_to_wr_rpy))
    root.insert(0, world_link)
    first_joint_idx = list(root).index(root.find('joint'))
    root.insert(first_joint_idx, world_joint)

    ET.indent(tree, space='  ')
    for target in URDF_TARGETS:
        deepcopy(tree).write(target, encoding='utf-8', xml_declaration=False)

    new_sha = hashlib.sha256(URDF_MAIN.read_bytes()).hexdigest()
    gp_text = GENERIC_PROFILES.read_text(encoding='utf-8')
    if old_sha in gp_text:
        GENERIC_PROFILES.write_text(gp_text.replace(old_sha, new_sha), encoding='utf-8')
        print(f'Updated generic_profiles.yaml sha256: {old_sha[:12]} -> {new_sha[:12]}')
    else:
        print(f'Note: old sha256 {old_sha[:12]} not found in generic_profiles.yaml; new sha256={new_sha}')

    print(f'Re-rooted full_body_robot to waist_roll (lift_z={lift_z:.6f} m, world_to_waist_roll xyz={_fmt(world_to_wr_pos)})')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
