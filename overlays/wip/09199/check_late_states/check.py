"""Compare the C000 fade, termination and timer rollover paths with retail."""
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
    print(f"{len(cases)} retail/linked fade, termination and timer cases passed")


if __name__ == '__main__':
    main()
