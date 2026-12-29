#!/usr/bin/env python3
"""Compare the C versions of the handwritten functions with the original assembly (python3 -P tests/test_handwritten.py).

Runs the functions emitted by `make split` in an interpreter, and the C from the #else branches
next to INCLUDE_HASM natively, on the same random data. Skipped without these files. The task switch, the printf hook and
the busy-wait on VU1 have no test: they need the host."""
import ctypes, glob, os, random, re, shutil, struct, subprocess, sys, tempfile, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from test_vu0_helpers import Machine, U32, b2f, f2b, fround, join, lift, s32, same, split, sqrt, add, mul, sub  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.append(os.path.join(ROOT, "tools"))
import ffxsyms  # noqa: E402
SYMS = ffxsyms.Syms(ROOT)
ASM = os.path.join(ROOT, "asm/matchings/game")
if not os.path.isdir(ASM):
    ASM = os.path.join(ROOT, "asm/nonmatchings/game")
DATA = os.path.join(ROOT, "asm/data")
U64 = (1 << 64) - 1
REG = {n: i for i, n in enumerate("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra".split())}
GP, STACK, STOP, HOOK = 0x584670, 0x1FF0000, 0xDEAD0000, 0xDEAD1000
UNITS = {  # source file: folders of its functions in asm/
    "main/sg_vtex_set.c": "main/sg_vtex_set", "main/sg_vtex.c": "main/sg_vtex", "chr/ch_normals.c": "chr/ch_normals",
    "op/op_math.c": "op/op_math", "op/op_scratch.c": "op/op_scratch", "op/op_md.c": "op/op_md",
    "op/op_texture.c": "op/op_texture", "op/opp_anim_vector.c": "op/opp_anim_vector", "op/opu/opu_vector.c": "op/opu/opu_vector",
    "platform/vu0_math.c": "platform/vu0_math", "sa/sa_lz.c": "sa/sa_lz", "sa/sa_lz_split.c": "sa/sa_lz_split",
    "sa/sa_movie_task.c": "sa/sa_movie_task", "sa/sa_task.c": "sa/sa_task"}
TABLES = {"eff_sin_t": 0x4000, "g_OpVectorOperandScaleTable": 0x60, "g_OpVector256OperandScaleTable": 0x60, "D_00373710": 0x10, "g_OpuVRevOffsetTable": 0x10,
          "g_Vu0SinCoeffs": 0x10, "g_OpTexSizeTable": 0x40}
EXTRA = {"g_GsEnvInitPacket": 0x100, "g_OpMdGsEnvPacket": 0x100, "g_SgVtexTable": 8, "g_SgNormTable": 8, "D_00580E10": 8,
         "jtbl_00373518": 0x40}

# C code behind the functions of a unit: converts between the 32-bit layouts of the test data and the structures
DRIVERS = {
    "op/op_md.c": """
void t_md_init(OmdH *omd, const u8 *r, u8 *out, u32 eeOmd, const u8 *zbuf)
{
    static u8 spr[0x400] __attribute__((aligned(16)));
    OpMdDrawReq req, *copy;
    ModelRenderScratch *s = MODEL_RENDER(spr);
#define P(p) ((uptr)(p) >= (uptr)omd && (uptr)(p) < (uptr)omd + 0x100000 ? (u32)((uptr)(p) - (uptr)omd) + eeOmd : (u32)(uptr)(p))
#define PUT(at, v) { u32 _v = (v); __builtin_memcpy(out + (at), &_v, 4); }
#define GET(at) (*(u32 *)(r + (at)))
    __builtin_memset(&req, 0, sizeof(req));
    req.flags = GET(0);
    req.workBuffer = (void *)(uptr)GET(4);
    req.alphaBlend = GET(8);
    req.color.packed = GET(0x18);
    req.geometry.points = (void *)(uptr)GET(0x38);
    req.geometry.normals = (void *)(uptr)GET(0x3C);
    __builtin_memcpy(&req.left, r + 0x50, 8);
    __builtin_memcpy(&g_GsEnvInitPacket.zbuf, zbuf, 16);
    __builtin_memcpy(&g_OpMdGsEnvPacket.zbuf, zbuf + 16, 16);
    __builtin_memset(spr, 0xAA, sizeof(spr));
    copy = op_md_spr_init(omd, &req, spr);
    __builtin_memcpy(out + 0x100, spr + 0x100, 0x60);
    __builtin_memcpy(out + 0x1E0, &s->triangles, 16);
    PUT(0x300, copy->flags) PUT(0x304, P(copy->workBuffer)) PUT(0x318, copy->color.packed)
    PUT(0x338, P(copy->geometry.points)) PUT(0x33C, P(copy->geometry.normals))
    PUT(0x390, P(s->normals)) PUT(0x394, P(s->vertices)) PUT(0x39C, P(s->fog))
}
GsEnvPacket g_GsEnvInitPacket, g_OpMdGsEnvPacket;
""",
    "op/opp_anim_vector.c": """
int t_opp(int which, int flags, u8 *command, u8 *vectors)
{
    static ScriptThread th;
    AnimWork work;
    OppAnimCommand *f = which == 0 ? opp_anmm_v : which == 1 ? opp_anmm_vran : opp_anmm_vr;
    u8 *end;
    th.flags = flags;
    __builtin_memcpy(&work.position, vectors, 16);
    __builtin_memcpy(&work.velocity, vectors + 16, 16);
    __builtin_memcpy(&work.acceleration, vectors + 32, 16);
    end = f(&th, 0, command, &work);
    __builtin_memcpy(vectors, &work.position, 16);
    __builtin_memcpy(vectors + 16, &work.velocity, 16);
    __builtin_memcpy(vectors + 32, &work.acceleration, 16);
    return end - command;
}
""",
    "op/opu/opu_vector.c": """
static int updated;
static void update(ScriptThread *th, u16 *pc) { updated = th->sub->updateSelector; }
OpusUpdateHandler jtbl_00373518[16] = { update, update, update, update, update, update, update, update };
int t_opu(int which, int flags, u8 *pc, u8 *vectors, int selector, int *called)
{
    static ScriptThread th;
    static ScriptSub sub;
    OpusCommand *f = which == 0 ? opu_v : which == 1 ? opu_v_256 : which == 2 ? opu_vr : opu_vran;
    u16 *end;
    th.flags = flags;
    th.sub = &sub;
    sub.updateSelector = selector;
    updated = -1;
    __builtin_memcpy(sub.params, vectors, 32);
    __builtin_memcpy(sub.velocity, vectors + 32, 32);
    __builtin_memcpy(sub.acceleration, vectors + 64, 32);
    end = f(&th, (u16 *)pc);
    __builtin_memcpy(vectors, sub.params, 32);
    __builtin_memcpy(vectors + 32, sub.velocity, 32);
    __builtin_memcpy(vectors + 64, sub.acceleration, 32);
    *called = updated;
    return (u8 *)end - pc;
}
""",
    "sa/sa_movie_task.c": """
static MovWork work;
static void load(const u8 *ee)
{
    int i;
    work.motionX = *(s32 *)(ee + 0x10);
    work.motionY = *(s32 *)(ee + 0x14);
    __builtin_memcpy(work.sampleLimit, ee + 0x50, 16);
    __builtin_memcpy(work.decoded, ee + 0x70, 0x300 + 0x180 + 0xC00);
    work.decodedPtr = work.decoded;
    work.outputPtr = work.output;
    for (i = 0; i < 4; i++) {
        work.blk[i] = work.reference[i];
    }
}
void t_predict(u8 *ee) { load(ee); SaMovAddMotionPrediction(&work); __builtin_memcpy(ee + 0x70, work.decoded, 0x1080); }
void t_pack(u8 *ee, int offset) { load(ee); SaMovPackDecodedToU8(&work, offset); __builtin_memcpy(ee + 0x70, work.decoded, 0x1080); }
""",
    "sa/sa_lz_split.c": """
int t_step(const u8 *src, const u8 *end, const u8 *next, int split, int which)
{
    SaLzInput in = { src, split ? 0 : end, next };
    if (which) sa_meth02dec_split_check_end(&in); else sa_meth01dec_split_check_end(&in);
    return (in.end == 0) << 16 | (in.src == next ? 1 : in.src == src ? 2 : 3);
}
"""}


