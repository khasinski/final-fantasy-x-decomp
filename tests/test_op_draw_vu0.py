#!/usr/bin/env python3
"""Compare the C version of the model and shape drawers of src/game/op with their assembly
(python3 -P tests/test_op_draw_vu0.py).

As in test_vu0_helpers.py the assembly comes from the headers and runs in an interpreter; this one also knows loops, delay
slots, the 64-bit and MMI integer instructions and the two DMA channels. Both sides start from the same memory image. The
scratchpad block holds pointers, so the C side converts it from the EE layout before a run and back after it."""
import ctypes, os, random, re, shutil, struct, subprocess, sys, tempfile, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from test_vu0_helpers import Machine, Program, ROOT, U32, b2f, closing, f2b, join, s32, same, split, split_top, sqrt

ORIGIN = 0x200000            # EE address of the memory image
SPR, PRIM, VTX, ROWS, CLIP, VIEW, ENV, TABLE, SYMS, MATS, OMD, IMAGE, PACKET, SIZE = (
    0, 0x10000, 0x20000, 0x24000, 0x28000, 0x2C000, 0x30000, 0x34000, 0x60000, 0x70000, 0x78000, 0x80000, 0x100000, 0x140000)
BOUNDS, TEXSIZE, FOG = SYMS, SYMS + 0x100, SYMS + 0x200
SYMBOLS = {"g_OpTexSizeTable": TEXSIZE, "g_OpFogParam": FOG, "g_OpFogParamScale": FOG + 0x10}
# members of ModelRenderScratch that are "m" operands (checked against the C layout in ModelDrawOffsetCheck of op_md_vu0.h)
MEMBERS = {"triangles": 0x1E0, "quads": 0x1E4, "state.request.packet": 0x334, "packetBytes": 0x2C0}
OFFSETS = {"savedS2": 0x3D0, "color": 0x350, "uvScroll[0]": 0x360, "uvScroll[1]": 0x364, "specular": 0x370, "packet": 0x34,
           "matrix": 0x20, "points": 0x38, "secondMatrix": 0x44, "vertices": 0x394, "fog": 0x39C, "vc": 0x12,
           "bounds[0]": 0x30, "bounds[1]": 0x40, "bounds[2]": 0x50}
VERTICES = 48

MACROS = """TRI_UNLIT TRI_LIT ENV_TRI_VCOL ENV_QUAD_VCOL ENV_TRI_FLAT SHADOW_TRI_UNTEX SHADOW_TRI_TEX SHADOW_QUAD_UNTEX SHADOW_QUAD_TEX
    FOG_TRI_UNTEX FOG_TRI_TEX FOG_QUAD_UNTEX FOG_QUAD_TEX ONE8_FOG_TRI_UNTEX ONE8_FOG_TRI_TEX ONE8_FOG_QUAD_UNTEX ONE8_FOG_QUAD_TEX
    CLIP_TRI_UNTEX CLIP_TRI_TEX CLIP_QUAD_UNTEX CLIP_QUAD_TEX DIRECT_TRI_UNTEX DIRECT_TRI_TEX DIRECT_QUAD_UNTEX DIRECT_QUAD_TEX
    DIRECT_TRI_UNTEX_20 DIRECT_TRI_TEX_22 DIRECT_TRI_UNTEX_LIT DIRECT_TRI_TEX_LIT DIRECT_QUAD_UNTEX_LIT DIRECT_QUAD_TEX_LIT
    OT_FOG_TRI_UNTEX OT_FOG_TRI_TEX OT_FOG_QUAD_UNTEX OT_FOG_QUAD_TEX ONE8_TRI_UNTEX ONE8_TRI_TEX ONE8_QUAD_UNTEX ONE8_QUAD_TEX
    OT_TRI_UNTEX OT_TRI_TEX OT_QUAD_UNTEX OT_QUAD_TEX OT_TRI_UNTEX_LIT OT_TRI_TEX_LIT OT_QUAD_UNTEX_LIT OT_QUAD_TEX_LIT""".split()
FOUR = {"TRI_UNLIT", "DIRECT_TRI_UNTEX", "DIRECT_TRI_TEX", "DIRECT_QUAD_UNTEX", "DIRECT_QUAD_TEX", "DIRECT_TRI_UNTEX_20",
        "OT_TRI_UNTEX", "OT_TRI_TEX", "OT_QUAD_UNTEX", "OT_QUAD_TEX"} | {m for m in MACROS if m.startswith(("SHADOW", "CLIP")) and m != "SHADOW_QUAD_TEX"}   # no rows argument

# name: C statements. m = memory image, spr, req = the request in the scratchpad, omd, prim, count
CASES = {}
for name in MACROS:
    args = "prim, count, spr, vtx" + ("" if name in FOUR else ", rows")
    body = "OP_MD_LOAD_CLIP_BOUNDS(bounds); "
    if name.startswith("ONE8"):
        body += "OP_MD_INIT_ONE8_OT(spr); "
    body += "OP_MD_DRAW_%s(%s);" % (name, args)
    if name.startswith("ONE8"):
        body += " OP_MD_FLUSH_ONE8_OT(spr);"
    CASES[name] = body
