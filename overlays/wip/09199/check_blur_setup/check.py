"""Verify the blur node constructed by the 09199 camera controller."""
import runpy
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
dispatch = runpy.run_path(str(HERE.parents[1] / "09208/check_dispatch/check.py"))
ROOT, BASE, bits = (dispatch[key] for key in ("ROOT", "BASE", "bits"))


def main():
    raw = (ROOT / 'build/overlay-audit/overlay-group11-file09199.bin').read_bytes()
    with tempfile.TemporaryDirectory() as work:
        image, size = dispatch['rebuild'](Path(work), ROOT / 'overlays/group11/09199/ovl_09199_b098.c', BASE + 0xb098)
    linked = bytearray(raw)
    linked[0xb098:0xb098 + len(image)] = image

    blur = 0x6eb0
    channels = [blur + offset for offset in (*range(0x20, 0x40, 4), 0x60, 0x64)]
    traces = [dispatch['trace'](data, length, 105, 0, entry=BASE + 0xb098,
                                signals=channels, widths={0xfd50: 4, 0x10410: 4, 0xed18: 2})
              for data, length in ((raw, 3848), (linked, size))]
    assert traces[0] == traces[1]
    events, counters, values = traces[0][:3]
    assert counters[0] == 106
    assert [fn - BASE for fn, _ in events] == [0xfd50, 0x10410, 0xed18]
    assert events[0][1] == tuple(BASE + off for off in (blur, 0xd30, 0xa20, 0xab0))
    assert events[1][1] == (BASE + blur, 0, bits(1 / 29), bits(1 / 29))
    assert values == tuple(map(bits, (128, 128, 128, 96, 128, 128, 128, 0, 1, 1)))
    print('State 105 matches retail for the blur constructor, fade rates and ten color/zoom values')


if __name__ == '__main__':
    main()
