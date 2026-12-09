"""Link D258 with EE GCC and compare every message in cleanup state 10002 with retail."""
from pathlib import Path
import re
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[4]
BASE = 0x01B00000
ENTRY = BASE + 0xD258
SP, STATE, UPDATE, NODE = 0x800000, 0x901000, 0x902000, 0x903000
GET_POS, SET_POS = BASE + 0x13D80, BASE + 0x13AE0


def run(*args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def rebuild(tmp):
    source = ROOT / "overlays/wip/09114/ovl_09114_d258.c"
    unit, fixed, ld, elf, blob = [tmp / n for n in ("unit.o", "fixed.o", "unit.ld", "unit.elf", "text.bin")]
    run("tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc", "-O2", "-G0", "-g0",
        "-Iinclude", "-c", source, "-o", unit)
    run("mipsel-linux-gnu-objcopy", unit, fixed)
    symbols = dict(re.findall(r"^(\w+)\s*=\s*(0x[0-9a-fA-F]+);", (ROOT / "config/symbol_addrs.txt").read_text(), re.M))
    resolvers = []
    for line in run("mipsel-linux-gnu-nm", "-u", fixed).splitlines():
        name = line.split()[-1]
        address = "0x" + name.split("_")[1] if re.fullmatch(r"(D|func)_[0-9A-F]{8}", name) else symbols[name]
        resolvers.append(f"{name} = {address};")
    ld.write_text(f"SECTIONS {{ . = {ENTRY:#x}; .text : {{ *(.text) }} .rodata : {{ *(.rodata*) }} /DISCARD/ : {{ *(*) }} }}\n"
                  + "\n".join(resolvers))
    run("mipsel-linux-gnu-ld", "-EL", "-T", ld, fixed, "-o", elf)
    run("mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", elf, blob)
    return blob.read_bytes()


def cleanup(data, timer, frames):
    words = [word for word, in struct.iter_unpack("<I", data)]
    first_call = 0x0C000000 | ((BASE + 0x1C8E8) >> 2)
    first = max(i for i, word in enumerate(words) if word == first_call)
    # The preceding state ends with an unconditional branch and a delay slot.
    pc = max(i for i in range(first) if words[i] >> 16 == 0x1000) + 2
    reg = {0: 0, 16: BASE, 29: SP, 30: STATE}
    memory = {SP + 244: UPDATE, UPDATE: NODE, STATE + 24: 10002,
              STATE + 44: frames, STATE + 48: timer, BASE + 0x4B90 + 108: 7}
    events = []

    def step(word):
        op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
        imm = (word & 65535) - ((word >> 15 & 1) << 16)
        if op == 15:
            reg[rt] = (word & 65535) << 16
        elif op == 9:
            reg[rt] = (reg[rs] + imm) & 0xFFFFFFFF
        elif op == 0 and word & 63 == 45:
            reg[rd] = reg[rs] + reg[rt]
        elif op == 35:
            reg[rt] = memory[reg[rs] + imm]
        elif op == 43:
            memory[reg[rs] + imm] = reg[rt]
        else:
            raise ValueError(f"unhandled instruction {word:08x}")

    while words[pc] >> 26 != 55:  # stop at first saved-register restore
        word = words[pc]
        op = word >> 26
        if op == 3:
            step(words[pc + 1])
            target = (word & 0x3FFFFFF) * 4
            address = reg[4]
            vector = memory[address + 4] if target in (GET_POS, SET_POS) else None
            events.append((target, address - SP, memory[address], vector, memory[BASE + 0x4B90 + 108]))
            # Only ABI-preserved registers may carry message pointers across calls.
            reg = {r: v for r, v in reg.items() if r == 0 or 16 <= r <= 23 or r in (29, 30)}
            pc += 2
        elif word >> 16 == 0x1000:
            step(words[pc + 1])
            pc += 1 + ((word & 65535) - ((word >> 15 & 1) << 16))
        else:
            step(word)
            pc += 1
    return events, memory[STATE + 24], memory[STATE + 48], memory[STATE + 44]


def check_position_commands(retail):
    # The scene calls one-argument wrappers. Follow their JALs to the registered
    # character handlers and check their relevant operand/data flow in the binary.
    def word(address):
        return struct.unpack_from("<I", retail, address - BASE)[0]

    for wrapper, resident, id_load, flags_load in (
        (GET_POS, 0x001B72F0, 0x1B15B04, 0x1B15AEC),  # MsGetChrBtlPos
        (SET_POS, 0x001B6BB0, 0x1B149D4, 0x1B149B4),  # MsSetChrPos
    ):
        target = word(wrapper + 24)
        assert target >> 26 == 3
        handler = (target & 0x3FFFFFF) * 4
        assert handler < flags_load < id_load < handler + 0x80
        assert word(flags_load) == 0x94430094     # lhu v1,0x94(v0)
        assert word(flags_load + 4) == 0x30620001 # andi v0,v1,1
        assert word(id_load) == 0x8C440054        # lw a0,0x54(v0)
        assert word(id_load + 4) == 0x8E050004    # lw a1,4(s0)
        assert word(id_load + 8) == (0x0C000000 | (resident >> 2))


def main():
    retail = (ROOT / "build/overlay-audit/overlay-group11-file09114.bin").read_bytes()
    check_position_commands(retail)
    with tempfile.TemporaryDirectory() as name:
        rebuilt = rebuild(Path(name))
    objects = [0x61D0]*2 + [0x44F0]*2 + [0x42B0]*2 + [0x4AF0]*4 + [0x4B90]*4
    offsets = [200, 204, 208, 212, 216, 220, 96, 96, 224, 228, 96, 96, 232, 236, 240]
    for timer, frames in ((0, 1), (0x7FFFFFFF, 0xFFFFFFFF), (0xFFFFFFFF, 0)):
        expected = cleanup(retail[0xD258:0xF278], timer, frames)
        assert cleanup(rebuilt, timer, frames) == expected
        events, state, new_timer, new_frames = expected
        assert [e[1] for e in events] == offsets
        assert [e[2] for e in events] == [BASE + v for v in objects] + [NODE]
        assert [e[3] for e in events if e[0] in (GET_POS, SET_POS)] == [SP + 64] * 4
        assert [e[4] for e in events] == [7] * 12 + [0] * 3
        assert (state, new_timer, new_frames) == (20000, (timer+1) & 0xFFFFFFFF, (frames+1) & 0xFFFFFFFF)
    print("All 15 cleanup calls match retail targets, stack messages, position vectors and character reset ordering; checked both counter wrap boundaries.")


if __name__ == "__main__":
    main()
