"""Find reads from the incoming callback record, tracking the address in copied registers."""


def message_reads(rom, entry):
    regs = {4: 0}
    fields = set()
    for pc in range(entry, entry + 0x800, 4):
        x = rom[pc]
        op = x >> 26
        s = x >> 21 & 31
        t = x >> 16 & 31
        rd = x >> 11 & 31
        f = x & 63
        off = (x & 0xFFFF) - ((x & 0x8000) << 1)
        if op in (32, 33, 35, 36, 37, 49, 54, 55, 30) and s in regs:
            disp = regs[s] + off
            size = {32: 1, 36: 1, 33: 2, 37: 2, 35: 4, 49: 4, 54: 16, 55: 8, 30: 16}[op]
            if 0 <= disp < 32:
                fields.add((disp, size))
        if op in (9, 25) and s in regs:
            regs[t] = regs[s] + off
        elif (
            op == 0
            and f in (33, 37, 45)
            and ((s in regs and not t) or (t in regs and not s))
        ):
            regs[rd] = regs[s or t]
        elif op in (9, 15, 25, 32, 33, 35, 36, 37, 55, 30):
            regs.pop(t, None)
        elif op == 0 and f not in (8, 9):
            regs.pop(rd, None)
        if op in (2, 3) or (op == 0 and f in (8, 9)):
            if op in (2, 3):
                # Include argument loads in the transfer delay slot.
                y = rom[pc + 4]
                base = y >> 21 & 31
                op2 = y >> 26
                if base in regs and op2 in (35, 36, 37, 49):
                    disp = regs[base] + ((y & 65535) - ((y & 32768) << 1))
                    if 0 <= disp < 32:
                        fields.add((disp, {35: 4, 36: 1, 37: 2, 49: 4}[op2]))
            break
    return sorted(fields)