def table(name, size):
    """The bytes of a symbol from the split data"""
    out = b""
    for path in glob.glob(DATA + "/*.data.s"):
        with open(path) as f:
            text = f.read()
        i = text.find("dlabel %s\n" % name)
        if i < 0:
            i = text.find("dlabel %s\n" % SYMS.old(name))
        if i < 0:
            continue
        for kind, value in re.findall(r"\*/ \.(word|float|short|byte) (\S+)", text[i:i + size * 60 + 200]):
            if len(out) < size:
                v = f2b(float(value)) if kind == "float" else int(re.sub(r"^func_", "0x", value), 0)
                out += v.to_bytes({"short": 2, "byte": 1}.get(kind, 4), "little")
        assert len(out) == size, name
        return out
    raise KeyError(name)


class Cpu(Machine):
    """Runs whole functions: 128-bit registers as four lanes, memory as regions at their EE addresses"""
    def __init__(self, code, symbols):
        super().__init__([])
        self.code, self.symbols, self.regions = code, symbols, []
        self.g = [[None] * 4 for _ in range(32)]
        self.g[0] = [0] * 4
        self.f = [None] * 32
        self.sa = self.lo = self.hi = None
        self.set(28, GP)
        self.set(29, STACK)
        self.region(STACK - 0x1000, bytearray(0x1000))
        self.region(GP - 0x7C98, bytes.fromhex("8080803b17b7d13817b7d138"))

    def region(self, base, data):
        data = data if isinstance(data, bytearray) else bytearray(data)
        self.regions.append((base, len(data)))
        self.mem.append(data)
        self.unknown.append(set())
        return data

    def at(self, addr, size):
        for i, (base, length) in enumerate(self.regions):
            if base <= addr and addr + size <= base + length:
                return i, addr - base
        raise AssertionError("no memory at %#x" % addr)

    def set(self, r, v, bits=32):
        """32-bit results are sign-extended; the upper 64 bits stay"""
        if r:
            v &= U32 if bits == 32 else U64
            self.g[r][:2] = [v, U32 * (v >> 31)] if bits == 32 else [v & U32, v >> 32]

    def get(self, r, signed=False):
        lo, hi = self.g[r][:2]
        v = lo | hi << 32
        return v - ((v >> 63) << 64) if signed else v

    def imm(self, text):
        m = re.fullmatch(r"%(hi|lo)\(([\w.]+)\)", text)
        if m:
            a = self.symbols.get(m[2])
            if a is None:                       # a name inside another symbol
                a = self.symbols["D_00580E10"] + {"D_00580E14": 4}[m[2]]
            return a + 0x8000 >> 16 if m[1] == "hi" else (a & 0xFFFF) - ((a & 0x8000) << 1)
        return eval(text, {}, {})

    def call(self, name, *args, floats=(), limit=2000000):
        for i, a in enumerate(args):
            self.set(4 + i, a, 64 if a > U32 else 32)
        for i, a in enumerate(floats):
            self.f[12 + i] = f2b(a)
        self.set(31, STOP)
        pc, jump = self.symbols[name], None
        while pc not in (STOP, STOP - (1 << 32), HOOK):
            limit -= 1
            assert limit, "endless loop in " + name
            likely_skip, target = self.exec(pc, self.code[pc])
            pc, jump = (jump if jump is not None else pc + 4), None
            if likely_skip:
                pc += 4
            elif target is not None:
                jump = target
                if jump == HOOK:                # jr to a handler: its delay slot is the nop at the next label
                    pc = HOOK
        return pc

    def exec(self, pc, line):
        op, _, rest = line.partition(" ")
        a = [x.strip() for x in rest.split(",")] if rest.strip() else []
        self.time += op[0] == "v" or "c2" in op
        if op == ".word":
            w = int(a[0], 16)
            if w >> 21 == 0x4600 >> 5:                    # cvt.w.s
                assert w & 0x3F == 0x24, line
                v = int(b2f(self.f[w >> 11 & 31]))
                self.f[w >> 6 & 31] = max(-1 << 31, min((1 << 31) - 1, v)) & U32
            else:                                       # vsqrt Q, $vfN<lane>
                assert w & 0xFE0007FF == 0x4A0003BD and w >> 11 & 31 == 0, line
                self.q = sqrt(self.vf[w >> 16 & 31][w >> 23 & 3])
            return False, None
        if op[0] == "v":
            self.vu(op, a)
            return False, None
        r = lambda i: REG[a[i][1:]]
        F = lambda i: int(a[i][2:])
        g, get, put = self.g, self.get, self.set
        S = lambda i: s32(g[r(i)][0])
        op = op.replace(".ni", "")

        def addr():
            off, base = re.fullmatch(r"(.*)\(\$(\w+)\)", a[1]).groups()
            return s32(g[REG[base]][0]) + self.imm(off or "0") & U32

        def label(i):
            return self.symbols[a[i]]

        def halves(i):
            return split(g[r(i)], 16)

        def signed16(v):
            return v - ((v & 0x8000) << 1)
        taken = None
        if op in ("nop", "pref", "vnop"):
            pass
        elif op in ("b", "j"):
            taken = label(0)
        elif op == "jal":
            put(31, pc + 8)
            taken = label(0)
        elif op == "jr":
            taken = g[r(0)][0]
        elif op in ("beq", "bne"):
            taken = label(2) if (get(r(0)) == get(r(1))) == (op == "beq") else None
        elif op in ("beqz", "bnez"):
            taken = label(1) if (get(r(0)) == 0) == (op == "beqz") else None
        elif op == "bltz":
            taken = label(1) if get(r(0), True) < 0 else None
        elif op == "bnel":
            if get(r(0)) == get(r(1)):
                return True, None
            taken = label(2)
        elif op in ("bc1t", "bc1f"):
            taken = label(0) if self.fcond == (op == "bc1t") else None
        elif op in ("addiu", "addi", "daddiu"):
            put(r(0), get(r(1), True) + self.imm(a[2]), 64 if op[0] == "d" else 32)
        elif op in ("addu", "add", "daddu", "dadd"):
            put(r(0), get(r(1)) + get(r(2)), 64 if op[0] == "d" else 32)
        elif op in ("subu", "sub", "dsubu"):
            put(r(0), get(r(1)) - get(r(2)), 64 if op[0] == "d" else 32)
        elif op in ("andi", "ori"):
            v = self.imm(a[2]) & 0xFFFF
            put(r(0), get(r(1)) & v if op == "andi" else get(r(1)) | v, 64)
        elif op in ("and", "or"):
            put(r(0), get(r(1)) & get(r(2)) if op == "and" else get(r(1)) | get(r(2)), 64)
        elif op == "lui":
            put(r(0), self.imm(a[1]) << 16)
        elif op == "sltu":
            put(r(0), int(get(r(1)) < get(r(2))))
        elif op == "sll":
            put(r(0), g[r(1)][0] << int(a[2]))
        elif op == "srl":
            put(r(0), g[r(1)][0] >> int(a[2]))
        elif op == "sra":
            put(r(0), S(1) >> int(a[2]))
        elif op in ("dsll", "dsll32"):
            put(r(0), get(r(1)) << int(a[2]) + 32 * (op == "dsll32"), 64)
        elif op in ("dsrl", "dsrl32"):
            put(r(0), get(r(1)) >> int(a[2]) + 32 * (op == "dsrl32"), 64)
        elif op == "dsra":
            put(r(0), get(r(1), True) >> int(a[2]), 64)
        elif op == "div":
            x, y = S(1), S(2)
            q = abs(x) // abs(y) * (1 if (x < 0) == (y < 0) else -1)
            self.lo, self.hi = q, x - q * y
        elif op in ("mflo", "mfhi"):
            put(r(0), self.lo if op == "mflo" else self.hi)
        elif op in ("lb", "lbu", "lh", "lhu", "lw", "lwu", "ld"):
            size = {"b": 1, "h": 2, "w": 4, "d": 8}[op[1]]
            i, off = self.at(addr(), size)
            assert not any(o in self.unknown[i] for o in range(off, off + size)), line
            v = int.from_bytes(self.mem[i][off:off + size], "little", signed=op[-1] != "u")
            put(r(0), v, 64)
        elif op in ("sb", "sh", "sw", "sd"):
            size = {"b": 1, "h": 2, "w": 4, "d": 8}[op[1]]
            self.store_bytes(addr(), split(g[r(0)], 8)[:size])
        elif op == "lq":
            if r(0):
                g[r(0)] = self.load(addr() & ~15, 4)
        elif op == "sq":
            self.store(addr() & ~15, g[r(0)])
        elif op == "lqc2":
            self.vf[int(a[0][3:])] = self.load(addr() & ~15, 4)
        elif op == "sqc2":
            self.store(addr() & ~15, self.vf[int(a[0][3:])])
        elif op == "qmtc2":
            self.vf[int(a[1][3:])] = list(g[r(0)])
        elif op == "qmfc2":
            g[r(0)] = list(self.vf[int(a[1][3:])])
        elif op == "lwc1":
            self.f[F(0)] = self.load(addr(), 1)[0]
        elif op == "swc1":
            self.store(addr(), [self.f[F(0)]])
        elif op == "mtc1":
            self.f[F(1)] = g[r(0)][0]
        elif op == "mfc1":
            put(r(0), self.f[F(1)])
        elif op in ("add.s", "sub.s", "mul.s"):
            self.f[F(0)] = {"a": add, "s": sub, "m": mul}[op[0]](self.f[F(1)], self.f[F(2)])
        elif op == "div.s":
            self.f[F(0)] = fround(b2f(self.f[F(1)]) / b2f(self.f[F(2)]))
        elif op == "cvt.s.w":
            self.f[F(0)] = fround(s32(self.f[F(1)]))
        elif op == "c.lt.s":
            self.fcond = b2f(self.f[F(0)]) < b2f(self.f[F(1)])
        elif op == "mtsah":
            self.sa = (g[r(0)][0] ^ self.imm(a[1])) & 7
        elif op == "qfsrv":
            v = (halves(2) + halves(1))[self.sa:self.sa + 8]
            g[r(0)] = join(v, 16)
        elif op in ("pextlw", "pextuw"):
            k = 2 if op == "pextuw" else 0
            x, y = g[r(1)], g[r(2)]
            g[r(0)] = [y[k], x[k], y[k + 1], x[k + 1]]
        elif op == "pextlh":
            x, y = halves(1), halves(2)
            g[r(0)] = join([v for p in zip(y[:4], x[:4]) for v in p], 16)
        elif op == "pcpyld":
            g[r(0)] = g[r(2)][:2] + g[r(1)][:2]
        elif op in ("paddw", "por"):
            g[r(0)] = [lift(lambda x, y: x + y & U32 if op == "paddw" else x | y)(x, y) for x, y in zip(g[r(1)], g[r(2)])]
        elif op == "paddsh":
            clamp = lambda v: max(-0x8000, min(0x7FFF, v)) & 0xFFFF
            g[r(0)] = join([lift(lambda x, y: clamp(signed16(x) + signed16(y)))(x, y) for x, y in zip(halves(1), halves(2))], 16)
        elif op == "psubuh":
            g[r(0)] = join([lift(lambda x, y: max(0, x - y))(x, y) for x, y in zip(halves(1), halves(2))], 16)
        elif op == "ppacb":
            g[r(0)] = join(split(g[r(2)], 8)[::2] + split(g[r(1)], 8)[::2], 8)
        elif op == "pmulth":
            x, y = halves(1)[::2], halves(2)[::2]
            g[r(0)] = [lift(lambda p, q: signed16(p) * signed16(q) & U32)(p, q) for p, q in zip(x, y)]
        else:
            raise AssertionError("unknown instruction: " + line)
        g[0] = [0] * 4
        return False, taken


