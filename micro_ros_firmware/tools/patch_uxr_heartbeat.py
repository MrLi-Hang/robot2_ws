#!/usr/bin/env python3
"""确保 Micro-XRCE-DDS-Client 的 output_reliable_stream.c 已修复 1ms 轮询心跳推迟缺陷。

上游实现把 next_heartbeat_timestamp = current_timestamp + MIN_HEARTBEAT_TIME_INTERVAL
放在 if/else if 之外，导致高频（如 1ms）轮询时心跳截止时刻被无限后推、永远不发
HEARTBEAT，可靠流一旦丢包就会永久卡死。本模块提供幂等的检测与就地修补函数，
供 refresh_microros_messages.py（构建前修补）和 check_microros_config.py（构建前/链接前门禁）共用。
"""

from __future__ import annotations

from pathlib import Path

RELATIVE_SOURCE = Path(
    "build/mcu/src/Micro-XRCE-DDS-Client/src/c/core/session/stream/output_reliable_stream.c"
)

OLD_BLOCK = """\
    if (0 > uxr_seq_num_cmp(stream->last_acknown, stream->last_sent))
    {
        if (0 == stream->next_heartbeat_tries)
        {
            stream->next_heartbeat_tries = 1;
        }
        else if (current_timestamp >= stream->next_heartbeat_timestamp)
        {
            stream->next_heartbeat_tries++;
            must_confirm = true;
        }

        stream->next_heartbeat_timestamp = current_timestamp + MIN_HEARTBEAT_TIME_INTERVAL;
    }
    else
    {
        stream->next_heartbeat_timestamp = INT64_MAX;
    }"""

NEW_BLOCK = """\
    if (0 > uxr_seq_num_cmp(stream->last_acknown, stream->last_sent))
    {
        if (0 == stream->next_heartbeat_tries)
        {
            stream->next_heartbeat_tries = 1;
            stream->next_heartbeat_timestamp = current_timestamp + MIN_HEARTBEAT_TIME_INTERVAL;
        }
        else if (current_timestamp >= stream->next_heartbeat_timestamp)
        {
            stream->next_heartbeat_tries++;
            must_confirm = true;
            stream->next_heartbeat_timestamp = current_timestamp + MIN_HEARTBEAT_TIME_INTERVAL;
        }
    }
    else
    {
        stream->next_heartbeat_timestamp = INT64_MAX;
        stream->next_heartbeat_tries = 0;
    }"""


def is_patched(source_path: Path) -> bool:
    if not source_path.exists():
        return False
    text = source_path.read_text(encoding="utf-8", errors="replace")
    return NEW_BLOCK in text and OLD_BLOCK not in text


def ensure_patched(source_path: Path) -> bool:
    """若未修补则就地修补；返回 True 表示本次改写了文件，False 表示此前已修补。"""
    text = source_path.read_text(encoding="utf-8")
    if NEW_BLOCK in text and OLD_BLOCK not in text:
        return False
    if OLD_BLOCK not in text:
        raise RuntimeError(
            f"无法在 {source_path} 中定位上游心跳逻辑，拒绝静默跳过。"
        )
    source_path.write_text(text.replace(OLD_BLOCK, NEW_BLOCK, 1), encoding="utf-8")
    return True
