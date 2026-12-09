"""Rebuild the generated-UV mesh renderers with EE GCC and verify the GIF channel protocol and VU packet operations at every placement."""
from pathlib import Path
import json
import struct
import subprocess
import tempfile
from color import verify_colors

ROOT = Path(__file__).resolve().parents[4]
SOURCE = Path(__file__).resolve().parents[1] / "ovl_09044_draw_generated_uv_mesh.c"
CALLS = [0x2B3888, 0x2B73D8, 0x2D1AB8, 0x2B39C0]
STORES = [(1, 16), (2, 64), (3, 112), (4, 0), (5, 48), (6, 96)]


def run(*args):
    return subprocess.check_output(args, cwd=ROOT, text=True)


def words(data):
    return [word for word, in struct.iter_unpack("<I", data)]


def vu(code):
    # Register allocation may change the GPR on a COP2 transfer.
    return [w if (w >> 21 & 31) >= 16 else w & ~(31 << 16) for w in code if w >> 26 == 18]


def packet(code, calls=CALLS):
    begin = next(i for i, w in enumerate(code) if w >> 26 == 54 and (w >> 16 & 31) == 15)
    body = code[begin:]
    assert [(w >> 16 & 31, w & 65535) for w in body if w >> 26 == 62] == STORES
    packet_reg = next(w >> 21 & 31 for w in body if w >> 26 == 62)
    assert [w & 65535 for w in body if w >> 26 == 31 and w >> 21 & 31 == packet_reg] == [32, 80, 128]
    assert all(any(w >> 26 == 37 and w & 65535 == off for w in code) for off in (0, 2, 4, 20, 22, 24))
    assert [(w & 0x3ffffff)*4 for w in code if w >> 26 in (2, 3) and (w & 0x3ffffff)*4 < 0x1000000] == calls


def gif_channels(code):
    """Trace statically known register values for the three CHCR polling regions.

    On the fallthrough from a busy loop, the tested 0x100 bit is zero.
    TADR is guarded by a sentinel comparison; QWC and CHCR must follow the join.
    """
    base = 0x1000a000
    polls = [i for i,w in enumerate(code) if w >> 26 == 12 and w & 65535 == 0x100]
    assert len(polls) == 3
    for i, poll in enumerate(polls):
        reg = code[poll] >> 16 & 31
        j = next(j for j in range(poll+1,poll+9) if code[j] >> 26 == 5)
        branch = code[j]
        assert {branch >> 21 & 31, branch >> 16 & 31} == {0,reg}
        assert (branch & 0xffff) >= 0x8000
        if i == 2:
            continue
        known = {0:0, reg:0}
        # Retail keeps the GIF address register from the preceding load.
        load = next(code[k] for k in range(poll-1,poll-10,-1) if code[k] >> 26 == 35)
        loadbase = load >> 21 & 31
        if loadbase != reg:
            known[loadbase] = (base - struct.unpack('<h', struct.pack('<H',load & 65535))[0]) & 0xffffffff
        effects = []
        guard = None
        tagged = set()
        for pc in range(j+1,min(j+100,len(code))):
            w = code[pc]
            op,rs,rt,rd = w>>26,w>>21&31,w>>16&31,w>>11&31
            imm = w & 65535
            signed = imm if imm < 0x8000 else imm-65536
            src,tgt = known.get(rs),known.get(rt)
            dest = None
            value = None
            bus_pointer = False
            if op in (4,21) and {src,tgt} == {'TADR',0xffffffff}:
                guard = (pc,pc+1+signed,op)
            elif op == 35:
                dest=rt
                if isinstance(src,int) and (src+signed)&0xffffffff == base+48:
                    value='TADR'
            elif op == 43 and isinstance(src,int):
                addr=(src+signed)&0xffffffff
                if addr in (base,base+32,base+48):
                    effects.append((pc,addr,tgt,rt in tagged))
                    if addr == base:
                        break
            elif op == 15:
                dest,value=rt,imm<<16
            elif op in (8,9,13,12):
                dest=rt
                if isinstance(src,int):
                    value=({8:src+signed,9:src+signed,13:src|imm,12:src&imm}[op])&0xffffffff
            elif op == 0 and w and (w&63) in (36,37):
                dest=rd
                if isinstance(src,int) and isinstance(tgt,int):
                    value=src&tgt if w&63==36 else src|tgt
                if w&63==37 and 0x80000000 in (src,tgt):
                    bus_pointer = True
            elif op == 0 and w and (w&63) in (0,2,3,16,18,24,32,33,45):
                dest=rd
            if dest:
                known[dest]=value
                if bus_pointer:
                    tagged.add(dest)
                else:
                    tagged.discard(dest)
        assert [x[1] for x in effects] == [base+48,base+32,base]
        tadr,qwc,chcr=effects
        assert guard and tadr[3] and qwc[2]==0 and chcr[2]==0x105
        pc,join,op=guard
        # beq skips the write when TADR == -1; bnel writes only in its taken delay slot.
        assert (pc < tadr[0] < join if op==4 else tadr[0]==pc+1)
        assert qwc[0]>=join


