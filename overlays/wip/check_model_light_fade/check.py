"""Compare the two fade messages and frame rollover against the linked EE controllers."""
from pathlib import Path
import runpy
import tempfile

WIP = Path(__file__).resolve().parents[1]
dispatch = runpy.run_path(str(WIP / '09208/check_dispatch/check.py'))
ROOT, BASE, bits = (dispatch[k] for k in ('ROOT', 'BASE', 'bits'))


def verify(cid, entry, size, setup, color, transition, light, object_offset, rate):
    source = WIP / f'{cid:05d}/ovl_{cid:05d}_{BASE+entry:08x}.c'
    retail = (ROOT / f'build/overlay-audit/overlay-group11-file{cid:05d}.bin').read_bytes()
    with tempfile.TemporaryDirectory() as work:
        image, length = dispatch['rebuild'](Path(work), source, BASE+entry)
    linked = bytearray(retail)
    linked[entry:entry+len(image)] = image
    widths = {setup: 4, color: 4, transition: 3, light: 4}
    light_state, threshold = (73, 75) if cid == 9653 else (72, 2)
    cases = [(62, n) for n in (7, 8, 9)] + [(light_state, threshold+n) for n in (-1, 0, 1)]
    cases += [(999, n) for n in (0x7fffffff, 0xffffffff)]
    for state, timer in cases:
        args = dict(entry=BASE+entry, signals=(), widths=widths, total=0x7fffffff)
        expected = dispatch['trace'](retail, size, state, timer, **args)
        assert dispatch['trace'](linked, length, state, timer, **args) == expected
        events, (next_state, total, ticks), *_ = expected
        assert total == 0x80000000
        assert ticks == (1 if state == 62 and timer >= 8 else (timer+1) & 0xffffffff)
        if state == 62 and timer >= 8:
            assert next_state == 63 and [fn-BASE for fn, _ in events] == [setup, color]
            assert events[-1][1] == (BASE+object_offset+0x100, 0, bits(1/29), bits(1/29))
        elif state == light_state and timer >= threshold:
            assert next_state == state+1
            assert events[-1] == (BASE+light, (BASE+object_offset, 0, bits(rate), bits(1)))
        else:
            assert not events and next_state == state
    return len(cases)


if __name__ == '__main__':
    count = verify(9653, 0xb938, 5080, 0xf318, 0xf9d8, 0xfca8, 0x14098, 0x6d40, 0.1)
    count += verify(9657, 0xb4a0, 5220, 0xf020, 0xf6e0, 0xf9b0, 0x13da0, 0x6d50, 0.02)
    print(count, 'paired fade message and timer checks passed')
