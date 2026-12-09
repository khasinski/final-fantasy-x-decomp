"""Resolve overlay and resident references at their retail EE addresses."""

import re
import subprocess
from pathlib import Path


def externals(obj):
    resident = {
        k: int(v, 16)
        for k, v in re.findall(
            r"^(\w+) = (0x\w+);", Path("config/symbol_addrs.txt").read_text(), re.M
        )
    }
    result = {}
    for line in subprocess.check_output(
        ["mipsel-linux-gnu-nm", "-u", obj], text=True
    ).splitlines():
        name = line.split()[-1]
        m = re.fullmatch(r"(?:D|func)_([A-Fa-f0-9]{8})", name)
        result[name] = int(m[1], 16) if m else resident[name]
    return result
