#!/usr/bin/env python3
"""Disassemble, assemble and trace the scripts of the 53-opcode battle-effect VM.

"Effect script" is a project label (formerly "P9"). 80 PAL overlays of disc group 0x11 contain this VM.
See docs/EFFECT_SCRIPT.md for the text format and the opcode table.

    python3 -P tools/effect_script.py dis 9209 [--entry 0x01B00740]
    python3 -P tools/effect_script.py asm script.s [--compare 9209] [--out-dir DIR]
    python3 -P tools/effect_script.py trace 9209 [--entry ADDR]
    python3 -P tools/effect_script.py check [CONTAINER ...]

Only `dis`, `trace`, `check` and `--compare` read build/overlay-audit
(see overlays/README.md).
"""
import argparse
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
AUDIT = ROOT / "build/overlay-audit"
BASE = 0x01B00000
FOREVER = 0xFFFF

# (mnemonic, kind of the header argument, kinds of the following words)
#   -  the handler ignores the header argument
#   u  unsigned  s  signed  x  hexadecimal
#   p  code or data address  c  script address
#   q  signed fixed point, 1.0 = 4096  h  two unsigned halves, low first
OPS = [
    ("WAIT", "u", ""),                    # 0
    ("GOTO", "-", "c"),
    ("GOTO_REG", "u", ""),
    ("LOOP", "u", ""),
    ("LOOP_END", "-", ""),
    ("CALL", "-", "c"),                   # 5
    ("RETURN", "-", ""),
    ("CALL_NATIVE", "-", "p"),
    ("WAIT_NATIVE", "-", "p"),
    ("ON_TICK", "-", "p"),
    ("SET_REG", "u", "x"),                # 10
    ("SET_REG_HERE", "u", ""),
    ("STOP", "-", ""),
    ("MOTION_START", "s", "pp"),
    ("MOTION_START_MODEL", "s", "pp"),
    ("TEX_CUE", "-", "ph"),             # 15
    ("TEX_POLL", "-", ""),
    ("PARTICLE_FREE", "-", "pp"),
    ("PARTICLE_PAUSE", "u", "p"),
    ("TARGET_VISIBLE", "s", "s"),
    ("TARGET_HIDE_MODEL", "s", "s"),      # 20
    ("TARGETS_VISIBLE", "-", "s"),
    ("OPPONENTS_VISIBLE", "-", "s"),
    ("CAMERA_SELECT", "u", ""),
    ("CAMERA_DEPTH", "u", "p"),
    ("CAMERA_POSITION", "u", "p"),            # 25
    ("CAMERA_TARGET", "u", "p"),
    ("CAMERA_ROLL", "u", "p"),
    ("CAMERA_TRACK", "u", "spss"),
    ("CAMERA_ORBIT", "u", "spss"),
    ("CAMERA_ROLL_KEYS", "u", "pss"),     # 30
    ("CAMERA_DEPTH_KEYS", "u", "pss"),
    ("TARGET_SHADE", "s", "qqqs"),
    ("TARGET_ALPHA", "s", "qs"),
    ("TARGET_EN_EFFECT", "s", "s"),
    ("SE_ON", "s", "ph"),                 # 35
    ("SE_STREAM_CUE", "s", "ps"),
    ("SE_POLL", "-", ""),
    ("SCREEN_BLUR", "u", ""),
    ("TARGET_SHADOW", "s", "s"),
    ("CAMERA_SHAKE", "u", "qqh"),         # 40
    ("CAMERA_SHAKE_STOP", "u", ""),
    ("SCREEN_FOCUS", "u", "x"),
    ("TARGET_BIND_EFFECT", "s", ""),
    ("TARGET_UNBIND_EFFECT", "s", ""),
    ("OTHER_ALLIES_VISIBLE", "-", "s"),         # 45
    ("CAMERA_TRACK_EASED", "u", "sppss"),
    ("CAMERA_ORBIT_EASED", "u", "sppss"),
    ("RENDER_ENABLE", "-", "s"),
    ("GOTO_IF_NATIVE", "-", "pc"),
    ("VIBRATE", "s", "px"),      # 50
    ("PARTY_VISIBLE", "-", "s"),
    ("HIDE_OPPONENTS_IF_ALLOWED", "-", ""),
]
NAMES = {name: op for op, (name, _, _) in enumerate(OPS)}
LENGTHS = [1 + len(words) for _, _, words in OPS]
(WAIT, GOTO, GOTO_REG, LOOP, LOOP_END, CALL, RETURN, CALL_NATIVE, WAIT_NATIVE,
 ON_TICK, SET_REG, SET_REG_HERE, STOP) = range(13)
