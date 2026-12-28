"""Rebuild the four-part Japanese Sphere Grid export and its tag bank."""
from itertools import islice
import struct

from tools import ee_demo_data, ee_demo_ppp


# T6_PrDef.pad4 as saved by the exporter, indexed by part and class.
DEFINITION_PADDING = (
    {3: 0x12, 4: 0x100, 5: 1, 7: 1},
    {4: 1},
    {0: 0x1D71730, 1: 0x1E1FF90, 3: 0x1E1F840, 5: 0x1F333B4, 6: 0x100},
    {1: 0, 2: 1, 4: 0x12},
)


def initializers(resolve, source):
    yield from ee_demo_ppp.particle_initializers(resolve, source, DEFINITION_PADDING, demo=False)

    # The original release has the two normal-size sets only.
    shapes = list(islice(ee_demo_data.tag_shapes(), 8))
    start = resolve("g_AbmapNodeHighlightShapeSmall") + 0x70
    offsets = [start + i * len(shape) for i, shape in enumerate(shapes)]
    yield ".data", resolve("g_AbmapActiveTags"), struct.pack("<8I", *offsets), "grid_tags"
    yield ".data", start, b"".join(shapes), "grid_tags"
