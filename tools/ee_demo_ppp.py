"""Rebuild early Sphere Grid particle files from the six-part PAL export."""
import struct


PAL_HEAP = 0x327970

# Exported words at +8 of T6_PrDef, keyed by part and class index.
# These values survive in pad4 on disk. The runtime never dereferences them.
DEFINITION_PADDING = (
    {3: 0x805B5B5B, 5: 0x1E1D130, 6: 0x1D5B2A0, 7: 1},
    {0: 1, 1: 1, 2: 1, 5: 1},
    {2: 9, 3: -1, 4: 1, 5: 0x1D7A394, 6: 1, 7: -1},
    {0: 0x1E0EBEC, 1: 0, 2: 0x1CB1498, 3: 0x1CB1438, 4: 0x1CB1468},
    {5: 1, 6: 0x1D5A4D0},
)


def initializers(resolve, source):
    yield from particle_initializers(resolve, source, DEFINITION_PADDING, demo=True)


def particle_initializers(resolve, source, padding, *, demo):
    """Use HeapCfg-relative offsets, as in _pppInitData and _pppInitPdt."""
    heap = resolve("g_AbmapPppHeapCfg")
    origin, data = source[".data"]
    pal = memoryview(data)[PAL_HEAP - origin:]

    def word(offset):
        return struct.unpack_from("<I", pal, offset)[0]

    def emit(offset, *values):
        raw = struct.pack(f"<{len(values)}I", *(v & 0xFFFFFFFF for v in values))
        return ".data", heap + offset, raw, "grid_particles"

    # Each part has one scale vector before the offset table. The program
    # bodies keep their internal offsets, including their class lists.
    old_parts, old_res, old_anim, old_groups = struct.unpack_from("<4I", pal, 0x10)
    count = len(padding)
    if struct.unpack_from("<H", pal, 6)[0] != 6:
        raise ValueError("Expected the six-part PAL Sphere Grid particle file")
    parts = 0x20 + 16 * count
    programs = struct.unpack_from(f"<{count}I", pal, old_parts)
    first = (parts + 4 * count + 15) & -16
    moved = [first + program - programs[0] for program in programs]
    yield emit(parts, *moved)

    def jp_operators(part, offset, entries, stride):
        # JP predates operator 29. Both callbacks and T6_PrEnt.ops
        # index the same operation table.
        for pos in range(offset, offset + entries * stride, stride):
            op = word(programs[part] + pos)
            if op == 29:
                raise ValueError("Missing JP particle operator")
            if op > 29:
                yield emit(moved[part] + pos, op - 1)

    for part, program in enumerate(programs):
        if not demo:
            callbacks = word(program + 8)
            yield from jp_operators(part, callbacks + 4, word(program + callbacks), 4)
        classes = word(program + 12)
        class_count = word(program + classes)
        for index in range(class_count):
            node = word(program + classes + 4 * (index + 1))
            dst = moved[part] + node
            if index in padding[part]:
                yield emit(dst + 8, padding[part][index])
            if not demo:
                entries = struct.unpack_from("<H", pal, program + node + 38)[0]
                yield from jp_operators(part, node + 40, entries, 16)
            elif part == 0:
                # The original skipAfterFrame bit is preserved.
                flags = word(program + node + 12) | 2
                yield emit(dst + 12, flags | (16 if index < 3 else 0))
            elif part == 4 and index in (0, 9):
                # The two property slots at indices 14 and 15 traded places.
                slot = word(program + node + 4) + 14 * 4
                yield emit(moved[part] + slot, word(program + slot + 4), word(program + slot))

    # The first resource has vertices only. Align the remaining OMD models
    # after that array of three signed 16-bit coordinates per vertex.
    last_classes = word(programs[-1] + 12)
    res = moved[-1] + last_classes + 4 * (1 + word(programs[-1] + last_classes))
    resource_count, animation_count = struct.unpack_from("<HH", pal, 8)
    animation_count = min(animation_count, count)
    points = res + resource_count * 32
    first_model = (points + word(old_res) * 6 + 15) & -16
    shift = word(old_res + 32 + 28) - first_model
    yield emit(res + 20, points)
    for index in range(1, resource_count):
        entry = old_res + 32 * index
        vertices, normals, shape = struct.unpack_from("<III", pal, entry + 20)
        yield emit(res + 32 * index + 20, vertices - shift, normals - shift, shape - shift)
        if demo and struct.unpack_from("<H", pal, shape + 22)[0] == 0x48:
            yield emit(shape - shift + 24, index)  # OmdH.res[0]

    anim = old_anim - shift
    yield emit(anim, *(word(old_anim + i * 4) - shift for i in range(animation_count)))
    # JP omits the last animation, so its group table takes that space.
    groups = (old_groups if demo else word(old_anim + animation_count * 4)) - shift
    indices = groups + 8 * count
    for i in range(count):
        desc = word(old_groups + 8 * i)
        yield emit(groups + 8 * i, desc, indices)
        indices += 2 * (desc >> 16)

    # The VIF DIRECT count is in complete quadwords including the prefix.
    # The following model starts after the aligned data and a prefix slot.
    qwords = (indices + 4) // 16
    if heap + ((indices + 15) & -16) + 16 != resolve("g_AbmapCursorRingModel"):
        raise ValueError("Unexpected Sphere Grid particle file size")
    yield emit(-4, 0x50000000 | qwords)
    yield emit(0, word(0), count | (count << 16), resource_count | (animation_count << 16),
               count, parts, res, anim, groups)