GOTO_IF_NATIVE = NAMES["GOTO_IF_NATIVE"]
NO_FALLTHROUGH = {GOTO, GOTO_REG, RETURN, STOP}


class EffectScriptError(ValueError):
    pass


def u32(data, addr):
    off = addr - BASE
    if addr % 4 or not 0 <= off <= len(data) - 4:
        raise EffectScriptError(f"{addr:#010x} is outside the image or unaligned")
    return struct.unpack_from("<I", data, off)[0]


def fetch(data, addr):
    """Return (opcode, header argument, following words)."""
    head = u32(data, addr)
    op = head & 0xFFFF
    if op >= len(OPS):
        raise EffectScriptError(f"{addr:#010x}: invalid opcode {op}")
    return op, head >> 16, [u32(data, addr + 4 * i) for i in range(1, LENGTHS[op])]


def targets(op, words):
    return [w for kind, w in zip(OPS[op][2], words) if kind == "c"]


def walk(data, entries):
    """Follow every path from the entries. Return {address: instruction}."""
    code, todo = {}, list(entries)
    reg_values, reg_jumps = {}, set()
    while todo:
        addr = todo.pop()
        if addr in code:
            continue
        op, arg, words = code[addr] = fetch(data, addr)
        after = addr + 4 * LENGTHS[op]
        todo += targets(op, words)
        if op not in NO_FALLTHROUGH:
            todo.append(after)
        if op == GOTO_REG:
            reg_jumps.add(arg)
            todo += reg_values.get(arg, ())
        elif op in (SET_REG, SET_REG_HERE):
            value = words[0] if op == SET_REG else after
            reg_values.setdefault(arg, set()).add(value)
            if arg in reg_jumps:
                todo.append(value)
    end = 0
    for addr in sorted(code):
        if addr < end:
            raise EffectScriptError(f"{addr:#010x} is inside the previous instruction")
        end = addr + 4 * LENGTHS[code[addr][0]]
    return code


def signed(value, bits):
    return value - (1 << bits) if value >> (bits - 1) else value


def show(kind, value, bits, labels):
    if kind in "pc" and value in labels:
        return labels[value]
    if kind in "pcx":
        return f"{value:#010x}" if value else "0"
    if kind == "s":
        return str(signed(value, bits))
    if kind == "q":
        # Every 32-bit value over 4096 is an exact double, so repr is lossless.
        return repr(signed(value, bits) / 4096)
    if kind == "h":
        return f"{value & 0xFFFF}:{value >> 16}"
    return str(value)


def format_instruction(op, arg, words, labels={}):
    name, head, kinds = OPS[op]
    fields = [] if head == "-" else [
        "FOREVER" if op in (WAIT, LOOP) and arg == FOREVER else show(head, arg, 16, labels)]
    fields += [show(k, w, 32, labels) for k, w in zip(kinds, words)]
    if head == "-" and arg:
        fields.append(f"unused={arg}")
    return f"{name:<22} {', '.join(fields)}".rstrip()


def disassemble(data, entries):
    code = walk(data, entries)
    refs = {t for op, _, words in code.values() for t in targets(op, words)}
    labels = {a: f"L_{a:08X}" for a in refs | set(entries) if a in code}
    out, end = [], None
    for addr in sorted(code):
        op, arg, words = code[addr]
        if addr != end:
            out += [""] * bool(out) + [f".org {addr:#010x}"]
        if addr in labels:
            out.append(f"{labels[addr]}:" + ("  ; entry" if addr in entries else ""))
        out.append("    " + format_instruction(op, arg, words, labels))
        end = addr + 4 * LENGTHS[op]
    return "\n".join(out) + "\n"


def number(text, low, high):
    try:
        value = int(text, 0)
    except ValueError:
        raise EffectScriptError(f"bad number or unknown label {text!r}") from None
    if not low <= value <= high:
        raise EffectScriptError(f"{text} is out of range")
    return value