CASES.update({
    "DIRECT_STRIP": "OP_MD_LOAD_CLIP_BOUNDS(bounds); OP_MD_DRAW_DIRECT_STRIP(prim, count, spr, vtx, stripEnd);",
    "TRANSFORM_VERTS": "OP_MD_TRANSFORM_VERTS(omd, req, spr);",
    "TRANSFORM_VERTS_DUAL": "OP_MD_TRANSFORM_VERTS_DUAL(omd, req, spr);",
    "TRANSFORM_VERTS_S16_DUAL": "OP_MD_TRANSFORM_VERTS_S16_DUAL(omd, req, spr);",
    "TRANSFORM_VERTS_ONE8": "OP_MD_TRANSFORM_VERTS_ONE8(omd, req, spr);",
    "TRANSFORM_VERTS_S16_FOG": "OP_MD_TRANSFORM_VERTS_S16_FOG(omd, req, spr, fogParam);",
    "UV_SCROLL_AND_KICK_STATE": "OP_MD_UV_SCROLL_AND_KICK_STATE(req, spr);",
    "OT_UV_SCROLL": "OP_MD_OT_UV_SCROLL(spr, sizes, word, word2);",
    "ENV_UV_SCROLL_AND_KICK": "OP_MD_ENV_UV_SCROLL_AND_KICK(spr, sizes, word, word2);",
    "KICK_STATE": "OP_MD_KICK_STATE(spr); OP_MD_WAIT_GIF_DMA();",
    "UNPACK_COLOR": "OP_MD_UNPACK_COLOR(word); OP_MD_STORE_COLOR(spr);",
    "UNPACK_SPECULAR": "OP_MD_UNPACK_SPECULAR(prim, spr);",
    "UNPACK_PRIM_COLOR": "OP_MD_UNPACK_PRIM_COLOR(prim, spr);",
    "INIT_FOG_SPECULAR": "OP_MD_INIT_FOG_SPECULAR(prim, count, word, spr);",
    "CLIP_VERT_F32": "OP_MD_LOAD_CLIP_MTX(mat, mat2, zbias); OP_MD_TRANSFORM_CLIP_VERT_F32(points, vtx, rows, clip);",
    "CLIP_VERT_S16": "OP_MD_LOAD_CLIP_MTX(mat, mat2, zbias); OP_MD_TRANSFORM_CLIP_VERT_S16(packed, vtx, rows, clip);",
    "LIGHT_NORMAL_S16": "OP_MD_LOAD_LIGHT_MATRICES(mat, req); OP_MD_LIGHT_NORMAL_S16(packed, rows);",
    "SKIN": "OP_MD_SKIN_TRANSFORM_AND_LIGHT(req, omd, count, rows, vtx);",
    "LIGHT4": "OP_MD_LIGHT4_MATRIX(out, mat, mat2);",
    "LIGHT4_NONEG": "OP_MD_LIGHT4_MATRIX_NONEG(out, mat, mat2);",
    "LIGHT_NORMALS_FFX": "OP_MD_LIGHT_NORMALS_FFX(omd, req, spr, rows);",
    "POINT_LIGHT_FFX_FOG": "OP_MD_KEEP_FOG(fogParam, spr); OP_MD_KEEP_FOG_FADE(fogParam, spr); "
                           "OP_MD_POINT_LIGHT_FFX_FOG(omd, req, spr, rows, vna);",
    "POINT_LIGHT_S16": "OP_MD_POINT_LIGHT_LOAD(req); OP_MD_POINT_LIGHT_S16(omd, req, spr);",
    "POINT_LIGHT_FLOAT": "OP_MD_POINT_LIGHT_LOAD(req); OP_MD_POINT_LIGHT_FLOAT(omd, req, spr);",
    "REFLECT_UV": "OP_MD_REFLECT_UV(omd, req, out, 128, 64);",
    "OT_LINK": "OP_OT_LINK_PACKET(table, pkt, index, count); pkt = pkt + 0x100; OP_OT_LINK_PACKET(table, pkt, index, count);",
})
for name in "SPRITE SPRITE_DUAL SPRITE_FOG QUAD QUAD_DUAL QUAD_FOG".split():
    CASES["SHAPE_" + name] = ("OP_VU0_LOAD_CLIP_BOUNDS(bounds); "
                              "OP_SHAPE_TRANSFORM_%s(shape, draw, verts, attrs, pkt, drawn);" % name)

POINTERS = {"stripEnd": SYMS + 0x300, "prim": PRIM, "vtx": VTX, "rows": ROWS, "clip": CLIP, "spr": SPR, "omd": OMD, "bounds": BOUNDS, "sizes": TEXSIZE,
            "fogParam": FOG, "mat": MATS, "mat2": MATS + 0x40, "points": VIEW, "packed": MATS + 0x400, "out": MATS + 0x800,
            "table": TABLE, "pkt": PACKET, "vna": OMD + 0x410, "shape": OMD + 0x1000, "draw": OMD + 0x2000,
            "verts": OMD + 0x1020, "attrs": OMD + 0x1800, "savedRows": OMD + 0x3100}
TYPES = {"spr": "void *", "omd": "OmdH *", "bounds": "ModelClipData *", "sizes": "u32 *", "shape": "OpShapePacket *", "verts": "s16 *"}

C_SOURCE = r'''
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/model_draw.h"
#include "ffx/types_atel.h"
#include "vu0.h"
#if !VU0_ASM
/* The fake channels do the transfer when the code looks at a channel the next time */
DmaChannelRegs testChannel[2];
u8 *testMemory, testLog[0x40000];
int testLogSize;
static DmaChannelRegs *testPoll(int i)
{
    DmaChannelRegs *c = &testChannel[i];
    if (c->chcr.word & 0x100) {
        c->chcr.word &= ~0x100;
        if (i == 0) {
            u8 *chain = testMemory + ((c->tadr - (u32)(uptr)testMemory) & 0x7FFFFFFF);
            u32 head[4] = { (u32)(chain - testMemory), c->chcr.word, c->qwc, ((*(u16 *)chain & 0x7F) + 1) * 16 };
            __builtin_memcpy(testLog + testLogSize, head, 16);
            __builtin_memcpy(testLog + testLogSize + 16, chain, head[3]);
            testLogSize += 16 + head[3];
        } else {
            __builtin_memcpy(testMemory + (u32)(c->madr - (u32)(uptr)testMemory), testMemory + (u32)(c->sadr - (u32)(uptr)testMemory),
                             c->qwc * 16);
        }
    }
    return c;
}
#undef DMA_GIF_CHANNEL
#undef DMA_FROM_SPR_CHANNEL
#define DMA_GIF_CHANNEL testPoll(0)
#define DMA_FROM_SPR_CHANNEL testPoll(1)
Vu0Regs vu0_regs = VU0_REGS_INIT;
u32 g_OpTexSizeTable[16];
u8 g_OpFogParamScale[16] __attribute__((aligned(16)));
#endif
#include "op_md_scratch.h"
#if !VU0_ASM
#include "ffx/particle_work_ext.h"
OpFogParam g_OpFogParam __attribute__((aligned(16)));
#endif
#include "op_md_vu0.h"
#include "op_shape_vu0.h"
#include "op_light_vu0.h"
#if !VU0_ASM
/* The scratchpad in the EE layout at ee, pointers as addresses */
#define WORD(off) (*(u32 *)(ee + (off)))
#define PTR(field, off) \
    if (in) *(void **)&(field) = WORD(off) ? m + (WORD(off) - 0x200000) : 0; else WORD(off) = (field) ? (u32)((u8 *)(field) - m) + 0x200000 : 0
#define DATA(field, off, n) if (in) __builtin_memcpy(&(field), ee + (off), n); else __builtin_memcpy(ee + (off), &(field), n)
static void convert(u8 *m, ModelRenderScratch *s, u8 *ee, int in)
{
    OpMdDrawReq *r = &s->state.request;
    if (in) __builtin_memcpy(s, ee, 0x180);
    DATA(*((u8 *)s + 0x1A0), 0x1A0, 0x38);
    PTR(s->orderingTable, 0x180); DATA(s->triangles, 0x1E0, 8); DATA(s->primitiveTag, 0x1F0, 16); DATA(s->clipMatrix, 0x200, 64);
    DATA(s->modelMatrix, 0x240, 64); DATA(s->clipTag, 0x280, 16); PTR(s->activeTag, 0x290); DATA(s->packetBytes, 0x2C0, 4);
    PTR(s->dmaStart, 0x2D0); PTR(s->primitiveStart, 0x2D4); PTR(s->bucket, 0x2D8); DATA(s->adTag, 0x2E0, 16);
    DATA(r->flags, 0x300, 4); DATA(r->uv, 0x310, 8); PTR(r->matrix, 0x320); PTR(r->lightColors, 0x324); PTR(r->lightPositions, 0x328);
    PTR(r->localMatrix, 0x32C); PTR(r->packet, 0x334); PTR(r->geometry.points, 0x338); PTR(r->geometry.normals, 0x33C);
    PTR(r->secondMatrix, 0x344); DATA(r->baseLevel, 0x34C, 2); DATA(s->state.shading.color, 0x350, 0x30);
    PTR(s->normals, 0x390); PTR(s->vertices, 0x394); PTR(s->clip, 0x398); PTR(s->fog, 0x39C);
    if (in) *(void **)((u8 *)s + 0x400) = m + (WORD(0x400) - 0x200000);
}
/* The packets of each bucket: walks the links from an entry to the next one */
static void readTable(u8 *m, u8 *raw, u32 *out)
{
    OpChain10 *table = (OpChain10 *)raw;
    int i, n = 0;
    for (i = 0; i < 0x1000; i++) {
        OpChain10 *p = table[i].next;
        while (p != &table[i + 1]) { out[n++] = i; out[n++] = (u8 *)p - m; p = p->next; if (n > 2000) break; }
        if (((u8 *)table[i].last - m) == 0) out[n++] = 0xFFFFFFFF;
    }
    out[n] = 0xFFFFFFFE;
}
static void begin(u8 *m)
{
    OpChain10 *table = (OpChain10 *)(m + %(TABLE)d);
    int i;
    testMemory = m; testLogSize = 0;
    __builtin_memset(testChannel, 0, sizeof(testChannel));
    __builtin_memcpy(g_OpTexSizeTable, m + %(TEXSIZE)d, 64);
    __builtin_memcpy(&g_OpFogParam, m + %(FOG)d, 0x50);
    __builtin_memcpy(g_OpFogParamScale, m + %(FOG)d + 0x10, 16);
    for (i = 0; i < 0x1000; i++) { table[i].next = &table[i + 1]; table[i].last = &table[i]; }
    convert(m, (ModelRenderScratch *)m, m + %(IMAGE)d, 1);
}
static void end(u8 *m, u32 *links)
{
    testPoll(0); testPoll(1);
    convert(m, (ModelRenderScratch *)m, m + %(IMAGE)d, 0);
    readTable(m, m + %(TABLE)d, links);
}
#endif
'''