def read_asm():
    """All functions of the units by address, and the addresses of their labels"""
    code, symbols = {}, {}
    for folder in UNITS.values():
        if folder == "op/opp_anim_vector" and not os.path.isdir(os.path.join(ASM, folder)):
            folder = "op/opp_anim"  # Older split before the unit moved.
        for path in glob.glob("%s/%s/*.s" % (ASM, folder)):
            waiting = []
            with open(path) as f:
                lines = f.readlines()
            for line in lines:
                m = re.match(r"\s*/\* \w+ (\w{8}) \w{8} \*/\s+(.*)", line)
                if m:
                    addr = int(m[1], 16)
                    text = re.sub(r"/\*.*?\*/|#.*", "", m[2]).strip()
                    code[addr] = re.sub(r"\s+", " ", text)
                    symbols.update((w, addr) for w in waiting)
                    waiting = []
                else:
                    m = re.match(r"\s*(?:glabel|alabel)\s+(\w+)|\s*(\.L\w+):", line)
                    if m:
                        waiting.append(m[1] or m[2])
    return code, symbols


def c_unit(path):
    """The preprocessor lines at the top of a source file, and its C versions"""
    with open(os.path.join(ROOT, "src/game", path)) as f:
        text = f.read()
    top = "\n".join(re.findall(r"^#(?:include|define _?\w+ _hdr|undef).*$", text[:text.index("INCLUDE_HASM")], re.M))
    parts = []
    for block in re.split(r"^#if .*(?:VU0_ASM|_R5900).*\n", text, flags=re.M)[1:]:
        asm, _, rest = block.partition("\n#else\n")
        if "INCLUDE_HASM(" in asm and "\n#endif" not in asm:
            parts.append(rest[:rest.index("\n#endif")] + "\n")
    parts = [p for p in parts if "sa_task_c.h" not in p]
    # the constants of the file itself: its unnamed enums, and the macros that the C versions use and that have one definition
    local = re.findall(r"^enum \{.*?\};", text, re.M | re.S)
    macros = re.findall(r"^(#define (\w+)(?:.*\\\n)*.*)$", text, re.M)
    names = [name for _, name in macros]
    local += [m for m, name in macros if names.count(name) == 1 and m not in top and re.search(r"\b%s\b" % name, "".join(parts))]
    return "\n".join([top, *local, *parts])