def encode(kind, text, bits, labels):
    if kind in "pc" and text in labels:
        return labels[text]
    if kind == "q":
        try:
            value = float(text) * 4096
        except ValueError:
            raise EffectScriptError(f"bad number {text!r}") from None
        if value != value or not -(1 << 31) <= value < 1 << 31:
            raise EffectScriptError(f"{text} is out of range")
        if value != int(value):
            raise EffectScriptError(f"{text} is not a multiple of 1/4096")
        return int(value) & 0xFFFFFFFF
    if kind == "h":
        low, sep, high = text.partition(":")
        if not sep:
            raise EffectScriptError(f"expected low:high, got {text!r}")
        return number(low, 0, 0xFFFF) | number(high, 0, 0xFFFF) << 16
    mask = (1 << bits) - 1
    if kind == "s":
        return number(text, -(1 << (bits - 1)), mask >> 1) & mask
    return number(text, 0, mask)


def assemble(text):
    """Return [(address, bytes)] for each .org block, sorted by address."""
    labels, lines, addr = {}, [], None
    for num, line in enumerate(text.splitlines(), 1):
        line = line.split(";", 1)[0].strip()
        if not line:
            continue
        try:
            if line.startswith(".org"):
                addr = number(line[4:].strip(), 0, 0xFFFFFFFC)
                if addr % 4:
                    raise EffectScriptError("unaligned .org")
                lines.append((num, addr, None, None))
                continue
            if addr is None:
                raise EffectScriptError("missing .org")
            match = re.fullmatch(r"([A-Za-z_]\w*):", line)
            if match:
                if match[1] in labels:
                    raise EffectScriptError(f"duplicate label {match[1]}")
                labels[match[1]] = addr
                continue
            name, _, rest = line.partition(" ")
            if name not in NAMES:
                raise EffectScriptError(f"unknown instruction {name}")
            lines.append((num, addr, NAMES[name], [f.strip() for f in rest.split(",")] if rest.strip() else []))
            addr += 4 * LENGTHS[NAMES[name]]
        except EffectScriptError as e:
            raise EffectScriptError(f"line {num}: {e}") from None

    blocks = []
    for num, addr, op, fields in lines:
        if op is None:
            blocks.append((addr, bytearray()))
            continue
        try:
            _, head, kinds = OPS[op]
            arg = 0
            if head != "-":
                if not fields:
                    raise EffectScriptError("missing operands")
                first = fields.pop(0)
                arg = FOREVER if op in (WAIT, LOOP) and first == "FOREVER" else encode(head, first, 16, labels)
            elif fields and fields[-1].startswith("unused="):
                arg = number(fields.pop()[7:], 0, 0xFFFF)
            if len(fields) != len(kinds):
                raise EffectScriptError(f"expected {len(kinds)} operand words, got {len(fields)}")
            words = [encode(k, f, 32, labels) for k, f in zip(kinds, fields)]
        except EffectScriptError as e:
            raise EffectScriptError(f"line {num}: {e}") from None
        blocks[-1][1].extend(struct.pack(f"<{1 + len(words)}I", op | arg << 16, *words))

    blocks = sorted((a, bytes(b)) for a, b in blocks if b)
    for (a, b), (after, _) in zip(blocks, blocks[1:]):
        if a + len(b) > after:
            raise EffectScriptError(f"block {a:#010x} overlaps {after:#010x}")
    return blocks


def trace(data, entry, frames=None, native=lambda addr: 0, limit=100000):
    """Model the interpreter. Yield (tick, address, opcode, argument, words).

    A tick is one call of the interpreter, counted from 0. Native calls have
    no effect. `native` supplies the result of GOTO_IF_NATIVE. Tracing ends at
    STOP, or at a wait that only native code can end.

    frames selects the loop variant. None is the plain loop. Otherwise it is
    an iterable with Sg_GetCurExecFrames() for each call; on zero the second
    variant returns before running anything.
    """
    pc, tick, wait = entry, 0, 0
    loops, calls, regs = [], [], {}
    frames = iter(frames) if frames is not None else None
    steps = 0
    while True:
        if frames is not None:
            count = next(frames, None)
            if count is None:
                return
            if count == 0:
                tick += 1
                continue
        while not wait:
            steps += 1
            if steps > limit:
                raise EffectScriptError("step limit reached")
            op, arg, words = fetch(data, pc)
            yield tick, pc, op, arg, words
            after = pc + 4 * LENGTHS[op]
            pc = after
            if op == WAIT:
                # The counter drops before the zero test. 0 wraps to 0xFFFF,
                # which never counts down.
                if arg in (0, FOREVER):
                    return
                wait = arg
            elif op in (STOP, WAIT_NATIVE):
                return
            elif op == GOTO:
                pc = words[0]
            elif op == GOTO_REG:
                if arg not in regs:
                    raise EffectScriptError(f"register {arg} is not set by the script")
                pc = regs[arg]
            elif op == LOOP:
                if len(loops) == 4:
                    raise EffectScriptError("loop stack overflow")
                loops.append([after, arg])
            elif op == LOOP_END:
                if not loops:
                    raise EffectScriptError("LOOP_END without LOOP")
                top = loops[-1]
                if top[1] != FOREVER:
                    top[1] = (top[1] - 1) & 0xFFFF
                if top[1]:
                    pc = top[0]
                else:
                    loops.pop()
            elif op == CALL:
                if len(calls) == 4:
                    raise EffectScriptError("call stack overflow")
                calls.append(after)
                pc = words[0]
            elif op == RETURN:
                if not calls:
                    raise EffectScriptError("RETURN without CALL")
                pc = calls.pop()
            elif op == SET_REG:
                regs[arg] = words[0]
            elif op == SET_REG_HERE:
                regs[arg] = after
            elif op == GOTO_IF_NATIVE and native(words[0]) == 1:
                pc = words[1]
        wait -= 1
        tick += 1