class DrawMachine(Machine):
    def __init__(self, mem):
        self.m = mem
        self.bad = set()
        self.vf = [[None] * 4 for _ in range(32)]
        self.vf[0] = [0, 0, 0, f2b(1.0)]
        self.acc, self.gpr = [None] * 4, {0: [0] * 4}
        self.q = self.i = None
        self.status = self.mac = self.clip = self.r = 0
        self.time, self.history = 0, [(-9, 0)]
        self.ready = [-9] * 32               # time at which the last result for a register can be read
        self.hi = self.lo = None
        self.dma = {0x1000A000: {}, 0x1000D000: {}}
        self.log = []
        self.count = 0
        self.cache = {}

    # memory: flat, from ORIGIN; addresses in the uncached view are the same memory
    def where(self, addr, size):
        off = (addr & 0x1FFFFFFF) - ORIGIN
        assert 0 <= off and off + size <= SIZE, hex(addr)
        return off

    def load(self, addr, n):
        page = addr & 0x1FFFF000
        if page in self.dma:
            v = self.dma[page].get(addr & 0xFFF, 0)
            return [v & ~0x100 if addr & 0xFFF == 0 else v]
        o = self.where(addr, n * 4)
        v = list(struct.unpack_from("<%dI" % n, self.m, o))
        if self.bad:
            v = [None if not self.bad.isdisjoint(range(o + 4 * i, o + 4 * i + 4)) else x for i, x in enumerate(v)]
        return v

    def store(self, addr, lanes):
        if addr & 0x1FFFF000 in self.dma:
            page = addr & 0x1FFFF000
            self.dma[page][addr & 0xFFF] = lanes[0]
            if addr & 0xFFF == 0 and lanes[0] & 0x100:
                self.transfer(page, self.dma[page])
            return
        o = self.where(addr, len(lanes) * 4)
        for i, x in enumerate(lanes):
            p = o + 4 * i
            if x is None:
                self.bad.update(range(p, p + 4))
            else:
                struct.pack_into("<I", self.m, p, x)
                if self.bad:
                    self.bad.difference_update(range(p, p + 4))

    def store_bytes(self, addr, data):
        o = self.where(addr, len(data))
        for i, b in enumerate(data, o):
            self.m[i] = b
            self.bad.discard(i)

    def transfer(self, page, regs):
        if page == 0x1000A000:
            chain = (regs[0x30] & 0x7FFFFFFF) - ORIGIN
            n = ((struct.unpack_from("<H", self.m, chain)[0] & 0x7F) + 1) * 16
            self.log.append((chain, regs[0] & ~0x100, regs[0x20], bytes(self.m[chain:chain + n]),
                             {i - chain for i in range(chain, chain + n) if i in self.bad} if self.bad else set()))
        else:
            a, b, n = regs[0x80] - ORIGIN, regs[0x10] - ORIGIN, regs[0x20] * 16
            self.m[b:b + n] = self.m[a:a + n]
            for i in range(n):
                (self.bad.add if a + i in self.bad else self.bad.discard)(b + i)

    def run(self, text, ops):
        if text not in self.cache:
            lines = [l.split("#")[0].strip() for l in re.split(r"\n|;", text)]
            code, labels = [], {}
            for l in lines:
                m = re.match(r"(\w+):\s*", l)
                while m:
                    labels.setdefault(m[1], []).append(len(code))
                    l = l[m.end():]
                    m = re.match(r"(\w+):\s*", l)
                if l and not l.startswith(".set"):
                    op, _, rest = l.partition(" ")
                    code.append((op, [a.strip() for a in rest.split(",")] if rest.strip() else []))
            self.cache[text] = code, labels
        code, labels = self.cache[text]
        pc, jump = 0, None
        while pc < len(code):
            op, args = code[pc]
            self.count += 1
            assert self.count < 3000000, "endless loop"
            target = self.instruction(op, args, ops)
            pc += 1
            if jump is not None:
                assert target is None, "branch in a delay slot"
                pc, jump = jump, None
            elif target == "skip":
                pc += 1
            elif target:
                n, way = target[:-1], target[-1]
                jump = (min(p for p in labels[n] if p >= pc) if way == "f" else max(p for p in labels[n] if p < pc))

    def instruction(self, op, args, ops):
        op = op.replace(".ni", "")
        self.time += op[0] == "v" or "c2" in op
        del self.history[:-12]
        if op[0] == "v":
            # an instruction waits for its operands: a vdiv right after the vmaddw of its divisor also makes the flags current
            read = [int(m[1]) for a in args[1:] for m in [re.match(r"\$vf(\d+)", a)] if m]
            self.time = max([self.time] + [self.ready[n] for n in read])
            self.vu(op, args)
            m = re.match(r"\$vf(\d+)", args[0]) if args else None
            if m and op[:5] not in ("vclip", "vdiv", "vsqrt"):
                self.ready[int(m[1])] = self.time + 4
            if op in ("vmulw.xyz", "vmulq.xyz"):     # the w next to a scaled vector is a left-over
                self.vf[int(re.match(r"\$vf(\d+)", args[0])[1])][3] = None
            return None
        if op == ".word":
            w = int(args[0], 16)
            if w & 0xFE0007FF == 0x4A0001FF:         # vclipw
                lanes, limit = w >> 21 & 15, abs(b2f(self.vf[w >> 16 & 31][3]))
                new = 0
                for k in range(3):
                    if lanes >> 3 - k & 1:
                        f = b2f(self.vf[w >> 11 & 31][k])
                        new |= (f > limit) << 2 * k | (f < -limit) << 2 * k + 1
                self.clip = (self.clip << 6 | new) & 0xFFFFFF
            else:
                assert w & 0xFFE0FFFF == 0x4A0003BD, hex(w)
                self.q = sqrt(self.vf[w >> 16 & 31][0])
            return None

        def reg(a):
            if a[0] == "%":
                return ops[int(a[1:])]
            return self.gpr.setdefault(int(a[1:]), [None] * 4)

        def imm(a):
            if "%" not in a:
                return eval(a) if a else 0
            m = re.fullmatch(r"%(hi|lo)\((\w+)\)", a)
            if m:
                v = SYMBOLS[m[2]] + ORIGIN
                lo = (v & 0xFFFF ^ 0x8000) - 0x8000
                return lo if m[1] == "lo" else v - lo >> 16
            return eval(re.sub(r"%(\d+)", lambda m: str(ops[int(m[1])][0]), a))

        def addr(a):
            if "(" not in a:                         # an "m" operand: its address
                return ops[int(a[1:])][0]
            i = a.rindex("(")
            return reg(a[i + 1:-1])[0] + imm(a[:i]) & U32

        def set128(a, v):
            if a != "$0":
                reg(a)[:] = v

        def set64(a, v):
            set128(a, ([None, None] if v is None else [v & U32, v >> 32 & U32]) + reg(a)[2:])     # the upper half stays

        def get64(a):
            r = reg(a)
            if r[0] is None or r[1] is None:
                return None
            v = r[1] << 32 | r[0]
            return v - (1 << 64) if v >> 63 else v

        def set32(a, v):
            set64(a, None if v is None else s32(v & U32))
        low = lambda a: None if reg(a)[0] is None else s32(reg(a)[0])
        each = lambda f, *a: [None if None in x else f(*x) & U32 for x in zip(*a)]
        if op == "lqc2":
            n = int(args[0][3:])
            if n:
                self.vf[n] = self.load(addr(args[1]), 4)
        elif op == "sqc2":
            self.store(addr(args[1]), self.vf[int(args[0][3:])])
        elif op == "qmtc2":
            self.vf[int(args[1][3:])] = list(reg(args[0]))
        elif op == "qmfc2":
            set128(args[0], self.vf[int(args[1][3:])])
        elif op == "cfc2":
            set32(args[0], self.clip if args[1] == "$vi18" else self.seen_flags(5))
        elif op == "lq":
            set128(args[0], self.load(addr(args[1]), 4))
        elif op == "ld":
            set128(args[0], self.load(addr(args[1]), 2) + reg(args[0])[2:])
        elif op == "lw":
            set32(args[0], self.load(addr(args[1]), 1)[0])
        elif op == "lwu":
            set64(args[0], self.load(addr(args[1]), 1)[0])
        elif op in ("lh", "lhu", "lb", "lbu"):
            f = {"lh": "<h", "lhu": "<H", "lb": "<b", "lbu": "<B"}[op]
            set64(args[0], struct.unpack_from(f, self.m, self.where(addr(args[1]), 1))[0])
        elif op in ("sq", "sd", "sw"):
            self.store(addr(args[1]), reg(args[0])[:{"sq": 4, "sd": 2, "sw": 1}[op]])
        elif op in ("sh", "sb"):
            self.store_bytes(addr(args[1]), struct.pack("<I", reg(args[0])[0])[:1 + (op == "sh")])
        elif op == "la":
            set32(args[0], imm(args[1]))
        elif op == "lui":
            set32(args[0], imm(args[1]) << 16)
        elif op in ("addi", "addiu"):
            set32(args[0], low(args[1]) + imm(args[2]))
        elif op in ("add", "addu", "sub", "subu"):
            set32(args[0], low(args[1]) + low(args[2]) if op[0] == "a" else low(args[1]) - low(args[2]))
        elif op in ("daddu", "dadd"):
            a, b = get64(args[1]), get64(args[2])
            set64(args[0], None if a is None or b is None else a + b)
        elif op in ("and", "or"):
            a, b = get64(args[1]), get64(args[2])
            set64(args[0], None if a is None or b is None else a & b if op == "and" else a | b)
        elif op in ("andi", "ori"):
            a, b = get64(args[1]), int(args[2], 0) & 0xFFFF
            set64(args[0], None if a is None else a & b if op == "andi" else a | b)
        elif op in ("sll", "srl"):
            v = low(args[1])
            set32(args[0], v << int(args[2]) if op == "sll" else (v & U32) >> int(args[2]))
        elif op[:3] in ("dsl", "dsr"):
            k, v = int(args[2]) + 32 * op.endswith("32"), get64(args[1])
            if v is None:       # a shift by 32 or more does not need the upper half
                assert op == "dsll32", op
                v = reg(args[1])[0]
            set64(args[0], v << k if op[2] == "l" and op[3] == "l" else v >> k if op.startswith("dsra") else (v & (1 << 64) - 1) >> k)
        elif op in ("slt", "slti", "sltu", "sltiu"):
            a, b = get64(args[1]), imm(args[2]) if "i" in op else get64(args[2])
            if op.endswith("u"):
                a, b = a & (1 << 64) - 1, b & (1 << 64) - 1
            set64(args[0], int(a < b))
        elif op in ("mult", "multu"):
            self.lo = [low(args[-2]) * low(args[-1]) & U32]
        elif op in ("div", "divu"):
            a, b = low(args[1]), low(args[2])
            q = 0 if b == 0 else abs(a) // abs(b) * (1 if (a < 0) == (b < 0) else -1)
            self.lo, self.hi = [q & U32], [a - q * b & U32]
        elif op == "move":
            set64(args[0], get64(args[1]))
        elif op == "mflo":
            set32(args[0], self.lo[0])
        elif op == "mfhi":
            set32(args[0], self.hi[0])
        elif op == "pdivw":
            a, b = reg(args[0]), reg(args[1])
            self.lo, self.hi = [], []
            for k in (0, 2):            # 32-bit words 0 and 2, results sign-extended
                if a[k] is None or not b[k]:
                    self.lo, self.hi = self.lo + [None] * 2, self.hi + [None] * 2
                    continue
                x, y = s32(a[k]), s32(b[k])
                q = abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)
                self.lo += [q & U32, U32 * (q < 0)]
                self.hi += [x - q * y & U32, U32 * (x - q * y < 0)]
        elif op == "pmultw":
            a, b = reg(args[1]), reg(args[2])
            p = [None if None in (a[k], b[k]) else s32(a[k]) * s32(b[k]) for k in (0, 2)]
            r = [None if p[k // 2] is None else p[k // 2] >> 32 * (k & 1) & U32 for k in range(4)]
            set128(args[0], r)
            sx = lambda v: None if v is None else U32 * (v >> 31)
            self.lo, self.hi = [r[0], sx(r[0]), r[2], sx(r[2])], [r[1], sx(r[1]), r[3], sx(r[3])]
        elif op == "pmflo":
            set128(args[0], self.lo)
        elif op == "pmfhi":
            set128(args[0], self.hi)
        elif op == "pcpyld":
            set128(args[0], reg(args[2])[:2] + reg(args[1])[:2])
        elif op == "pcpyud":
            set128(args[0], reg(args[1])[2:] + reg(args[2])[2:])
        elif op == "pand":
            set128(args[0], each(lambda a, b: a & b, reg(args[1]), reg(args[2])))
        elif op == "paddw":
            set128(args[0], each(lambda a, b: a + b, reg(args[1]), reg(args[2])))
        elif op == "psubw":
            set128(args[0], [0] * 4 if args[1] == args[2] else each(lambda a, b: a - b, reg(args[1]), reg(args[2])))
        elif op == "psllw":
            set128(args[0], each(lambda a: a << int(args[2]), reg(args[1])))
        elif op == "psraw":
            set128(args[0], each(lambda a: s32(a) >> int(args[2]), reg(args[1])))
        elif op in ("prot3w", "pexew", "pexcw"):
            a = reg(args[1])
            set128(args[0], [a[k] for k in {"prot3w": (1, 2, 0, 3), "pexew": (2, 1, 0, 3), "pexcw": (0, 2, 1, 3)}[op]])
        elif op == "ppacw":
            set128(args[0], reg(args[2])[::2] + reg(args[1])[::2])
        elif op[:4] == "pext":
            n = {"b": 8, "h": 16, "w": 32}[op[5]]
            hi, lo = split(reg(args[1]), n), split(reg(args[2]), n)
            k = len(lo) // 2 if op[4] == "u" else 0
            set128(args[0], join([x for p in list(zip(lo, hi))[k:k + len(lo) // 2] for x in p], n))
        elif op == "b":
            return args[0]
        elif op in ("beq", "bne", "bnel"):
            eq = get64(args[0]) == get64(args[1])
            if op == "bnel":
                return "skip" if eq else args[2]
            return args[2] if eq == (op == "beq") else None
        elif op in ("beqz", "bnez", "blez", "bgtz", "bltz", "bgez"):
            v = get64(args[0])
            return args[1] if {"beqz": v == 0, "bnez": v != 0, "blez": v <= 0, "bgtz": v > 0, "bltz": v < 0, "bgez": v >= 0}[op] else None
        elif op == "break":
            raise AssertionError("break")
        else:
            assert op == "nop", "unknown instruction: %s %s" % (op, args)
        return None


def jumps_out(text):
    """Whether a statement jumps forward to a label that it does not define: the block goes on in the next statement"""
    return any(not re.search(r"(?m)^\s*%s:" % m[1], text[m.end():]) for m in re.finditer(r"\b(\d+)f\b", text))


class DrawProgram(Program):
    first = None        # template and operands of a statement that jumps into the next one
    def operand(self, e, env):
        m = re.search(r"([\w.\[\]]+)\s*\)\s*\)?\s*$", e) if "offsetof" in e or "*)0)" in e else None
        if m:
            field = m[1].split(".")[-1]
            v = OFFSETS[field]
            if "ModelRenderScratch" in e and field == "packet":
                v += 0x300
            if "ModelRenderScratch" in e and field == "secondMatrix":
                v += 0x300
            return [v, 0, None, None]
        e = re.sub(r"\s|\((?:const)?(?:u8|void|u32|int)\*?\)", "", e).strip("()")
        if re.fullmatch(r"\d+", e):
            return [int(e), 0, None, None]
        return env[e]

    def asm_statements(self, name):
        body = self.funcs[name][1]
        i = 0
        while True:
            m = re.compile(r"__asm__ (?:volatile)?\s*\(|__asm__\s*\(|pkt = pkt \+ 0x100").search(body, i)
            if not m:
                return
            if m[0][0] == "p":
                yield None
                i = m.end()
                continue
            end = closing(body, m.end() - 1)
            yield body[m.end():end]
            i = end

    def execute(self, name, env, machine):
        for text in self.asm_statements(name):
            if text is None:
                env["pkt"][0] += 0x100
                continue
            parts = split_top(text, ":")
            template = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', parts[0]))
            template = template.replace("\\n", "\n").replace("\\t", " ").replace("%%", "%")
            ops = []
            for part in parts[1:3]:
                for o in split_top(part, ","):
                    m = re.match(r'\s*"([^"]*)"\s*\(', o)
                    member = re.search(r"\(ModelRenderScratch\s*\*\)\s*\((\w+)\)\s*\)\s*->\s*([\w.]+)\s*\)\s*$", o)
                    if m and m[1] in ("m", "+m", "=m") and member:      # a member of the scratchpad block: its address
                        base = env[member[1]]
                        ops.append([base[0] + MEMBERS[member[2]] & U32] + list(base[1:]))
                    elif m and m[1] == "m":
                        ops.append(list(env[re.search(r"(\w+)\s*\)*\s*$", o)[1]]))
                    elif m:
                        ops.append(self.operand(o[m.end():].rstrip()[:-1], env))
            if self.first:                  # the second half of a block: one text with the first, its operands behind those of the first
                text, before = self.first
                template = text + "\n" + re.sub(r"%(\d+)", lambda m: "%%%d" % (int(m[1]) + len(before)), template)
                ops, self.first = before + ops, None
            if jumps_out(template):
                self.first = template, ops
                continue
            machine.run(template, ops)
        assert self.first is None, "a block without its second half"


def vec(rng, *ranges):
    return [rng.uniform(*r) for r in ranges]


def put(mem, off, fmt, *v):
    struct.pack_into("<" + fmt, mem, off, *v)


def at(off):
    return ORIGIN + off


def transform(m, v):
    return [f for f in (b2f(f2b(sum(m[k * 4 + i] * v[k] for k in range(4)))) for i in range(4))]


def build(name, rng):
    """A memory image with random but sensible data for one case"""
    mem = bytearray(SIZE)
    ee = IMAGE
    quad, tex = "QUAD" in name, "UNTEX" not in name
    # view: clip space x, y, z within +-w; screen centre 2048, 320 and 224 pixels to the edges
    lens, near, far = rng.uniform(1.0, 2.0), 20.0, 2000.0
    a, b = (far + near) / (far - near), -2 * far * near / (far - near)
    clip = [lens, 0, 0, 0, 0, lens, 0, 0, 0, 0, a, 1, 0, 0, b, 0]
    screen = [320 * lens, 0, 0, 0, 0, 224 * lens, 0, 0, 2048, 2048, 30000 * a + 33000, 1, 0, 0, 30000 * b, 0]
    put(mem, MATS, "16f", *screen), put(mem, MATS + 0x40, "16f", *clip)
    rot = lambda k: [f for r in range(3) for f in vec(rng, (-k, k), (-k, k), (-k, k), (0, 0))]
    put(mem, MATS + 0x80, "16f", *rot(1), *vec(rng, (-50, 50), (-50, 50), (300, 500)), 1)     # local
    put(mem, MATS + 0xC0, "16f", *[f for _ in range(4) for f in vec(rng, (-200, 200), (-200, 200), (100, 900), (1, 40))])   # lights
    put(mem, MATS + 0x100, "16f", *[f for _ in range(4) for f in vec(rng, (0, 100), (0, 100), (0, 100), (0, 1))])   # their colours
    put(mem, MATS + 0x140, "16f", *[f * (1.1 if i % 4 == 2 else 1) for i, f in enumerate(screen)])   # second projection
    if name.startswith("LIGHT4"):
        put(mem, MATS, "32f", *[rng.uniform(-5, 5) for _ in range(32)])
    if name == "LIGHT_NORMAL_S16":
        put(mem, MATS, "16f", *rot(1), 0, 0, 0, 0)
    put(mem, MATS + 0x400, "256h", *[rng.randint(-4000, 4000) for _ in range(256)])

    view = []
    for i in range(VERTICES):
        inside = i < VERTICES // 3
        z = rng.uniform(60, 900) if inside else rng.uniform(-60, 1200)
        k = (0.75 if inside else 1.9) * abs(z) / lens
        v = [b2f(f2b(x)) for x in vec(rng, (-k, k), (-k, k))] + [b2f(f2b(z)), 1.0]
        view.append(v)
        put(mem, VIEW + i * 16, "4f", *v)
        c, s = transform(clip, v), transform(screen, v)
        put(mem, CLIP + i * 16, "4f", *c)
        s = [s[0] / s[3], s[1] / s[3], s[2] / s[3], 1 / s[3]] if s[3] > 0 else [0, 0, 0, 1]
        if name.startswith(("TRI_UNLIT", "TRI_LIT")):
            put(mem, VTX + i * 32, "4f4i", *s, 0, 0, 0, rng.randint(0, 4095))
        elif not name.startswith("TRANSFORM"):
            put(mem, VTX + i * 16, "4f", *s)
        if "FOG_" in name and not name.startswith("POINT"):
            put(mem, ROWS + i * 16, "4f", 0, 0, rng.uniform(0, 1), rng.uniform(0, 255))
        elif name not in ("SKIN", "LIGHT_NORMALS_FFX", "POINT_LIGHT_FFX_FOG"):
            put(mem, ROWS + i * 16, "4f", *[rng.uniform(0, 1.5) for _ in range(4)])
        put(mem, ENV + i * 16, "4i", *[rng.randint(0, 4096) for _ in range(4)])
    if name in ("SKIN", "LIGHT_NORMALS_FFX", "POINT_LIGHT_FFX_FOG"):
        put(mem, ROWS, "160f", *([rng.uniform(-1, 1) for _ in range(32)] + [rng.uniform(0, 90) for _ in range(16)] +
                                 [rng.uniform(-1, 1) for _ in range(12)] + [0] * 4 + [rng.uniform(0, 1) for _ in range(96)]))
    put(mem, BOUNDS + 0x30, "12f", 2048, 2048, 33000, 30500, 0, 0, 0, 330, 0, 0, 0, 1400)
    put(mem, TEXSIZE, "16i", *[1 << min(k, 10) for k in range(16)])
    slope = -rng.uniform(0.05, 0.4)
    put(mem, FOG, "20f", *vec(rng, (0, 1), (0, 1), (0, 1), (0, 1)), slope, 10, 0, 255, slope / 3, 0, 120, 128,
        slope / 2, 5, 0, 240, slope / 4, 0, 110, 100)

    # records
    flat = name in ("TRI_UNLIT", "TRI_LIT", "ENV_TRI_FLAT")
    lit = name.endswith("_LIT") or name.startswith("ENV")
    count = rng.choice((0, 1, 7, 8, 9, 23, 40))
    p = PRIM
    for _ in range(count):
        n = 4 if quad else 3
        ids = [rng.randrange(VERTICES // 3)] + [rng.randrange(VERTICES) for _ in range(3)]
        uv = [rng.randint(0, 0xFFFFFFFF) for _ in range(n)] if not name.startswith("CLIP") else [rng.randint(0, 0x7FFF7FFF) & 0x7FFF7FFF for _ in range(n)]
        col = [rng.randint(0, 0xFFFFFFFF) for _ in range(n)]
        nrm = [rng.randrange(VERTICES) for _ in range(4)]
        if name == "DIRECT_STRIP":
            # Restart the strip at boundaries that may cross a GIF packet.
            vertex = rng.randrange(VERTICES)
            rec = struct.pack("<IHH", col[0], vertex | (0x8000 if (p - PRIM) // 8 % 11 < 2 else 0), 0)
        elif flat:
            rec = struct.pack("<4H3I4H", *ids, *uv, *nrm)
        else:
            rec = struct.pack("<%dI4H" % n, *col, *ids)
            if tex or name.startswith("ENV"):
                rec += struct.pack("<%dI" % n, *uv)
            if lit:
                rec += struct.pack("<4H", *nrm)
            if name.endswith("_20"):
                rec += bytes(12)
        mem[p:p + len(rec)] = rec
        p += len(rec)
    if name in ("UNPACK_SPECULAR", "UNPACK_PRIM_COLOR", "INIT_FOG_SPECULAR"):
        put(mem, PRIM, "4I", *[rng.randint(0, U32) for _ in range(4)])
        count = rng.randint(0, 128)

    # scratchpad, EE layout
    for i in range(0x100, 0x180, 4):
        put(mem, ee + i, "I", rng.randint(0, U32))
    put(mem, ee + 0x100, "I", rng.randint(0, 7) | 0x20000000)
    put(mem, ee + 0x120, "Q", rng.randint(2, 10) << 26 | rng.randint(2, 10) << 30 | rng.getrandbits(26))
    put(mem, ee + 0x180, "I", at(TABLE))
    nreg = (3 if tex or flat or name.startswith("ENV") else 2) * (4 if quad else 3)
    if name.startswith("OT"):
        nreg = {(0, 0): 8, (0, 1): 12, (1, 0): 10, (1, 1): 15}[quad, tex]
    if name.endswith("_20"):
        nreg = 9
    if name.startswith("CLIP"):
        nreg = 3 if tex else 2
    put(mem, ee + 0x1F0, "2Q", (nreg << 60) | 0x8001, rng.getrandbits(64))
    if name == "DIRECT_STRIP":
        put(mem, ee + 0x1D0, "Q", 0x2026000000000001)
        put(mem, ee + 0x1F0, "2Q", 0x2026400000000001, 0x41)
        put(mem, POINTERS["stripEnd"], "4Q", 0x70000001, 0, 0x8000, 0)
    put(mem, ee + 0x200, "32f", *clip, *screen)
    put(mem, ee + 0x280, "2Q", ((3 if tex else 2) << 60) | 0x8000, rng.getrandbits(64))
    put(mem, ee + 0x2E0, "4f", *[rng.uniform(0, 255) for _ in range(4)])
    flags = rng.choice((0, 0x10)) | rng.choice((0, 0x100)) | rng.choice((0, 0x200))
    second = rng.choice((0, at(MATS + 0x140))) if not name.startswith("ONE8") else at(MATS + 0x140)
    points = at(VIEW) if name in ("TRANSFORM_VERTS", "TRANSFORM_VERTS_DUAL", "SKIN", "POINT_LIGHT_FLOAT", "POINT_LIGHT_FFX_FOG",
                                  "REFLECT_UV") else at(MATS + 0x400)
    normals = at(ENV + 0x1000) if name != "POINT_LIGHT_S16" else at(MATS + 0x400)
    for i in range(128):
        put(mem, ENV + 0x1000 + i * 16, "4f", *[rng.uniform(-1, 1) for _ in range(4)])
    put(mem, ee + 0x300, "i3I2i2I", flags, 0, 0, 0, *[rng.randint(-0x3000000, 0x3000000) for _ in range(2)], 0, 0)
    put(mem, ee + 0x320, "12I", at(MATS), at(MATS + 0x100), at(MATS + 0xC0), at(MATS + 0x80), 0, at(PACKET), points, normals, 0,
        second, 0, rng.getrandbits(32) & 0x7F7F)
    put(mem, ee + 0x350, "4f4i4f", *[rng.uniform(0, 1.3) for _ in range(4)], *[rng.randint(-4096, 4096) for _ in range(2)], 0, 0,
        *[rng.uniform(0, 60) for _ in range(4)])
    put(mem, ee + 0x390, "4I", at(ROWS + 0x400 if name in ("LIGHT_NORMALS_FFX",) else MATS + 0x2000 if name.startswith("POINT") else ROWS),
        at(VIEW if name.startswith("CLIP_") else VTX), at(CLIP), at(ROWS))
    put(mem, ee + 0x400, "I", at(ENV))
    put(mem, OMD + 0x3100, "4I", at(ROWS), 0, 0, 0)

    # model header with the normal lists of the vertices
    vc = rng.choice((1, 5, 24))
    put(mem, OMD + 0x10, "3h", 0, vc, 24)
    put(mem, OMD + 0x1C, "i", 0x400 if rng.random() < .7 or name == "SKIN" or name.startswith("POINT") else 0)
    lists = [rng.randrange(24) for _ in range(24)] if name == "SKIN" else []
    for i in range(vc):
        n = rng.choice((0, 1, 2, 3)) if name == "SKIN" else rng.choice((1, 2, 3))
        lists += [n] + [rng.randrange(24) for _ in range(n)]
    put(mem, OMD + 0x410, "%dH" % len(lists), *lists)
    if name in ("SKIN",):
        count = vc
    if name in ("REFLECT_UV",):
        put(mem, MATS + 0x800, "32f", *rot(.6), 0, 0, 0, 0, *rot(2), 1048576, 1048576, 0, 0)
        put(mem, ee + 0x300, "i", 0)

    # shapes
    if name.startswith("SHAPE"):
        n = rng.choice((1, 6, 20))
        put(mem, OMD + 0x1000, "Hhi2IQ", 0, n, 0x800, 0, 0, rng.getrandbits(45))
        for i in range(n):
            q = 12 if quad else 8
            put(mem, OMD + 0x1020 + i * q * 2, "%dh" % q, *[rng.randint(-1500, 1500) for _ in range(q - 4)], *[rng.randint(0, 4096) for _ in range(4)])
            put(mem, OMD + 0x1800 + i * 8, "8B", *[rng.randrange(256) for _ in range(8)])
        z = rng.uniform(100, 300)
        shape = lambda k: [320 * lens, 40, 0, .3, 30, 224 * lens, 60, .8, 0, 0, 0, 0, 2048 * z, 2048 * z, 30000 * k * z + 3000 * z, z]
        put(mem, MATS + 0x200, "32f", *shape(1), *shape(1.02))
        put(mem, OMD + 0x2000, "2HI4h4I", 0, rng.choice((0, 0x400, 0x800, 0xC00)), rng.randint(0, U32), rng.randint(0, 1000), rng.randint(0, 100), 0, 0,
            at(MATS + 0x200), at(PACKET), 0, at(MATS + 0x240) if "DUAL" in name or "FOG" in name and rng.random() < .5 else 0)
    if name == "OT_LINK":
        count = rng.randint(1, 100)
    return mem, count


@unittest.skipUnless(shutil.which("clang"), "needs clang")
class OpDraw(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.mkdtemp()
        src = [re.sub(r"%\((\w+)\)d", lambda m: str(globals()[m[1]]), C_SOURCE)]
        names = list(POINTERS) + ["req", "count", "word", "word2", "zbias", "index", "drawn"]
        ee = ", ".join("int " + n for n in names)
        for i, body in enumerate(CASES.values()):
            local = "".join("%s%s = (void *)(m + %d); " % (TYPES.get(n, "u8 *"), n, off) for n, off in POINTERS.items())
            src.append("#if VU0_ASM\nvoid t%d(%s) { %s }\n#else\nvoid t%d(u8 *m, int count, int word, int word2, int index, float zbias, u32 *links, u32 *result)\n"
                       "{ %s OpMdDrawReq *req = &((ModelRenderScratch *)m)->state.request; u32 drawn = 0;\n"
                       "ShapeDrawParams params; begin(m); __builtin_memcpy(&params, draw, 16); params.matrix = m + (*(u32 *)(draw + 16) - 0x200000);\n"
                       "params.secondMatrix = *(u32 *)(draw + 28) ? m + (*(u32 *)(draw + 28) - 0x200000) : 0;\n{ ShapeDrawParams *draw = &params; %s }\n"
                       "end(m, links); result[0] = prim - m; result[1] = count; result[2] = pkt - m; result[3] = drawn; }\n#endif" % (i, ee, body, i, local, body))
        c = os.path.join(cls.tmp, "t.c")
        with open(c, "w") as f:
            f.write("\n".join(src))
        flags = ["-std=gnu89", "-w", "-O1", "-ffp-contract=off", "-fsigned-char", "-I" + ROOT + "/include", "-I" + ROOT + "/src/game/op"]
        lib = os.path.join(cls.tmp, "t.so")
        subprocess.run(["clang", *flags, "-shared", "-fPIC", c, "-o", lib], check=True)
        cls.lib = ctypes.CDLL(lib)
        cls.asm = DrawProgram(subprocess.run(["clang", *flags, "-E", "-P", "-D_R5900", c], check=True, capture_output=True, text=True).stdout)

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.tmp)

    def compare(self, what, want, got, skip=()):
        for off in range(0, len(want), 4):
            if want[off:off + 4] == got[off:off + 4] or off in skip:
                continue
            a, b = struct.unpack_from("<I", want, off)[0], struct.unpack_from("<I", got, off)[0]
            self.assertTrue(same(a, b), "%s + %#x: C %#x (%g), asm %#x (%g)" % (what, off, b, b2f(b), a, b2f(a)))

    def check_case(self, i, name, seed):
        rng = random.Random("%s %d" % (name, seed))
        mem, count = build(name, rng)
        word, word2, index, zbias = rng.getrandbits(32), rng.randint(-0x2000000, 0x2000000), rng.randrange(0x1000), rng.uniform(-500, 500)
        if "SCROLL" in name:
            word = s32(rng.getrandbits(26))
        raw = ctypes.create_string_buffer(SIZE + 64)
        base = ctypes.addressof(raw) + 63 & ~63
        ctypes.memmove(base, bytes(mem), SIZE)

        # the asm works on the EE layout in place
        mem[SPR:SPR + 0x404] = mem[IMAGE:IMAGE + 0x404]
        for k in range(0x1000):
            put(mem, TABLE + k * 16, "4I", 0, at(TABLE + k * 16 + 16), at(TABLE + k * 16), 0)
        machine = DrawMachine(mem)
        env = {n: [at(off), 0, None, None] for n, off in POINTERS.items()}
        reg = lambda v: [v & U32, U32 * (v < 0 or v >> 31 & 1), None, None]
        env.update(req=[at(SPR + 0x300), 0, None, None], count=reg(count), word=reg(word), word2=reg(word2), zbias=[f2b(zbias), 0, None, None],
                   index=reg(index), drawn=[0, 0, None, None])
        env["draw"] = [at(OMD + 0x2000), 0, None, None]
        machine.gpr[29] = [at(OMD + 0x3000), 0, None, None]
        for k in (16, 17, 18, 25):
            machine.gpr[k] = [0] * 4
        machine.gpr[19] = [at(VIEW), 0, None, None]
        machine.gpr[20] = [at(ENV + 0x1000), 0, None, None]
        self.asm.execute("t%d" % i, env, machine)

        links, out = (ctypes.c_uint32 * 2100)(), (ctypes.c_uint32 * 4)()
        ctypes.memset(ctypes.addressof(ctypes.c_char.in_dll(self.lib, "vu0_regs")) + 16, 0, 0x3F0)
        getattr(self.lib, "t%d" % i)(ctypes.c_void_p(base), count, s32(word), word2, index, ctypes.c_float(zbias), links, out)
        got = ctypes.string_at(base, SIZE)
        where = "%s seed %d: " % (name, seed)

        # linked packets, and their link words, which differ in size
        want, skip = [], set()
        for k in range(0x1000):
            p = struct.unpack_from("<I", mem, TABLE + k * 16 + 4)[0]
            while p != at(TABLE + k * 16 + 16):
                want += [k, p - ORIGIN]
                skip |= {p - ORIGIN + 4, p - ORIGIN + 8, p - ORIGIN + 12}
                p = struct.unpack_from("<I", mem, p - ORIGIN + 4)[0]
        self.assertEqual(want, list(links)[:list(links).index(0xFFFFFFFE)], where + "ordering table")
        bad = {o & ~3 for o in machine.bad}
        cut = lambda a, b: {o - a for o in bad | skip if a <= o < b}
        if name == "POINT_LIGHT_FFX_FOG":        # left-over lanes next to the fog
            bad |= {o for o in range(VTX, ROWS, 4) if o & 0x1F in (0x10, 0x14, 0x18)}
        for what, a, b in (("packets", PACKET, SIZE), ("vertices", VTX, ROWS), ("rows", ROWS, CLIP), ("clip", CLIP, VIEW), ("matrices", MATS, OMD)):
            self.compare(where + what, mem[a:b], got[a:b], cut(a, b))
        # scratchpad members; the asm keeps the buckets of a batch over modelMatrix
        temp = set(range(0x240, 0x260, 4)) if name.startswith("OT") else set()
        if name.startswith("POINT"):
            temp |= set(range(0x200, 0x2A0, 4))
        for a, b in ((0x1E0, 0x294), (0x2C0, 0x2DC), (0x2E0, 0x2F0), (0x334, 0x338), (0x344, 0x348), (0x350, 0x380)):
            self.compare(where + "scratch", mem[a:b], got[IMAGE + a:IMAGE + b], {o - a for o in temp | bad})
        if name == "DIRECT_STRIP":
            self.assertEqual(mem[0x1A0:0x1D8], got[IMAGE + 0x1A0:IMAGE + 0x1D8], where + "strip state")
        # what went to the GIF
        size = ctypes.c_int.in_dll(self.lib, "testLogSize").value
        log = ctypes.string_at(ctypes.addressof(ctypes.c_char.in_dll(self.lib, "testLog")), size)
        o = 0
        for n, (chain, control, qwc, data, unknown) in enumerate(machine.log):
            self.assertLess(o, size, where + "missing GIF packet")
            head = struct.unpack_from("<4I", log, o)
            if name.startswith("CLIP"):     # the delay slot of the wait loop has replaced the old value of the register
                control = head[1]
            self.assertEqual((chain, control, qwc, len(data)), head, where + "GIF packet %d" % n)
            self.compare(where + "GIF packet %d" % n, data, log[o + 16:o + 16 + head[3]], {u & ~3 for u in unknown})
            o += 16 + head[3]
        self.assertEqual(o, size, where + "extra GIF packet")
        if name in MACROS or name == "DIRECT_STRIP":
            self.assertEqual((env["prim"][0] - ORIGIN, env["count"][0]), (out[0], out[1]), where + "end of the records")
            return struct.unpack_from("<2i", mem, SPR + 0x1E0)[quad_index(name)]
        if name.startswith("SHAPE"):
            self.assertEqual((env["pkt"][0] - ORIGIN, env["drawn"][0]), (out[2], out[3]), where + "end of the packets")
            return out[3]
        return 1

    def test_drawers(self):
        for i, name in enumerate(CASES):
            with self.subTest(name):
                self.assertTrue(sum(self.check_case(i, name, seed) for seed in range(int(os.environ.get("SEEDS", 8)))), name + ": nothing was drawn")


def quad_index(name):
    return int("QUAD" in name)


if __name__ == "__main__":
    unittest.main()