@unittest.skipUnless(shutil.which("clang"), "needs clang")
@unittest.skipUnless(os.path.exists(os.path.join(ASM, "op/op_math/op_rot_m_x.s")) and glob.glob(DATA + "/*.data.s"),
                     "needs the split assembly (make split)")
class Handwritten(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.mkdtemp()
        cls.code, cls.symbols = read_asm()
        cls.tables = {n: table(n, size) for n, size in TABLES.items()}
        for i, name in enumerate([*TABLES, *EXTRA]):
            cls.symbols[name] = 0x400000 + i * 0x10000
            cls.symbols[SYMS.old(name)] = cls.symbols[name]
        files = [os.path.join(cls.tmp, "data.c")]
        with open(files[0], "w") as f:
            f.write('#include "common.h"\n#include "vu0.h"\nVu0Regs vu0_regs = VU0_REGS_INIT;\nVu0Vec vu0_data_mem[256];\n'
                    "sptr g_SgVtexTable, g_SgNormTable;\nvoid saHostPrint(const char *s) {}\n")
            for n, data in cls.tables.items():
                f.write("__attribute__((aligned(16))) u8 %s[] = {%s};\n" % (n, ",".join(map(str, data))))
        flags = ["-std=gnu89", "-w", "-O1", "-ffp-contract=off", "-fsigned-char", "-I" + ROOT + "/include", "-I" + ROOT + "/src"]
        for path in UNITS:
            files.append(os.path.join(cls.tmp, path.replace("/", "_")))
            with open(files[-1], "w") as f:
                f.write(c_unit(path) + DRIVERS.get(path, ""))
        objects = []
        for path, c in zip(["main/x", *UNITS], files):
            objects.append(c + ".o")
            subprocess.run(["clang", *flags, "-I" + os.path.join(ROOT, "src/game", os.path.dirname(path)), "-fPIC", "-c", c, "-o",
                            objects[-1]], check=True)
        subprocess.run(["clang", "-shared", *objects, "-o", cls.tmp + "/t.so"], check=True)
        cls.lib = ctypes.CDLL(cls.tmp + "/t.so")

    @classmethod
    def tearDownClass(cls):
        shutil.rmtree(cls.tmp)

    def cpu(self, seed=0):
        cpu = Cpu(self.code, self.symbols)
        for n, data in self.tables.items():
            cpu.region(self.symbols[n], data)
        cpu.region(self.symbols["D_00580E10"], bytes(8))
        cpu.r = seed
        regs = ctypes.addressof(ctypes.c_char.in_dll(self.lib, "vu0_regs"))
        ctypes.memset(regs + 16, 0, 0x3F0)
        ctypes.c_uint.from_address(regs + 0x40C).value = seed
        cpu.f[21] = cpu.f[22] = cpu.f[12] = 0
        for r in range(16, 24):
            cpu.set(r, 0)
        return cpu

    def seed(self):
        return ctypes.c_uint.from_address(ctypes.addressof(ctypes.c_char.in_dll(self.lib, "vu0_regs")) + 0x40C).value

    def vf(self, n):
        return (ctypes.c_uint * 4).from_address(ctypes.addressof(ctypes.c_char.in_dll(self.lib, "vu0_regs")) + 16 * n)

    def buf(self, data):
        """A 16-byte aligned copy"""
        raw = ctypes.create_string_buffer(len(data) + 16)
        p = ctypes.addressof(raw) + 15 & ~15
        ctypes.memmove(p, bytes(data), len(data))
        out = (ctypes.c_char * len(data)).from_address(p)
        out.keep = raw
        return out

    def equal(self, want, got, unknown=(), exact=False, what=""):
        got = bytes(got)
        if exact:
            for i, (x, y) in enumerate(zip(want, got)):
                self.assertTrue(x == y or i in unknown, "%s + %#x: C %#x, asm %#x" % (what, i, y, x))
            return
        for off in range(0, len(want), 4):
            if any(o in unknown for o in range(off, off + 4)):
                continue
            x, y = struct.unpack_from("<I", want, off)[0], struct.unpack_from("<I", got, off)[0]
            self.assertTrue(same(x, y), "%s + %#x: C %#x (%g), asm %#x (%g)" % (what, off, y, b2f(y), x, b2f(x)))

    @staticmethod
    def floats(rng, n, k=50):
        return struct.pack("<%df" % n, *[rng.uniform(-k, k) for _ in range(n)])

    def test_coverage(self):
        """Every handwritten function of src/game has a test here, or is in this list with its reason"""
        untested = {"task_init_asm", "task_create_asm", "task_entry_asm", "task_run_asm", "task_wait",   # stack switch
                    "SaCallOnStack", "printf_hook_set", "printf_unhooked",                              # stack, code patching
                    "Sg_Vu0SetFbrst"}                                                                    # waits for VU1
        with open(os.path.abspath(__file__)) as f:
            text = f.read()
        for path in glob.glob(ROOT + "/src/game/**/*.c", recursive=True):
            with open(path, encoding="utf-8", errors="replace") as f:
                source = f.read()
            for name in re.findall(r"^INCLUDE_HASM\(.*?, *(\w+)\)", source, re.M):
                with self.subTest(name):
                    self.assertTrue(name in untested or '"%s"' % name in text, name)

    def test_rotations(self):
        names = ["op_rot_m_x", "op_rot_m_y", "op_rot_m_z", "sceVu0RotMatrixX", "sceVu0RotMatrixY", "sceVu0RotMatrixZ"]
        for name in names:
            for seed in range(20):
                rng = random.Random(seed)
                angle = b2f(f2b(rng.uniform(-3.14, 3.14) if name[0] == "s" else rng.uniform(-9000, 9000)))
                angle = 0.0 if seed == 0 else angle
                same_place = seed % 2
                src = self.floats(rng, 16)
                cpu = self.cpu()
                m = cpu.region(0x10000, src + bytes(64))
                c = self.buf(m)
                dst = 0 if same_place else 64
                cpu.call(name, 0x10000 + dst, 0x10000, floats=[angle])
                p = ctypes.addressof(c)
                getattr(self.lib, name)(ctypes.c_void_p(p + dst), ctypes.c_void_p(p), ctypes.c_float(angle))
                self.equal(m, c, what="%s seed %d" % (name, seed))

    def test_sincos(self):
        for name in ["_sceVu0ecossin"]:
            for seed in range(20):
                rng = random.Random(seed)
                cpu = self.cpu()
                x = f2b(rng.uniform(-1.57, 1.57))
                cpu.vf[6] = [x, 0, 0, 0]
                cpu.vf[4] = [0] * 4             # multiplied by zero
                self.vf(6)[0] = x
                cpu.call(name, 0, 0, 0, seed & 1)
                getattr(self.lib, name)(0, 0, 0, seed & 1)
                for n in (4, 5):
                    self.equal(struct.pack("<4I", *cpu.vf[n]), self.vf(n), what=name)

    def test_rotate_all(self):
        names = ["op_rot_m", "op_rt_m", "op_rt_m_xyz", "op_rt_m_xzy", "op_rt_m_yxz", "op_rt_m_yzx", "op_rt_m_zxy"]
        for name in names:
            for seed in range(8):
                rng = random.Random(seed)
                cpu = self.cpu()
                m = cpu.region(0x10000, self.floats(rng, 32) + self.floats(rng, 4, 5000) + self.floats(rng, 4))
                c = self.buf(m)
                args = [0 if seed % 2 else 64, 0, 128, 144]
                cpu.call(name, *[0x10000 + a for a in args])
                getattr(self.lib, name)(*[ctypes.c_void_p(ctypes.addressof(c) + a) for a in args])
                self.equal(m, c, what="%s seed %d" % (name, seed))

    def test_random_ratio(self):
        f = self.lib.op_random_min_ratio
        f.restype = ctypes.c_float
        for seed in range(50):
            rng = random.Random(seed)
            cpu = self.cpu(rng.randrange(1 << 23))
            args = [b2f(f2b(rng.uniform(-20, 20))), b2f(f2b(rng.random()))]
            cpu.call("op_random_min_ratio", floats=args)
            got = f(*map(ctypes.c_float, args))
            self.assertTrue(same(cpu.f[0], f2b(got)), (got, b2f(cpu.f[0])))
            self.assertEqual(cpu.r, self.seed())

    def test_texel(self):
        f = self.lib.op_tex0_texel_to_stq
        f.restype = ctypes.c_uint64
        for seed in range(100):
            rng = random.Random(seed)
            tex0 = rng.randrange(1 << 64) & ~(0xFF << 26) | rng.randrange(11) << 26 | rng.randrange(11) << 30
            a, b = rng.randrange(1024), rng.randrange(1024)
            cpu = self.cpu()
            cpu.call("op_tex0_texel_to_stq", tex0, a, b)
            self.assertEqual(cpu.get(2), f(ctypes.c_uint64(tex0), a, b))
            self.assertEqual(cpu.g[2][2:], [f2b(1.0), 0])

    def test_model_setup(self):
        for seed in range(40):
            rng = random.Random(seed)
            cpu = self.cpu()
            env = bytes(rng.randrange(256) for _ in range(32))
            cpu.region(self.symbols["g_GsEnvInitPacket"], bytes(0x30) + env[:16])
            cpu.region(self.symbols["g_OpMdGsEnvPacket"], bytes(0x30) + env[16:])
            req = bytearray(rng.randrange(256) for _ in range(0x60))
            point = lambda: rng.choice([0, rng.randrange(1, 1 << 20) * 16 + 0x4000000])
            struct.pack_into("<I", req, 4, 0x1000000 + rng.randrange(4096) * 16)
            struct.pack_into("<H", req, 8, rng.choice([0, rng.randrange(1, 65536)]))
            struct.pack_into("<2I", req, 0x38, point(), point())
            omd = bytearray(rng.randrange(256) for _ in range(0x20))
            struct.pack_into("<2i", omd, 8, rng.randrange(0x4000), rng.randrange(0x4000))
            struct.pack_into("<2h", omd, 0x12, rng.randrange(500), rng.randrange(500))
            cpu.region(0x20000, omd)
            cpu.region(0x30000, req)
            spr = cpu.region(0x70000000, bytearray(0x400))
            cpu.call("op_md_spr_init", 0x20000, 0x30000, 0x70000000)
            self.assertEqual(cpu.get(2), 0x70000300)
            out = self.buf(bytes(0x400))
            self.lib.t_md_init(self.buf(omd), self.buf(req), out, 0x20000, self.buf(env))
            for off, n in ((0x100, 0x20), (0x128, 0x38), (0x1E0, 16), (0x300, 8), (0x318, 4), (0x338, 8), (0x390, 8), (0x39C, 4)):
                self.equal(spr[off:off + n], out.raw[off:off + n], exact=True, what="seed %d %#x" % (seed, off))

    def test_opp_vectors(self):
        for which, name in enumerate(["opp_anmm_v", "opp_anmm_vran", "opp_anmm_vr"]):
            for seed in range(60):
                rng = random.Random(seed)
                flags = rng.randrange(8) << 12 | seed % 3 << 8 | rng.randrange(256)
                cpu = self.cpu(rng.randrange(1 << 23))
                th = bytearray(0x220)
                struct.pack_into("<H", th, 0x21A, flags)
                cpu.region(0x10000, th)
                command = struct.pack("<8h", *[rng.randint(-32768, 32767) for _ in range(8)])
                cpu.region(0x20000, command)
                work = cpu.region(0x30000, bytes(16) + self.floats(rng, 12))
                cpu.call(name, 0x10000, 0, 0x20000, 0x30000)
                vectors = self.buf(self.floats(random.Random(0), 0) + bytes(48))
                rng = random.Random(seed)       # the same vectors again
                rng.randrange(8), rng.randrange(256), rng.randrange(1 << 23), [rng.randint(-32768, 32767) for _ in range(8)]
                vectors[:] = self.floats(rng, 12)
                used = self.lib.t_opp(which, flags, self.buf(command), vectors)
                self.assertEqual(cpu.get(2) - 0x20000, used, name)
                self.equal(work[16:], vectors, what="%s seed %d" % (name, seed))
                self.assertEqual(cpu.r, self.seed())

    def test_opu_vectors(self):
        for which, (name, base) in enumerate([("opu_v", 0x0A), ("opu_v_256", 0), ("opu_vr", 0xD6), ("opu_vran", 0x12)]):
            for seed in range(120):
                rng = random.Random(seed)
                n = seed % 6
                flags = rng.randrange(16) << 12
                flags |= n << 9 | 0xE0 if name == "opu_v_256" else base + n | rng.randrange(2) << 9
                if name == "opu_vran" and rng.random() < .4:
                    flags |= 0x6800             # the original hangs without y and z
                cpu = self.cpu(rng.randrange(1 << 23))
                th = bytearray(0x230)
                struct.pack_into("<H4xI", th, 0x21A, flags, 0x40000)
                cpu.region(0x10000, th)
                pc = struct.pack("<8h", *[rng.randint(-32768, 32767) for _ in range(8)])
                cpu.region(0x20000, pc)
                selector = rng.randrange(8)
                cpu.region(self.symbols["jtbl_00373518"], struct.pack("<16I", *[HOOK if i == selector else 0 for i in range(16)]))
                data = self.floats(rng, 24)
                sub_ = cpu.region(0x40000, bytes(0x30) + data + bytes(0x2A) + bytes([selector]) + bytes(5))
                hooked = cpu.call(name, 0x10000, 0x20000) == HOOK
                end = cpu.get(5) if hooked else cpu.get(2)
                if hooked:
                    self.assertEqual(cpu.get(4), 0x10000)
                vectors, called = self.buf(data), ctypes.c_int()
                used = self.lib.t_opu(which, flags, self.buf(pc), vectors, selector, ctypes.byref(called))
                self.assertEqual((end - 0x20000, selector if hooked else -1), (used, called.value), "%s seed %d" % (name, seed))
                self.equal(sub_[0x30:0x90], vectors, what="%s seed %d" % (name, seed))
                self.assertEqual(cpu.r, self.seed())

    @staticmethod
    def pack_lz(rng, method, size):
        """Random codes for about `size` bytes of output"""
        out, n = bytearray(5), 0
        while n < size:
            kind = rng.random()
            if kind < .3:
                k = rng.randint(1, 0x7D)
                out += bytes([k]) + bytes(rng.randrange(256) for _ in range(k))
                n += k
            elif kind < .4:
                k = rng.randrange(256)
                out += bytes([0x7E, k, rng.randrange(256)])
                n += k + 4
            elif kind < .45:
                k = rng.randint(1, 700)
                out += bytes([0x7F, k & 255, k >> 8, rng.randrange(256)])
                n += k
            else:
                code = rng.randrange(0x80, 0x100)
                out += bytes([code, rng.randrange(256)])
                n += ((code & 0x7F) >> (2 + method)) + 3
        out += b"\0"
        out[:5] = struct.pack("<BI", method, n)
        return bytes(out), n

    def test_lz(self):
        for name, method, two_parts in [("sa_meth01dec", 1, 0), ("sa_meth02dec", 2, 0), ("sa_meth01dec_split", 1, 1),
                                        ("sa_meth02dec_split", 2, 1)]:
            for seed in range(12):
                rng = random.Random(seed)
                packed, n = self.pack_lz(rng, method, rng.choice([10, 300, 6000]))
                cut = rng.randint(6, len(packed) - 1) if two_parts else len(packed)
                cpu = self.cpu()
                cpu.region(0x100000, packed[:cut])
                cpu.region(0x200000, packed[cut:] + bytes(1))
                out = cpu.region(0x300000, bytes(n + 16))
                size = cpu.region(0x380000, bytes(4))
                got, got_size = self.buf(bytes(n + 16)), ctypes.c_int()
                if two_parts:
                    cpu.call(name, 0x100000, 0x300000, cut, 0x200000)
                    getattr(self.lib, name)(self.buf(packed[:cut]), got, cut, self.buf(packed[cut:] + bytes(1)))
                else:
                    cpu.call(name, 0x100000, 0x300000, 0x380000)
                    result = getattr(self.lib, name)(self.buf(packed), got, ctypes.byref(got_size))
                    self.assertEqual((cpu.get(2), size), (result, struct.pack("<i", got_size.value)))
                    self.assertEqual((result, got_size.value), (len(packed), n))
                self.equal(out, got, exact=True, what="%s seed %d" % (name, seed))

    def test_lz_step(self):
        for which, name in enumerate(["sa_meth01dec_split_check_end", "sa_meth02dec_split_check_end"]):
            for at in (9, 10, 11):
                for done in (0, 1):
                    cpu = self.cpu()
                    cpu.set(8, done)
                    cpu.call(name, 0x1000 + at, 0, 0x100A, 0x2000)
                    data = self.buf(bytes(64))
                    p = ctypes.addressof(data)
                    got = self.lib.t_step(ctypes.c_void_p(p + at), ctypes.c_void_p(p + 10), ctypes.c_void_p(p + 40), done, which)
                    self.assertEqual(cpu.get(8) << 16 | (1 if cpu.get(4) == 0x2000 else 2), got)

    def test_movie_blocks(self):
        for name in ("SaMovAddMotionPrediction", "SaMovPackDecodedToU8"):
            for seed in range(40):
                rng = random.Random(seed)
                x, y = (rng.randrange(16), rng.randrange(16)) if seed else (0, 0)
                k = 32768 if seed % 4 == 3 else 400
                values = lambda n: struct.pack("<%dh" % n, *[rng.randint(-k, k - 1) for _ in range(n)])
                head = bytearray(0x70)
                refs = 0x10000 + 0x70 + 0x480
                struct.pack_into("<4I2i", head, 0, *[refs + i * 0x300 for i in range(4)], x, y)
                head[0x50:0x60] = struct.pack("<8H", *[0x7F00] * 8)
                struct.pack_into("<3I", head, 0x60, 0x10070, 0x10370, refs)
                image = bytes(head) + values(0x180) + bytes(0x180) + values(0x600)
                offset = -rng.randrange(24)
                cpu = self.cpu()
                m = cpu.region(0x10000, image)
                c = self.buf(image)
                if name == "SaMovPackDecodedToU8":
                    cpu.call(name, 0x10000, offset & U64)
                    self.lib.t_pack(c, offset)
                else:
                    cpu.call(name, 0x10000)
                    self.lib.t_predict(c)
                self.assertNotEqual(m, image)
                self.equal(m, c, exact=True, what="%s seed %d" % (name, seed))

    def test_fills(self):
        for name in ("SaMovFillBlackMacroblock", "SaMovClearMacroblock"):
            cpu = self.cpu()
            m = cpu.region(0x10000, b"\xA5" * 0x320)
            c = self.buf(m)
            cpu.call(name, 0x10000)
            getattr(self.lib, name)(c)
            self.equal(m, c, exact=True, what=name)

    def test_expand_fields(self):
        for groups in (1, 3):
            rng = random.Random(groups)
            size = groups * 0x400
            first, second = (bytes(rng.randrange(256) for _ in range(size)) for _ in range(2))
            for name in ("SaExpandFieldsOneSource", "SaExpandFieldsTwoSources"):
                two = name == "SaExpandFieldsTwoSources"
                cpu = self.cpu()
                m = cpu.region(0x10000, b"\xA5" * (2 * size + 0x10))
                c = self.buf(m)
                cpu.region(0x20000, first)
                cpu.region(0x30000, second)
                cpu.call(name, 0x10000, 0x20000, groups, *[0x30000] * two)
                getattr(self.lib, name)(c, self.buf(first), ctypes.c_uint64(groups), *[self.buf(second)] * two)
                self.equal(m, c, exact=True, what="%s %d groups" % (name, groups))

    def test_rgb24(self):
        for count in (4, 16, 31, 64):
            rng = random.Random(count)
            cpu = self.cpu()
            m = cpu.region(0x10000, bytes(rng.randrange(256) for _ in range(0x110)))
            c = self.buf(m)
            cpu.call("SaPackRgba32ToRgb24", 0x10000, count)
            self.lib.SaPackRgba32ToRgb24(c, count)
            self.equal(m, c, exact=True)

    def test_registers(self):
        rng = random.Random(1)
        cpu = self.cpu()
        data = self.floats(rng, 44)
        cpu.region(0x10000, data)
        c = self.buf(data)
        cpu.call("Sg_Vu0LoadMatrices", 0x10000, 0x10040, 0x10070)
        self.lib.Sg_Vu0LoadMatrices(*[ctypes.c_void_p(ctypes.addressof(c) + o) for o in (0, 0x40, 0x70)])
        for n in [*range(4, 8), *range(17, 24)]:
            self.assertEqual(cpu.vf[n], list(self.vf(n)), n)
        # and a vector through the first matrix
        for seed in range(10):
            rng = random.Random(seed)
            coords = struct.pack("<4H", *[rng.randrange(65536) for _ in range(4)])
            cpu.region(0x20000 + seed * 0x100, coords)
            out = cpu.region(0x30000 + seed * 0x100, bytes(16))
            got = self.buf(bytes(16))
            cpu.call("Sg_Vu0TransformU16Vec", 0x30000 + seed * 0x100, 0x20000 + seed * 0x100)
            self.lib.Sg_Vu0TransformU16Vec(got, self.buf(coords))
            self.equal(out, got)

    def tables_at(self, cpu, positions, normals):
        """Sets the vertex tables with sg_setvtex_and_normal on both sides"""
        for n in ("g_SgVtexTable", "g_SgNormTable"):
            cpu.region(self.symbols[n], bytes(8))
        cpu.region(0x500000 + 0x800000, positions)
        cpu.region(0x600000 + 0x800000, normals)
        cpu.call("sg_setvtex_and_normal", 0xD00000, 0xE00000)
        c = self.buf(positions), self.buf(normals)
        self.lib.sg_setvtex_and_normal(*[ctypes.c_void_p(ctypes.addressof(x)) for x in c])
        return c

    def test_expand(self):
        for name in ("Sg_ExpandVtexNormStrips", "Sg_ExpandVtexNormTriples"):
            repeated = 0
            for seed in range(30):
                rng = random.Random(seed)
                raw = lambda n: bytes(rng.randrange(256) for _ in range(n * 16))
                cpu = self.cpu()
                keep = self.tables_at(cpu, raw(50), raw(50))
                strips = [rng.randint(1, 9) for _ in range(rng.randint(1, 6))]
                total = sum(strips) if name.endswith("Strips") else 3 * rng.randint(1, 12)
                desc = b""
                for i in range(total):
                    p, n = rng.randrange(50), rng.randrange(50)
                    if i and rng.random() < .5:
                        p = 0x8000 | 3 * rng.randint(1, i)
                        repeated += 1
                    if i and rng.random() < .5:
                        n = 0x8000 | 3 * rng.randint(1, i) - 1
                    desc += struct.pack("<4H", p, n, rng.randrange(65536), rng.randrange(65536))
                if name.endswith("Strips"):
                    head = bytes([0, 16, len(strips), 0]) + bytes(strips)
                    source = head.ljust(16, b"\0") + desc
                else:
                    source = desc
                cpu.region(0x10000, source)
                cpu.region(0x70003F00, bytearray(0x100))
                out = cpu.region(0x20000, b"\x11" * (total * 48 + 32))
                got = self.buf(out)
                cpu.call(name, 0x20000, 0x10000, total)
                f = getattr(self.lib, name)
                f.restype = ctypes.c_void_p
                end = f(got, self.buf(source), total)
                self.assertEqual(cpu.get(2) - 0x20000, end - ctypes.addressof(got))
                self.equal(out, got, exact=True, what="%s seed %d" % (name, seed))
                del keep
            self.assertGreater(repeated, 0)

    def test_envelopes(self):
        for name in ("Sg_EnvelopeVtexWeight8", "Sg_EnvelopeNormWeight8", "Sg_EnvelopeVtexWeight16", "Sg_EnvelopeNormWeight16"):
            for seed in range(24):
                rng = random.Random(seed)
                xyz = lambda: [rng.randint(-3000, 3000) & 0xFFFF for _ in range(3)]
                n = rng.choice([0, 1, 7])
                rec = [n, 0]
                for _ in range(n):
                    rec += xyz() + [rng.randrange(600)]
                for _ in range(2):
                    if name[-1] == "8":
                        for _ in range(rng.randrange(4)):
                            k = rng.randint(1, 6)
                            rec += [k, rng.randrange(2)]
                            for _ in range(k):
                                rec += xyz() + [rng.randrange(65536)]
                        # a block without entries ends the list as well
                        rec += [0xFFFF, 0] if seed % 3 else [0, 0, 0, 0]
                    else:
                        k = rng.randrange(7)
                        rec += [k]
                        for _ in range(k):
                            pair = [rng.randrange(600), rng.randrange(10001)]
                            rec += xyz() + (pair if "Vtex" in name else pair[::-1])
                records = struct.pack("<%dH" % (len(rec) + 8), *rec, *[0] * 8)
                matrix = self.floats(rng, 16, 2)
                cpu = self.cpu()
                cpu.region(0x70000000, bytearray(16))
                cpu.vf[8] = cpu.vf[9] = [0, 0, 0, f2b(1.0)]      # left over from earlier code, see sgEnvelopeTransform
                cpu.vf[8] = list(cpu.vf[9])
                cpu.region(0x10000, records)
                dst = cpu.region(0x20000, self.floats(rng, 4 * 768))
                got = self.buf(dst)
                cpu.region(0x40000, matrix)
                cpu.call(name, 0x10000, 0x20000, 0x40000)
                getattr(self.lib, name)(self.buf(records), got, self.buf(matrix))
                self.equal(dst, got, what="%s seed %d" % (name, seed))


if __name__ == "__main__":
    unittest.main()