# --- locating the VM in an overlay image -----------------------------------

def load(container):
    path = AUDIT / f"overlay-group11-file{container:05d}.bin"
    if not path.is_file():
        raise EffectScriptError(f"missing {path}, see overlays/README.md")
    return path.read_bytes()


def handlers(data):
    """Find the zero-terminated table of 53 ascending function pointers."""
    words = struct.unpack_from(f"<{min(len(data), 0x10000) // 4}I", data)
    run = []
    for pos, w in enumerate(words):
        inside = w % 4 == 0 and BASE < w < BASE + len(data)
        if inside and (not run or run[-1] < w < run[-1] + 0x100):
            run.append(w)
            continue
        # WAIT begins with li v0,2 and its next neighbour is 24 bytes away.
        if w == 0 and len(run) >= 53 and run[-52] - run[-53] == 24:
            return BASE + 4 * (pos - 53), run[-53:]
        run = [w] if inside else []
    return None


def interpreter(data, table):
    """Return (start function, step function, loop variant).

    Both functions follow the last handler. The gated loop begins by calling
    Sg_GetCurExecFrames.
    """
    start = table[-1] + 0x28
    step = start + 0x20
    size = next(i for i in range(4, 80) if u32(data, step + 4 * i) == 0x03E00008)
    code = [u32(data, step + 4 * i) for i in range(size)]
    gated = (0x0C000000 | 0x00116068 >> 2) in code
    return start, step, "gated" if gated else "plain"


def entries(data, start):
    """Find the scripts given to the start function.

    Return (scripts, addresses of unresolved calls). A script is a constant,
    an element of a pointer table, or the first element of a listed table.
    """
    jal = 0x0C000000 | (start & 0x0FFFFFFF) >> 2
    found, unresolved = set(), []
    count = len(data) // 4
    words = struct.unpack(f"<{count}I", data[:4 * count])
    for pos, w in enumerate(words):
        if w != jal:
            continue
        kind, value = resolve(words, pos, 5)
        if kind == "const":
            scripts = [value]
        elif kind == "table":
            scripts = pointers(data, value)
        elif kind == "table of tables":
            scripts = [u32(data, p) for p in pointers(data, value)]
        else:
            scripts = []
        if not scripts:
            unresolved.append(BASE + 4 * pos)
        found.update(scripts)
    return sorted(found), unresolved


def pointers(data, addr):
    """Read a table until the first word that is not a pointer into the image.

    Index 0 can be unused and hold zero.
    """
    if not u32(data, addr):
        addr += 4
    out = []
    while BASE < (w := u32(data, addr)) < BASE + len(data) and not w % 4:
        out.append(w)
        addr += 4
    return out


CALLER_SAVED = {*range(1, 16), 24, 25}


