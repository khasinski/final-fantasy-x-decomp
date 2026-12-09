"""Check all particle-start messages from the eight 09114:D258 controller states."""
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import struct
import tempfile

spec = spec_from_file_location("d258_resources", Path(__file__).resolve().parents[1] / "check_resources/check.py")
fixtures = module_from_spec(spec)
spec.loader.exec_module(fixtures)
BASE, ENTRY, ROOT = fixtures.BASE, fixtures.ENTRY, fixtures.ROOT
rebuild, trace_state = fixtures.rebuild, fixtures.trace_state
SIZES = {BASE + 0x1c790: 6}


def constructor(raw):

    def word(pc):
        return struct.unpack_from('<I', raw, pc)[0]
    # Follow the wrapper through both program and initial-vector lookups.
    instructions = {
        0x1c7bc: 0x0c6c72dc,                     # jal 01b1cb70
        0x1cbac: 0x8e030008, 0x1cbb0: 0xac430050, # transform -> object+0x50
        0x1cbb8: 0x8e030010, 0x1cbbc: 0xac430054, # data -> object+0x54
        0x1cbe8: 0x8e03000c, 0x1cbec: 0x8e040014, # definitions and program index
        0x1cbf4: 0x00052080, 0x1cbf8: 0x8c650010, # index*4 and definitions->programs
        0x1cbfc: 0x00851821, 0x1cc08: 0x8c660000, 0x1cc10: 0x0c099d96,
        0x1cc18: 0x8e020014, 0x1cc20: 0x00031100, # index*16
        0x1cc24: 0x24430020, 0x1cc28: 0x8e02000c, 0x1cc2c: 0x00431821,
        0x1cc38: 0x24620020, 0x1cc44: 0x0c0b742c, # copy vector to object+0x20
        0x1cc58: 0xac4000e0,
    }
    for pc, expected in instructions.items():
        assert word(pc) == expected, hex(pc)


if __name__ == '__main__':
    orig = (ROOT / 'build/overlay-audit/overlay-group11-file09114.bin').read_bytes()
    constructor(orig)
    with tempfile.TemporaryDirectory() as name:
        linked = rebuild(Path(name))
    ours = bytearray(orig)
    ours[ENTRY - BASE:ENTRY - BASE + len(linked)] = linked
    for st, th in [(12, 0), (30, 80), (62, 8), (52, 33), (40, 0), (71, 54), (92, 32), (94, 60)]:
        for timer in (th - 1, th, th + 1):
            for ready in (False, True):
                a = trace_state(orig, st, timer, 8224, ready, SIZES)
                b = trace_state(ours, st, timer, len(linked), ready, SIZES)
                assert a == b, (st, timer, a, b)
                if timer == th and ready:
                    expected = {12: [(0, 0, 0)], 30: [(1, 1, 1)], 62: [(8, 11, 10), (0, 0, 2)], 52: [(2, 2, 6), (4, 6, 3), (3, 5, 7)], 40: [(1, 1, 4)], 71: [(7, 10, 9)], 92: [(5, 8, 5), (6, 9, 5)], 94: [(0, 0, 8)]}[st]
                    assert [e[2] for e in a[0]] == [(BASE + 0x61d0 + 0x100 * slot, BASE + 0xfb0, BASE + 0x5210 + 0x150 * transform, 0x850000, BASE + 0x1eb50, index) for slot, transform, index in expected]
    print('48 particle state/frame/ready trials passed')
