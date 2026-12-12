"""Compare B4A0's particle handoff, blur setup and deferred fade against the linked retail scene."""
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
dispatch = runpy.run_path(str(HERE.parents[1] / "09208/check_dispatch/check.py"))
ROOT, BASE, bits = (dispatch[key] for key in ("ROOT", "BASE", "bits"))


def check_handoff(raw, linked, size):
    # State 32 signals the companion and redirects the particle transform before
    # dispatching through the next two groups of animation and resource calls.
    signals = (0x9C38, 0x7D00, 0x7400, 0x7404, 0x7408, 0x740C)
    widths = {0xF768: 2, 0x14848: 2, 0x16068: 6, 0x19040: 6,
              0x160F0: 2, 0x187D0: 6, 0x18798: 2}
    for state in (31, 32, 33, 40, 41, 42, 43, 44, 50, 51):
        for timer in (0, 1, 7, 30, 0x7FFFFFFF):
            def trace(data, length):
                return dispatch["trace"](data, length, state, timer, entry=BASE + 0xB4A0,
                                         signals=signals, widths=widths)

            retail = trace(raw, 5220)
            assert trace(linked, size) == retail, (state, timer)
            if state in (31, 32):
                assert retail[2] == (10, BASE + 0x7150, bits(1), bits(1), bits(1), bits(0.4))
    print("50 retail/linked paths verified the particle handoff and scene transitions")


def main():
    raw = (ROOT / "build/overlay-audit/overlay-group11-file09657.bin").read_bytes()
    with tempfile.TemporaryDirectory() as tmp:
        image, size = dispatch["rebuild"](Path(tmp), HERE.parent / "ovl_09657_01b0b4a0.c", BASE + 0xB4A0)
    linked = bytearray(raw)
    linked[0xB4A0:0xB4A0 + len(image)] = image
    check_handoff(raw, linked, size)
    channels = [0x6E50 + i for i in (*range(0x20, 0x40, 4), 0x60, 0x64)]
    for timer in (0, 7, 8, 29, 30, 0x7FFFFFFF, 0x80000000):
        def trace(data, length):
            return dispatch["trace"](data, length, 62, timer, entry=BASE + 0xB4A0,
                                     signals=channels, widths={0xF020: 4, 0xF6E0: 4})

        retail = trace(raw, 5220)
        assert trace(linked, size) == retail, timer
        calls, (state, _, ticks), values = retail[:3]
        if 8 <= timer <= 0x7FFFFFFF:
            assert calls == [(BASE + 0xF020, tuple(BASE + a for a in (0x6E50, 0xD40, 0x7380, 0xAC0))),
                             (BASE + 0xF6E0, (BASE + 0x6E50, 0, bits(1 / 29), bits(1 / 29)))]
            assert values == tuple(map(bits, (64, 64, 64, 0, 128, 128, 128, 64, 1, 0.9)))
            assert (state, ticks) == (63, 1)
        else:
            assert not calls and values == tuple(range(400, 410))
            assert (state, ticks) == (62, (timer + 1) & 0xFFFFFFFF)
    print("7 retail/linked cases verified the blur threshold, both messages and ten fade channels")


if __name__ == "__main__":
    main()