def resolve(words, pos, reg):
    """Trace a register back from the call at words[pos], in address order.

    Return (kind, address). Kind is const, indexed (a constant plus an unknown
    index), table (a word loaded from there), table of tables, or None.
    """
    def define(before, reg, delay=None):
        for i in ([delay] if delay is not None else []) + list(range(before - 1, max(before - 40, -1), -1)):
            w = words[i]
            op, rs, rt, rd = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31
            imm = signed(w & 0xFFFF, 16)
            if w == 0x03E00008 or op == 3 and reg in CALLER_SAVED:
                break
            at = before if i == delay else i
            if op == 0x0F and rt == reg:
                return "const", (w & 0xFFFF) << 16
            if op == 9 and rt == reg:
                kind, value = define(at, rs)
                return (kind, value + imm) if kind in ("const", "indexed") else (None, 0)
            if op == 0x23 and rt == reg:
                kind, value = define(at, rs)
                if kind in ("const", "indexed"):
                    return "table", value + imm
                return ("table of tables", value) if kind == "table" and not imm else (None, 0)
            if op == 0 and w and rd == reg:
                if w & 0x3F not in (0x21, 0x2D):
                    break
                sides = [define(at, r) for r in (rs, rt) if r]
                known = [s for s in sides if s[0] == "const"]
                if len(sides) == 1:
                    return sides[0]
                return ("indexed", known[0][1]) if len(known) == 1 else (None, 0)
            if op in (8, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x19, 0x1A, 0x1B, 0x20, 0x21, 0x24, 0x25, 0x26, 0x27, 0x37) and rt == reg:
                break
        return None, 0

    return define(pos, reg, pos + 1)


def inspect(container):
    data = load(container)
    found = handlers(data)
    if not found:
        raise EffectScriptError(f"{container:05d} has no VM table")
    start, step, variant = interpreter(data, found[1])
    scripts, unresolved = entries(data, start)
    return dict(data=data, table=found[0], handlers=found[1], start=start, step=step,
                variant=variant, entries=scripts, unresolved=unresolved)


def mismatches(blocks, data):
    return [a for a, b in blocks
            if not 0 <= a - BASE <= len(data) - len(b) or data[a - BASE:a - BASE + len(b)] != b]


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    address = lambda s: int(s, 0)
    for name in ("dis", "trace"):
        p = sub.add_parser(name)
        p.add_argument("container", type=int)
        p.add_argument("--entry", type=address, action="append")
    p = sub.add_parser("asm")
    p.add_argument("source", type=Path)
    p.add_argument("--compare", type=int, metavar="CONTAINER")
    p.add_argument("--out-dir", type=Path)
    p = sub.add_parser("check")
    p.add_argument("container", type=int, nargs="*")
    args = ap.parse_args(argv)

    if args.cmd == "asm":
        blocks = assemble(args.source.read_text())
        for addr, code in blocks:
            print(f"{addr:#010x} {len(code)} bytes")
            if args.out_dir:
                args.out_dir.mkdir(parents=True, exist_ok=True)
                (args.out_dir / f"{addr:08X}.bin").write_bytes(code)
        if args.compare is not None:
            bad = mismatches(blocks, load(args.compare))
            print("DIFFERS at " + ", ".join(map(hex, bad)) if bad else "MATCH")
            return bool(bad)
        return 0

    if args.cmd == "check":
        ids = args.container or sorted(int(p.stem[-5:]) for p in AUDIT.glob("overlay-group11-file*.bin"))
        images = scripts = instructions = size = failed = 0
        for cid in ids:
            if not args.container and not handlers(load(cid)):
                continue
            vm = inspect(cid)
            images += 1
            scripts += len(vm["entries"])
            blocks = assemble(disassemble(vm["data"], vm["entries"])) if vm["entries"] else []
            bad = mismatches(blocks, vm["data"])
            code = walk(vm["data"], vm["entries"])
            covered = sum(len(b) for _, b in blocks)
            if bad or covered != sum(4 * LENGTHS[i[0]] for i in code.values()) or vm["unresolved"] or not blocks:
                failed += 1
                print(f"{cid:05d}: FAIL blocks {list(map(hex, bad))} unresolved starts {list(map(hex, vm['unresolved']))}")
            instructions += len(code)
            size += covered
        print(f"{images} images, {scripts} scripts, {instructions} instructions, {size} bytes, {failed} failed")
        return bool(failed or not images)

    vm = inspect(args.container)
    chosen = args.entry or vm["entries"]
    if args.cmd == "dis":
        print(f"; container {args.container:05d}, handlers {vm['table']:#010x}, {vm['variant']} loop")
        for addr in vm["unresolved"]:
            print(f"; script of the start call at {addr:#010x} could not be found")
        print(disassemble(vm["data"], chosen), end="")
        return 0
    for entry in chosen:
        print(f"; {entry:#010x}")
        for tick, addr, op, arg, words in trace(vm["data"], entry):
            print(f"{tick:6} {addr:#010x} {format_instruction(op, arg, words)}")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except EffectScriptError as e:
        sys.exit(f"effect_script: {e}")
