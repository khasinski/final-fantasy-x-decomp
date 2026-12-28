"""Find changes of length inside an EE function for the review report only."""
from difflib import SequenceMatcher
import struct

from tools.port_units import word

# Bound the quadratic worst case on repetitive code and avoid scanning far
# into the next function when no following symbol has been identified.
MAX_BODY = 16384
MAX_GROWTH = 512
MIN_RUN = 4


def block_window(size):
    return size + min(MAX_GROWTH, size // 8 * 4)


def aligned_blocks(code, target, masks, branch, anchors=()):
    """Align in instruction units. The start is fixed, the end is provisional."""
    if not 48 <= len(code) <= MAX_BODY or len(target) < 32:
        return None
    target = target[:block_window(len(code))]
    if len(code) % 4 or len(target) % 4:
        return None

    # Target words have no REL records. Use a coarse key to find candidate
    # runs, then check each pair using only the actual source relocation mask.
    relocated = {word(code, i) >> 16 for i, mask in masks.items() if mask == 0xffff}

    def tokens(data):
        for x, in struct.iter_unpack("<I", data):
            if x >> 26 in (2, 3):
                yield x & 0xfc000000
            elif x >> 16 in relocated or branch(x):
                yield x & 0xffff0000
            else:
                yield x

    a, b = list(tokens(code)), list(tokens(target))
    # A repeated epilogue or loop can give two equally plausible ranges.
    # Require unique instruction context on each side of a gap.
    packed_a = struct.pack(f"<{len(a)}I", *a)
    packed_b = struct.pack(f"<{len(b)}I", *b)
    runs = []
    for i, j, length in SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks():
        start = 0
        for k in range(length + 1):
            if k < length:
                off = (i + k) * 4
                x, y = word(code, off), word(target, (j + k) * 4)
                mask = masks.get(off, 0xffff if branch(x) else 0)
                if not (x ^ y) & ~mask:
                    continue
            if k - start >= MIN_RUN and len(set(a[i+start:i+k])) >= 3:
                context = packed_a[4*(i+start):4*(i+k)]
                if (packed_a.find(context) == packed_a.rfind(context)
                        and packed_b.find(context) == packed_b.rfind(context)):
                    runs.append((i + start, j + start, k - start))
            start = k + 1
    if len(runs) < 2:
        return None
    first, last = runs[0], runs[-1]
    if first[0] != first[1] or first[0] > 6 or last[0] + last[2] != len(a):
        return None
    end = last[1] + last[2]
    matched = sum(length for _, _, length in runs)
    if matched * 5 < max(len(a), end) * 3:
        return None
    # Every unique sequence used to infer the start must agree with the
    # alignment, including those after a change of displacement.
    for off, hit in anchors:
        if not any(off - 4*i == hit - 4*j and 4*i <= off <= 4*(i + length) - 16
                   for i, j, length in runs):
            return None

    edits = []
    for (i, j, length), (next_i, next_j, _) in zip(runs, runs[1:]):
        p, q = i + length, j + length
        old, new = next_i - p, next_j - q
        if old == new:
            continue
        kind = "insert" if not old else "delete" if not new else "replace"
        edits.append(dict(kind=kind, compiled_offset=hex(p*4), target_offset=hex(q*4),
                          compiled_bytes=old*4, target_bytes=new*4))
    if not edits:
        return None
    return dict(target_bytes=end*4, aligned_words=matched, blocks=edits)