def projection_transfers(code):
    """Check matrix, input and output vector accesses up to the UV generator call."""
    uv_generator_call = (3 << 26) | (0x2D1AB8 >> 2)
    end = code.index(uv_generator_call)
    start = next(i for i, w in enumerate(code[:end]) if w >> 26 == 54 and (w >> 16 & 31) == 24)
    return [(w >> 26, w >> 16 & 31, w & 0xffff) for w in code[start:end] if w >> 26 in (54, 62)]


def check_projection_layout(code, shift, has_group_color):
    """Trace each vertex index to the address passed to its VU geometry load."""
    load = next(i for i, word in enumerate(code) if word >> 26 == 54 and (word >> 16 & 31) == 15)
    start = max(i for i in range(load) if code[i] >> 26 == 37 and code[i] & 65535 == 0)
    indices = {}
    seen = []
    for word in code[start:load + 12]:
        op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
        if op == 37:
            indices[rt] = (word & 65535, 0, None)
        elif op == 0 and word & 63 in (0, 56) and rt in indices:
            offset, _, base = indices[rt]
            indices[rd] = (offset, word >> 6 & 31, base)
        elif op == 0 and word & 63 in (32, 33):
            index, base = (rs, rt) if rs in indices else (rt, rs)
            if index in indices:
                offset, scale, _ = indices[index]
                indices[rd] = (offset, scale, base)
        elif op == 54 and rt in (15, 16, 17):
            assert word & 65535 == 0
            seen.append((rt, *indices[rs]))
            if rt == 17:
                break
    assert [(lane, offset, scale) for lane, offset, scale, _ in seen] == [
        (15, 0, shift), (16, 2, shift), (17, 4, shift)]
    assert len({base for _, _, _, base in seen}) == 1
    group_color_stores = [word for word in code if word >> 26 == 62 and word & 65535 == 0x2e0]
    assert len(group_color_stores) == int(has_group_color)


def check_family(source, offset, size, calls, vu_count, lit, cid=9044, compact=False):
    def check(code):
        packet(code, calls)
        gif_channels(code)
        verify_colors(code, lit)
        check_projection_layout(code, 4 if compact else 5, not compact)

    rows=json.loads((ROOT/'build/overlay-map/functions.json').read_text())['functions']
    ref=next(x for x in rows if x['container']==cid and x['offset']==offset)
    family=[x for x in rows if x['hash_res']==ref['hash_res']]
    with tempfile.TemporaryDirectory() as tmp:
        tmp=Path(tmp)
        unit,fixed,script,elf,blob=[tmp/n for n in ('unit.o','fixed.o','unit.ld','unit.elf','unit.bin')]
        run('tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc','-O2','-G0','-g0','-Iinclude','-c',source,'-o',unit)
        run('mipsel-linux-gnu-objcopy',unit,fixed)
        symbols=[s for s in run('mipsel-linux-gnu-nm','-u',fixed).split() if s!='U']
        linked={}
        for row in family:
            addr=int(row['addr'],16)
            if addr not in linked:
                script.write_text(f'SECTIONS {{ . = {addr:#x}; .text : {{ *(.text) }} /DISCARD/ : {{ *(*) }} }}\n' +
                                  '\n'.join(f'{s} = 0x{s.split("_")[1]};' for s in symbols))
                run('mipsel-linux-gnu-ld','-EL','-T',script,fixed,'-o',elf)
                run('mipsel-linux-gnu-objcopy','-O','binary','-j','.text',elf,blob)
                linked[addr]=words(blob.read_bytes())
                check(linked[addr])
            retail_path=ROOT / f"build/overlay-audit/overlay-group11-file{row['container']:05d}.bin"
            off=row['offset']
            retail=words(retail_path.read_bytes()[off:off+size])
            check(retail)
            assert len(vu(retail))==vu_count and vu(retail)==vu(linked[addr])
            if not lit:
                assert projection_transfers(retail) == projection_transfers(linked[addr])
    print(f'{len(family)} placements, {len(linked)} link addresses, {vu_count} VU operations, nine packet stores and both GIF launches verified')


if __name__ == '__main__':
    check_family(SOURCE, 0x4fd0, 2112, CALLS, 112, False)
    check_family(SOURCE.with_name("ovl_09044_draw_lit_generated_uv_mesh.c"), 0x4818, 1976,
                 [0x2B3888, 0x2B73D8, 0x2B7320, 0x2D10D8, 0x2D1AB8, 0x2B39C0], 91, True)
    check_family(SOURCE.parents[1] / "09335/ovl_09335_draw_lit_generated_uv_mesh.c", 0x4750, 1932,
                 [0x2B3888, 0x2B73D8, 0x2B7320, 0x2D10D8, 0x2D1AB8, 0x2B39C0], 89, True, cid=9335, compact=True)
    check_family(SOURCE.parents[1] / "09335/ovl_09335_draw_generated_uv_mesh.c", 0x4ee0, 2088,
                 CALLS, 110, False, cid=9335, compact=True)
