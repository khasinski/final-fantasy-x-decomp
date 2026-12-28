"""Pointer evidence for generated PAL blob inputs, before assembly."""
from functools import lru_cache
import json
from pathlib import Path
import re

from tools.target_image import pointer_sites

POINTERS = Path("config/ee_data/pal_pointers.tsv")
CALLBACKS = Path("config/pal_callbacks.json")
# Splat includes the little-endian bytes of each guessed .word in its comment.
# Exclude constants, multiword directives and every compiler-owned input.
WORD = re.compile(r"(/\* [0-9A-F]+ ([0-9A-F]{8}) ([0-9A-F]{8}) \*/\s*\.word )"
                  r"[a-zA-Z_.$][\w.$]*(?: [+-] 0x[\da-fA-F]+)?$", re.M)


@lru_cache(maxsize=1)
def fields():
    names = json.loads(CALLBACKS.read_bytes())
    return dict(pointer_sites(POINTERS)).keys() | {
        int(base, 0) + 4*i for base, slots in names.items()
        for i, name in enumerate(slots) if name
    }


def preserve_words(text):
    """Only make the assembler relocate documented pointer slots in raw data."""
    def resolve(match):
        value = int.from_bytes(bytes.fromhex(match[3]), "little")
        if not 0x1000c8 <= value <= 0x7953e8 or int(match[2], 16) in fields():
            return match[0]
        return f"{match[1]}0x{value:08X}"

    return WORD.sub(resolve, text)
