"""Check the first character message and both summoner lookup paths across four related scene controllers."""
from pathlib import Path
import re
import struct
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[3]
BASE = 0x01B00000
SUMMONER = 0x001CE940
SP, UPDATE, STATE = 0x700000, 0x710000, 0x720000


def run(*args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def linked_image(tmp, cid, entry, retail):
    unit, fixed, ld, elf, blob = [tmp / n for n in ('unit.o', 'fixed.o', 'unit.ld', 'unit.elf', 'unit.bin')]
    suffix = f'{entry:04x}' if cid in (9199, 9208) else f'{BASE+entry:08x}'
    source = ROOT / f'overlays/wip/{cid:05d}/ovl_{cid:05d}_{suffix}.c'
    run('tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc', '-O2', '-G0', '-g0', '-Iinclude', '-c', source, '-o', unit)
    run('mipsel-linux-gnu-objcopy', unit, fixed)
    symbols = dict(re.findall(r'^(\w+)\s*=\s*(0x[0-9a-fA-F]+);', (ROOT/'config/symbol_addrs.txt').read_text(), re.M))
    definitions = []
    for line in run('mipsel-linux-gnu-nm', '-u', fixed).splitlines():
        name = line.split()[-1]
        address = '0x'+name.split('_')[1] if re.fullmatch(r'(?:D|func)_[0-9A-F]{8}', name) else symbols[name]
        definitions.append(f'{name} = {address};')
    ld.write_text(f'SECTIONS {{ . = {BASE+entry:#x}; .text : {{ *(.text) }} .rodata : {{ *(.rodata*) }} /DISCARD/ : {{ *(*) }} }}\n'
                  + '\n'.join(definitions))
    run('mipsel-linux-gnu-ld', '-EL', '-T', ld, fixed, '-o', elf)
    run('mipsel-linux-gnu-objcopy', '-O', 'binary', '-j', '.text', '-j', '.rodata', elf, blob)
    rebuilt = bytearray(retail)
    code = blob.read_bytes()
    rebuilt[entry:entry+len(code)] = code
    return rebuilt


def first_message(image, entry, global_id, constructor, script_word, summoners):
    regs = [0]*32
    regs[4], regs[29] = UPDATE, SP
    memory, calls = {}, []
    sentinel = 0xA5

    def put(addr, size, value):
        for i in range(size):
            memory[addr+i] = value >> (8*i) & 255

    def get(addr, size):
        value = 0
        for i in range(size):
            pos = addr + i
            byte = image[pos-BASE] if BASE <= pos < BASE+len(image) else sentinel
            value |= memory.get(pos, byte) << (8*i)
        return value

    put(UPDATE+4, 4, STATE)
    put(STATE+0x18, 4, 0)
    put(BASE+global_id, 4, script_word)
    pc = BASE + entry

    def step(p):
        w = get(p, 4)
        op, rs, rt, rd = w>>26, w>>21 & 31, w>>16 & 31, w>>11 & 31
        imm = (w & 65535) - ((w >> 15 & 1) << 16)
        a, b = regs[rs], regs[rt]
        address = (a+imm) & 0xFFFFFFFF
        if op in (4, 5, 20, 21):
            take = (a == b) == (op in (4, 20))
            if take or op < 20:
                step(p+4)
            return p+4+4*imm if take else p+8
        if op == 3:
            step(p+4)
            dest = (w & 0x3FFFFFF)*4
            if dest == SUMMONER:
                calls.append(regs[4])
                # Distinct script bytes can identify the first and second lookup independently.
                regs[2] = summoners[len(calls)-1]
            elif dest == constructor:
                return None
            else:
                raise ValueError(f'unexpected call {dest:#x}')
            return p+8
        if op == 0 and w == 0:
            pass
        elif op == 0 and w & 63 in (33, 45, 37):
            regs[rd] = (a | b) if w & 63 == 37 else (a+b) & 0xFFFFFFFF
        elif op == 9:
            regs[rt] = address
        elif op == 11:
            regs[rt] = int(a < (imm & 0xffffffff))
        elif op == 12:
            regs[rt] = a & (w & 65535)
        elif op == 15:
            regs[rt] = (imm << 16) & 0xFFFFFFFF
        elif op in (35, 36):
            regs[rt] = get(address, 4 if op == 35 else 1)
        elif op in (40, 43, 63, 31):
            put(address, {40:1, 43:4, 63:8, 31:16}[op], b)
        elif op == 57:
            put(address, 4, 0)  # saved FPR outside the message
        else:
            raise ValueError(hex(p), hex(w))
        regs[0] = 0
        return p+4

    for _ in range(250):
        pc = step(pc)
        if pc is None:
            message = regs[4]
            return calls, (get(message, 4), get(message+4, 4), get(message+8, 4), get(message+12, 1))
    raise AssertionError('state zero did not issue a character message')


def main():
    resident = (ROOT / 'baserom/SCES_504.90').read_bytes()
    # MsGetSummonerNum forwards the low byte to MsGetChr, then zero-extends the
    # summoner byte at +0x391 into v0. The calling overlay passes the full script word.
    assert struct.unpack_from('<3I', resident, SUMMONER-0xFF000+8) == (
        0x0C06D0A2, 0x308400FF, 0x90420391)
    count = 0
    with tempfile.TemporaryDirectory() as name:
        for cid, entry, global_id, constructor, object_offset, parent_offset in (
            (9199, 0xC000, 0x904, 0x01B11B20, 0x6FF0, 0xCF0),
            (9208, 0xDFA0, 0x904, 0x01B13D38, 0x8E00, 0xCF0),
            (9653, 0xB938, 0x90C, 0x01B110E8, 0x7000, 0xD00),
            (9657, 0xB4A0, 0x908, 0x01B10DF0, 0x7010, 0xD00),
        ):
            retail = (ROOT / f'build/overlay-audit/overlay-group11-file{cid:05d}.bin').read_bytes()
            linked = linked_image(Path(name), cid, entry, retail)
            for script_word in (0x05, 0x105, 0xA5B6C7FF, 0xFFFFFFFF):
                for summoners in ((255,), (0, 0), (8, 9), (0x80, 0xFE)):
                    args = entry, global_id, constructor, script_word, summoners
                    expected = ([script_word]*len(summoners),
                                (BASE+object_offset, BASE+parent_offset, 1 if len(summoners)==1 else summoners[1], 0))
                    assert first_message(retail, *args) == expected
                    assert first_message(linked, *args) == expected
                    count += 1
    print(f'{count} cases matched both full-word lookup calls and the first character message')


if __name__ == '__main__':
    main()
