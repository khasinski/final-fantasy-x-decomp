"""Compare C000 resource setup, fades, termination and timer rollover with retail."""
import runpy
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
dispatch = runpy.run_path(str(HERE.parents[1] / "09208/check_dispatch/check.py"))
ROOT, BASE, bits = (dispatch[k] for k in ("ROOT", "BASE", "bits"))
ENTRY = BASE + 0xc000
signals = (0x9e58, 0x9dd8, 0x9be0, 0x9e10)
widths = {0xfd50: 4, 0x10410: 4, 0x106e0: 3, 0x14ad0: 4,
          0x11cc8: 1, 0x11bc0: 1, 0x1adc8: 1}


def main():
    raw = (ROOT / 'build/overlay-audit/overlay-group11-file09199.bin').read_bytes()
    with tempfile.TemporaryDirectory() as work:
        image, size = dispatch['rebuild'](Path(work), HERE.parent / 'ovl_09199_c000.c', ENTRY)
    linked = bytearray(raw)
    linked[0xc000:0xc000 + len(image)] = image
    setup = {0x10498: 2, 0x10690: 3, 0x15578: 2, 0x16d98: 6,
             0x19dc0: 1, 0x19d70: 6, 0x19500: 6, 0x194c8: 2}
    for state, timer, index in ((32, 8, None), (32, 9, 1), (51, 0, 2),
                                (52, 66, None), (52, 67, 5), (61, 0, 3)):
        traces = [dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                    signals=signals, widths=setup)
                  for blob, length in ((raw, 6032), (linked, size))]
        assert traces[0] == traces[1], (state, timer)
        calls = traces[0][0]
        resources = [args for fn, args in calls if fn == BASE + 0x19500]
        assert [args[5] for args in resources] == ([] if index is None else [index])
        if resources:
            assert calls[-1] == (BASE + 0x194c8, (resources[0][0], 0))
    print("Verified six resource setup and timer boundary cases")
    cases = [(62, 7), (62, 8), (62, 30), (63, 29), (63, 30),
             (72, 1), (72, 2), (73, 89), (73, 90), (10000, 0),
             (999, 0x7fffffff), (999, 0xffffffff)]
    for state, timer in cases:
        def trace(blob, length):
            return dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                     signals=signals, widths=widths, total=0x7fffffff)
        retail = trace(raw, 6032)
        assert trace(linked, size) == retail, (state, timer)
        events, (next_state, total, ticks), flags, *_ = retail
        assert total == 0x80000000
        assert ticks == (1 if state == 62 and timer >= 8 else (timer + 1) & 0xffffffff)
        calls = [(fn - BASE, args) for fn, args in events]
        if state == 62 and timer >= 8:
            assert next_state == 63 and calls[-1] == (0x10410, (BASE + 0x6e30, 0, bits(1/29), bits(1/29)))
        elif (state, timer) in [(63, 30), (72, 2)]:
            assert next_state == state + 1
            assert calls == [(0x106e0, (BASE + 0x6f30, bits(1/30 if state == 63 else 0.1), 1))]
        elif state == 10000 or (state, timer) == (73, 90):
            assert next_state == 10000 and flags == (10000,) * 4
            assert calls[0] == (0x14ad0, (BASE + 0x6d30, 0, bits(0.1), bits(1)))
            assert [fn for fn, _ in calls[1:]] == [0x11cc8, 0x11bc0, 0x1adc8]
        else:
            assert next_state == state and calls == []
    color_words = tuple(range(0x6f50, 0x6f70, 4))
    for state, timer, alpha in ((63, 30, (0, 128)), (72, 2, (128, 0))):
        for blob, length in ((raw, 6032), (linked, size)):
            result = dispatch['trace'](blob, length, state, timer, entry=ENTRY,
                                       signals=color_words, widths=widths)
            assert result[2] == tuple(map(bits, (255, 255, 255, alpha[0],
                                                 255, 255, 255, alpha[1])))
    cleanup = ((0x6e30, 0x103a8, 0xfdd8), (0x91b0, 0x19ec8, 0x19dc0),
               (0x8fb0, 0x19ec8, 0x19dc0), (0x5280, 0xddc8, 0xdca0),
               (0x52c0, 0xddc8, 0xdca0), (0x5120, 0xfaa0, 0xf8b8),
               (0x5180, 0xfaa0, 0xf8b8), (0x51e0, 0xfcc8, 0xfb78),
               (0x5230, 0xfcc8, 0xfb78))
    expected = [(BASE + fn, (BASE + obj,)) for obj, first, second in cleanup
                for fn in (first, second)]
    cleanup_widths = {fn - BASE: 1 for fn, _ in expected}
    for timer in (0, 1, 2, 0xffffffff):
        traces = [dispatch['trace'](blob, length, 71, timer, entry=ENTRY,
                                    signals=signals, widths=cleanup_widths)
                  for blob, length in ((raw, 6032), (linked, size))]
        assert traces[0] == traces[1]
        assert traces[0][0] == (expected if timer in (1, 2) else [])
    print("Verified 16 retail/linked scene cases, both RGBA endpoints and all 18 cleanup calls")


if __name__ == '__main__':
    main()
