"""Compare the controller's single-precision movement and state transitions with retail."""
from importlib.util import module_from_spec, spec_from_file_location
from itertools import product
from pathlib import Path
import struct
import tempfile

spec = spec_from_file_location("d258_resources", Path(__file__).resolve().parents[1] / "check_resources/check.py")
fixtures = module_from_spec(spec)
spec.loader.exec_module(fixtures)
BASE, ENTRY, ROOT = fixtures.BASE, fixtures.ENTRY, fixtures.ROOT
POSITION = BASE + 0x4F70 + 0x20
STATE = 0x810000
ADDRESSES = (STATE + 0x20, STATE + 0x24, POSITION, POSITION+4, POSITION+8, POSITION+12, BASE+0xACC0)


def bits(f):
    return struct.unpack("<I", struct.pack("<f", f))[0]


def f32(f):
    return struct.unpack("<f", struct.pack("<f", f))[0]


def check(retail, linked, length, state, timer, ready, z_step, y_step):
    x, y, z, w = -7.0, 40.5, -32.25, 4.0
    signal = 0x0717
    initial = dict(zip(ADDRESSES, [bits(v) for v in (z_step, y_step, x, y, z, w)] + [signal]))
    args = dict(state=state, timer=timer, ready=ready, initial_words=initial, observed_words=ADDRESSES)
    before = fixtures.trace_state(retail, code_size=8224, **args)
    after = fixtures.trace_state(linked, code_size=length, **args)
    assert before == after, (state, timer, ready, before, after)

    end_state = state
    if state in (72, 73):
        if state == 72 and timer >= 112:
            end_state = 73
        z_step = f32(z_step * f32(0.95))
        z = f32(z - z_step)
        if timer >= 116:
            end_state, timer = 20, 0
    elif state == 80:
        y -= 60.0
        z += 160.0
        signal, end_state, timer = 800, 81, 0
    elif state == 81:
        z -= 6.0
        if ready:
            end_state = 90
    elif state == 103 and timer >= 12:
        z_step, y_step, end_state, timer = 2.0, -0.5, 104, 0
    elif state == 104:
        y = f32(y + y_step)
        z = f32(z - z_step)
        if timer >= 30:
            # Retry dispatches state 90 in this update, before the frame increment.
            signal, end_state = 900, 91
    assert before[2:5] == (end_state, (timer+1) & 0xFFFFFFFF, 0)
    assert before[6] == tuple(bits(v) for v in (z_step, y_step, x, y, z, w)) + (signal,)


def check_color_gate(retail, linked, length, state, timer, ready):
    widths = {BASE + 0x121d0: 4, BASE + 0x12890: 4, BASE + 0x12918: 2, BASE + 0x12b20: 3}
    obj = BASE + (0x42b0 if state == 32 else 0x4a30)
    offsets = (0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c)
    if state == 32:
        offsets += (0x60, 0x64)
    words = [obj + offset for offset in offsets]
    initial = {word: bits(-7.0) for word in words}
    args = dict(state=state, timer=timer, ready=ready, message_sizes=widths,
                initial_words=initial, observed_words=words)
    before = fixtures.trace_state(retail, code_size=8224, **args)
    assert before == fixtures.trace_state(linked, code_size=length, **args)
    messages, calls, new_state, clock, frames, _, values = before
    if state == 32:
        active = timer >= 90
        assert new_state == (60 if active else 32)
        assert [m[2] for m in messages] == ([(obj, BASE+0xfb0, BASE+0x4dc0, BASE+0xd30),
                                              (obj, 0, bits(0.05), bits(0.05))] if active else [])
        expected = [64,64,64,0,128,128,128,64,1,0.9]
    else:
        active = timer >= 117
        # The motion-ready check runs even below the color threshold.
        assert 0x001ce1a8 in calls and (0x001ce050 in calls) == ready
        assert new_state == state + active + ready
        assert [m[2] for m in messages] == ([(obj, BASE+0xfb0), (obj,bits(0.125),1)] if active else [])
        expected = [0,0,0,128,255,255,255,128]
        if active:
            timer = 0
    assert (clock, frames) == ((timer + 1) & 0xFFFFFFFF, 0)
    assert values == tuple(bits(v) for v in (expected if active else [-7.0] * len(words)))


if __name__ == "__main__":
    retail = (ROOT / "build/overlay-audit/overlay-group11-file09114.bin").read_bytes()
    with tempfile.TemporaryDirectory() as name:
        code = fixtures.rebuild(Path(name))
    linked = bytearray(retail)
    linked[ENTRY-BASE:ENTRY-BASE+len(code)] = code
    count = 0
    for state, timers in {72: (111, 112, 115, 116), 73: (-1, 115, 116), 80: (0, 24),
                          81: (0, 29), 103: (11, 12, 13), 104: (29, 30, 31)}.items():
        for timer, ready, (z_step, y_step) in product(timers, (False, True), ((0.0, 0.0), (1.625, -2.25), (-9.75, 4.375))):
            check(retail, linked, len(code), state, timer, ready, z_step, y_step)
            count += 1
    print(f"{count} movement cases match retail calls, coordinates, steps, clocks, signal and dispatch")
    for state, threshold in ((32, 90), (60, 117)):
        for timer, ready in product((threshold-1, threshold, threshold+1), (False, True)):
            check_color_gate(retail, linked, len(code), state, timer, ready)
    print("12 color gate cases match retail messages, channels, clocks and motion fallthrough")
