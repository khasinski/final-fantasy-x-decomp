"""Rebuild the two localized Japanese menu shape banks from the PAL texture layouts."""
import struct
from typing import NamedTuple


# MenuShapeBank, MenuShape and MenuShapePart in ffx/types_menu.h.
PAL_BANKS = (0x321328, 0x322190, 0x323440)
PART = struct.Struct("<BBbb4H")


class Part(NamedTuple):
    u: int
    v: int
    dx: int
    dy: int
    width: int
    height: int
    flip_x: int = 0
    flip_y: int = 0

    def at(self, x, y):
        return self._replace(dx=x, dy=y)


def read_bank(source, index):
    base, data = source[".data"]
    start, stop = PAL_BANKS[index:index+2]
    raw = memoryview(data)[start-base:stop-base]
    count, = struct.unpack_from("<I", raw)
    if count != (85, 110)[index]:
        raise ValueError(f"Unexpected PAL shape count in bank {index}")
    offsets = struct.unpack_from(f"<{count}I", raw, 4)
    cursor = 4 + 4 * count
    shapes = []
    for offset in offsets:
        if offset != cursor:
            raise ValueError(f"Invalid shape offset in PAL bank {index}")
        parts, = struct.unpack_from("<I", raw, offset)
        cursor += 4 + parts * PART.size
        shapes.append([Part(*fields) for fields in PART.iter_unpack(raw[offset+4:cursor])])
    if ((cursor + 7) & ~7) != len(raw):
        raise ValueError(f"Invalid size of PAL shape bank {index}")
    return shapes


def pack_bank(shapes):
    """TOGetShapeFromBank reads byte offsets relative to the count word."""
    raw = bytearray(4 + 4 * len(shapes))
    struct.pack_into("<I", raw, 0, len(shapes))
    for index, parts in enumerate(shapes):
        struct.pack_into("<I", raw, 4 + 4 * index, len(raw))
        raw.extend(struct.pack("<I", len(parts)))
        for part in parts:
            raw.extend(PART.pack(*part))
    return raw


def first_sheet(shapes):
    # The standalone labels and their instances in composite shapes use
    # the same texture rectangles. The two rows at (160,0) and (208,16)
    # trade places between the Japanese and European sheets.
    shapes[35][0] = shapes[35][0]._replace(width=32)
    shapes[36][0], shapes[58][0] = shapes[58][0]._replace(width=48), shapes[36][0]
    shapes[37][0] = Part(128, 16, 0, 0, 32, 16)
    shapes[38][0] = Part(40, 168, 0, 0, 40, 16)
    shapes[39][0] = Part(152, 112, 0, 0, 104, 16)
    shapes[59][0] = shapes[59][0]._replace(width=88)
    shapes[14][0] = shapes[37][0].at(25, 4)
    shapes[52][1] = shapes[36][0].at(2, 2)
    shapes[52][2] = shapes[52][2]._replace(dx=39, width=40)
    short = shapes[36][0]._replace(width=32)
    shapes[61][2] = short.at(0, -12)
    shapes[62][-1] = shapes[38][0].at(-67, 3)
    shapes[63][14] = shapes[58][0].at(-22, -26)
    shapes[63][-2:] = [short.at(-104, -12), shapes[35][0].at(39, -14)]
    shapes[64][1] = shapes[59][0].at(28, 3)

    # A single tall rectangle replaces the split texture at v=240.
    top, bottom, icon = shapes[40]
    shapes[40] = [top._replace(height=top.height + bottom.height), icon]

    # Reuse the strip of 8-pixel tiles up to x=48, in drawing order.
    # All three variants in Japan end with a single 56-pixel cap.
    tiles = [part for part in shapes[15] if part.dx < 56]
    strip = [shapes[23][0].at(56, 11), *tiles]
    shapes[15] = strip
    shapes[66] = [*strip, shapes[66][-1]]
    shapes[67] = [shapes[67][0], *strip]
    shapes[68].insert(0, shapes[47][0].at(-94, 18))
    shapes[83][-1] = Part(96, 240, 32, 1, 32, 8)
    shapes[84][-1] = Part(96, 248, 31, 1, 32, 8)


def second_sheet(shapes):
    shapes[12][0] = shapes[12][0]._replace(width=88)
    label = shapes[22][0]._replace(width=72)
    shapes[22][0] = label
    shapes[15][-1] = label.at(20, 5)
    shapes[19][-2] = shapes[19][-2]._replace(dx=-1)
    shapes[19][-1] = label.at(-60, 5)
    shapes[24][-3] = shapes[24][-3]._replace(dx=7)
    shapes[24][-2] = shapes[19][-1]
    shapes[24][-1] = shapes[24][-1]._replace(dx=38, width=32)
    shapes[107][-1] = shapes[24][-1].at(31, 12)
    for index in (104, 105, 106):
        shapes[index][0] = shapes[index][0]._replace(width=48)

    # Three caption plates have common end pieces. Repeat the center tile
    # just far enough for the shorter labels and move the right edge with it.
    for index, repeats, caption in (
        (26, 2, Part(24, 160, -33, -17, 40, 16)),
        (27, 7, Part(64, 160, -34, -19, 80, 16)),
        (28, 5, Part(24, 144, -36, -18, 64, 16)),
    ):
        parts = shapes[index]
        left, tile, right = parts[0], parts[1], parts[-2]
        edge = tile.dx + repeats * tile.width
        middle = [tile.at(x, tile.dy) for x in range(tile.dx, edge, tile.width)]
        shapes[index] = [left, *middle, right.at(edge, right.dy), caption]


def initializers(resolve, source):
    for index, localize in enumerate((first_sheet, second_sheet)):
        shapes = read_bank(source, index)
        localize(shapes)
        raw = pack_bank(shapes)
        start = resolve(f"g_TOShapeBank{index}")
        if start + len(raw) != resolve(f"g_TOShapeBank{index+1}"):
            raise ValueError(f"Japanese shape bank {index} does not fill its assigned range")
        yield ".data", start, bytes(raw), "menu_shapes"
