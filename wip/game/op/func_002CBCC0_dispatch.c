/* Nonmatching scalar reference for func_002CBCC0. The entry point is
 * opPrimitiveDraw. The dispatch helper also exposes the original case
 * addresses for comparison. Hardware timing and VU precision in the scalar fallback, as well
 * as the scratch slots used solely to spill EE registers are not modeled.
 */
#include "common.h"

typedef struct {
    u8 pad00[8];
    u32 textureLow;
    u32 textureHigh;
} OpPrimitiveCommand;

typedef struct {
    u8 pad00[0x0C];
    u16 textureBase;
    u16 paletteBase;
} OpPrimitiveRequest;

typedef struct {
    u8 pad00[0x120];
    u32 textureLow, textureHigh;
    u8 pad128[0xC8];
    unsigned long long gifTag, registers;
} OpPrimitiveWork;

static void opPrimitiveTexture(OpPrimitiveWork *work, const OpPrimitiveCommand *command,
                               const OpPrimitiveRequest *request)
{
    work->textureLow = command->textureLow + request->textureBase;
    work->textureHigh = command->textureHigh + ((u32)request->paletteBase << 5);
}

u32 opPrimitiveDispatchPrefix(s8 type, OpPrimitiveWork *work, const OpPrimitiveCommand *command,
                              const OpPrimitiveRequest *request)
{
    switch (type) {
    case 0:
        work->gifTag = 0x6025C00000008001ULL;
        work->registers = 0x414141;
        return 0x002CC1E8;
    case 2:
        work->gifTag = 0x902DC00000008001ULL;
        work->registers = 0x412412412ULL;
        opPrimitiveTexture(work, command, request);
        return 0x002CC5D4;
    case 4:
        work->gifTag = 0x8026400000008001ULL;
        work->registers = 0x41414141;
        return 0x002CCB08;
    case 6:
        work->gifTag = 0xC02E400000008001ULL;
        work->registers = 0x412412412412ULL;
        opPrimitiveTexture(work, command, request);
        return 0x002CCF50;
    case 1:
    case 3:
    case 5:
    case 7:
        return 0x002CD4EC;  /* report unsupported type */
    default:
        return 0x002CD500;  /* end of the command stream */
    }
}

typedef union {
    float f[4];
    s32 i[4];
    u32 u[4];
} OpPrimitiveVector;

/* VU FTOI saturates at the signed bounds. Inputs here are projected
 * coordinates, color components, and finite cross products. */
static s32 opPrimitiveFixed(float value, float scale)
{
    float scaled = value * scale;
    if (scaled >= 2147483648.0f) return 0x7FFFFFFF;
    if (scaled <= -2147483648.0f) return (s32)0x80000000U;
    return (s32)scaled;
}

#ifdef __mips__
#include "vu0.h"

static __inline__ u_long128 opPrimitiveUnpackColor(u32 rgba)
{
    u_long128 expanded;
    __asm__("pextlb %0, $0, %1" : "=r"(expanded) : "r"(rgba));
    __asm__("pextlh %0, $0, %1" : "=r"(expanded) : "r"(expanded));
    return expanded;
}

static int opPrimitiveBackFacing(const OpPrimitiveVector **p)
{
    u_long128 normal;
    s32 z;
    VU0_LQC2(15, 0, p[0]);
    VU0_LQC2(16, 0, p[1]);
    VU0_LQC2(17, 0, p[2]);
    VU0_OP("vsub.xyzw $vf7, $vf15, $vf16");
    VU0_OP("vsub.xyzw $vf8, $vf17, $vf16");
    VU0_OP("vopmula.xyz ACC, $vf7, $vf8");
    VU0_OP("vopmsub.xyz $vf9, $vf8, $vf7");
    VU0_OP("vftoi4.z $vf9, $vf9");
    VU0_QMFC2_NI(normal, 9);
    __asm__("pextuw %0, $0, %1" : "=r"(z) : "r"(normal));
    return z >= 0;
}

/* vf19 and vf20 contain the per-lane lower and upper color limits. */
static __inline__ void opPrimitiveColor(const u8 *rgba, OpPrimitiveVector *out)
{
    VU0_QMTC2_NI(4, opPrimitiveUnpackColor(*(const u32 *)rgba));
    VU0_OP("vitof0.xyzw $vf4, $vf4");
    VU0_OP("vmul.xyzw $vf1, $vf4, $vf10");
    VU0_OP("vadd.xyzw $vf1, $vf1, $vf9");
    VU0_OP("vmini.xyzw $vf1, $vf1, $vf20");
    VU0_OP("vmax.xyzw $vf1, $vf1, $vf19");
    VU0_OP("vftoi0.xyzw $vf1, $vf1");
    VU0_SQC2(1, 0, out);
}

/* Evaluate the six viewport planes on VU0. vclipw shifts the previous
 * comparison into the clip history on each issue. */
static int opPrimitiveClipped(const OpPrimitiveVector **p, unsigned vertices,
                              const OpPrimitiveVector *origin, float clip28, float clip29)
{
    u32 xyFlags, zFlags;
    OpPrimitiveVector cx __attribute__((aligned(16))), cy __attribute__((aligned(16)));
    cx.f[3] = clip28;
    cy.f[3] = clip29;
    VU0_LQC2(27, 0, origin);
    VU0_LQC2(28, 0, &cx);
    VU0_LQC2(29, 0, &cy);
    VU0_LQC2(15, 0, p[0]);
    VU0_LQC2(16, 0, p[1]);
    VU0_LQC2(17, 0, p[2]);
    VU0_OP("vsub.xyz $vf1, $vf15, $vf27");
    VU0_OP("vsub.xyz $vf2, $vf16, $vf27");
    VU0_OP("vsub.xyz $vf3, $vf17, $vf27");
    if (vertices == 4) {
        VU0_LQC2(18, 0, p[3]);
        VU0_OP("vsub.xyz $vf4, $vf18, $vf27");
    }
    VU0_OP("vmax.xyz $vf5, $vf1, $vf2");
    VU0_OP("vmax.xyz $vf5, $vf5, $vf3");
    if (vertices == 4) VU0_OP("vmax.xyz $vf5, $vf5, $vf4");
    VU0_OP("vmini.xyz $vf6, $vf1, $vf2");
    VU0_OP("vmini.xyz $vf6, $vf6, $vf3");
    if (vertices == 4) VU0_OP("vmini.xyz $vf6, $vf6, $vf4");
    /* The period assembler lacks these masked VCLIPW mnemonics. */
    VU0_OP(".word 0x4B9C29FF"); /* vclipw.xy vf5, vf28w */
    VU0_OP(".word 0x4B9C31FF"); /* vclipw.xy vf6, vf28w */
    VU0_OP(".word 0x4B9D29FF"); /* vclipw.xy vf5, vf29w */
    VU0_OP(".word 0x4B9D31FF"); /* vclipw.xy vf6, vf29w */
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2_NI(xyFlags, 18);
    VU0_OP(".word 0x4A5B29FF"); /* vclipw.z vf5, vf27w */
    VU0_OP(".word 0x4A5B31FF"); /* vclipw.z vf6, vf27w */
    if (xyFlags & 0x28514A) return 1;
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_CFC2_NI(zFlags, 18);
    return (zFlags & 0x810) != 0;
}
#endif

/* Return the number of packet quadwords produced for a single record.
 * The caller supplies the VU viewport registers and precomputed UV offset. */
unsigned opPrimitiveEmit(s8 type, const u8 *record, const OpPrimitiveVector *positions,
                         const OpPrimitiveVector *colorScale, const OpPrimitiveVector *colorBias,
                         const OpPrimitiveVector *uvOffset, const OpPrimitiveVector *origin,
                         float clip28, float clip29, unsigned flags, OpPrimitiveVector *out)
{
    const unsigned vertices = type & 4 ? 4 : 3;
    const unsigned textured = type & 2;
    const u16 *indices = (const u16 *)(record + 4 * vertices);
    const s16 *uv = (const s16 *)(record + (vertices == 4 ? 0x18 : 0x14));
    const OpPrimitiveVector *p[4];
    float low[3], high[3];
    unsigned v, lane, clipBits = 0;

    for (v = 0; v < vertices; v++) p[v] = &positions[indices[v]];
    if (flags & 0x10) {
#ifdef __mips__
        if (opPrimitiveBackFacing(p)) return 0;
#else
        float ax = p[0]->f[0] - p[1]->f[0], ay = p[0]->f[1] - p[1]->f[1];
        float bx = p[2]->f[0] - p[1]->f[0], by = p[2]->f[1] - p[1]->f[1];
        if (opPrimitiveFixed(ax * by - ay * bx, 16.0f) >= 0) return 0;
#endif
    }
#ifdef __mips__
    if (opPrimitiveClipped(p, vertices, origin, clip28, clip29)) return 0;
#else
    for (lane = 0; lane < 3; lane++) {
        low[lane] = high[lane] = p[0]->f[lane] - origin->f[lane];
        for (v = 1; v < vertices; v++) {
            float d = p[v]->f[lane] - origin->f[lane];
            if (d < low[lane]) low[lane] = d;
            if (d > high[lane]) high[lane] = d;
        }
    }
    for (v = 0; v < 4; v++) {
        float limit = v < 2 ? clip28 : clip29;
        const float *bounds = v & 1 ? low : high;
        if (limit < 0.0f) limit = -limit;
        clipBits <<= 6;
        for (lane = 0; lane < 2; lane++) {
            if (bounds[lane] > limit) clipBits |= 1U << (2 * lane);
            if (bounds[lane] < -limit) clipBits |= 2U << (2 * lane);
        }
    }
    if (clipBits & 0x28514A) return 0;
    {
        float zLimit = origin->f[3];
        if (zLimit < 0.0f) zLimit = -zLimit;
        if (high[2] < -zLimit || low[2] > zLimit) return 0;
    }
#endif
#ifdef __mips__
    VU0_LQC2(9, 0, colorBias);
    VU0_LQC2(10, 0, colorScale);
    VU0_QMTC2_NI(19, opPrimitiveUnpackColor(0x01000000));
    VU0_QMTC2_NI(20, opPrimitiveUnpackColor(0xFFFFFFFF));
    VU0_OP("vitof0.xyzw $vf19, $vf19");
    VU0_OP("vitof0.xyzw $vf20, $vf20");
#endif
    for (v = 0; v < vertices; v++) {
        const u8 *color = record + 4 * v;
        if (textured) {
#ifdef __mips__
            u_long128 st, offset, fixed;
            u32 packed = ((const u32 *)uv)[v];
            __asm__("pextlh %0, $0, %1" : "=r"(st) : "r"((unsigned long long)packed));
            __asm__("psllw %0, %1, 16" : "=r"(st) : "r"(st));
            __asm__("psraw %0, %1, 16" : "=r"(st) : "r"(st));
            __asm__("pcpyld %0, %1, %2" : "=r"(st) : "r"(0x1000), "r"(st));
            offset = *(const u_long128 *)uvOffset;
            __asm__("paddw %0, %1, %2" : "=r"(fixed) : "r"(st), "r"(offset));
            VU0_QMTC2_NI(1, fixed);
            VU0_OP("vitof12.xyz $vf1, $vf1");
            VU0_LQC2(15, 0, p[v]);
            VU0_QMTC2_NI(4, opPrimitiveUnpackColor(*(const u32 *)color));
            VU0_OP("vitof0.xyzw $vf4, $vf4");
            VU0_OP("vmulw.xyz $vf4, $vf1, $vf15w");
            VU0_SQC2(4, 0, out);
#else
            for (lane = 0; lane < 3; lane++) {
                s32 stq = lane < 2 ? uv[2 * v + lane] : 0x1000;
                stq = (s32)((u32)stq + uvOffset->u[lane]);
                out->f[lane] = ((float)stq / 4096.0f) * p[v]->f[3];
            }
            out->f[3] = (float)color[3];
#endif
            out++;
        }
#ifdef __mips__
        opPrimitiveColor(color, out);
        out++;
        VU0_LQC2(15, 0, p[v]);
        VU0_OP("vftoi4.xyz $vf15, $vf15");
        VU0_SQC2(15, 0, out);
#else
        for (lane = 0; lane < 4; lane++) {
            float value = (float)color[lane] * colorScale->f[lane] + colorBias->f[lane];
            float minimum = lane == 3 ? 1.0f : 0.0f;
            if (value > 255.0f) value = 255.0f;
            if (value < minimum) value = minimum;
            out->i[lane] = opPrimitiveFixed(value, 1.0f);
        }
        out++;
        for (lane = 0; lane < 3; lane++) out->i[lane] = opPrimitiveFixed(p[v]->f[lane], 16.0f);
#endif
        out->u[3] = vertices == 4 && v < 2 ? 0x8000 : 0;
        out++;
    }
    return vertices * (textured ? 3 : 2);
}

#define WORD(base, off) (*(u32 *)((u8 *)(base) + (off)))
#define HALF(base, off) (*(u16 *)((u8 *)(base) + (off)))
#define DOUBLEWORD(base, off) (*(unsigned long long *)((u8 *)(base) + (off)))
#define VECTOR(base, off) (*(OpPrimitiveVector *)((u8 *)(base) + (off)))
#ifdef __mips__
typedef u32 OpAddress;
#else
typedef unsigned long OpAddress;
#endif
#define OP_PTR(base, off) ((void *)(OpAddress)WORD(base, off))

extern s8 D_004F3F80;
extern u8 *D_00703F20[];
extern s32 D_003F3900[];
extern u32 D_006F2E60[], D_003F395C;
extern u8 D_006F2CE0[], D_004F43A0[];
extern char D_00575EF0[];
extern u8 *func_002B73D8(void *, void *, void *);
extern void func_002B3778(void), func_002DBA28(u32, void *);
extern void func_00120108(const char *), func_002EA328(int);

static void opPrimitiveDmaWait(void)
{
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile u32 *channel = (volatile u32 *)0x1000A000;
    while (*channel & 0x100) {}
}

static void opPrimitiveDmaStart(void *packet)
{
    /* DEBT(ORDER): Preserve the compiler-visible volatile access at this point. */
    volatile u32 *channel = (volatile u32 *)0x1000A000;
    if (channel[0x30 / 4] != 0xFFFFFFFF)
        channel[0x30 / 4] = (u32)(OpAddress)packet | 0x80000000;
    channel[0x20 / 4] = 0;
    channel[0] = 0x105;
}

/* Build the DMA END tag using NREG from the GIF header. */
static __inline__ void opPrimitiveSealPacket(u8 *packet, unsigned emitted)
{
    unsigned regs = packet[0x17] >> 4;
    packet[0x10] = emitted;
    *(u_long128 *)packet = (u_long128)0;
    packet[3] = 0x70;
    HALF(packet, 0) = 1 + regs * emitted;
}

static const u8 *opPrimitiveBatch(u8 *work, const u8 *command, s8 type, const u8 *request)
{
    unsigned quad = (type & 4) != 0;
    unsigned textured = (type & 2) != 0;
    unsigned recordSize = quad ? (textured ? 40 : 24) : (textured ? 32 : 20);
    const u8 *record = command + 16;
    int remaining = (s16)HALF(command, 2);
    unsigned bank = 0, stride, lane;
    if (textured) {
        unsigned long long tex = DOUBLEWORD(work, 0x120);
        for (lane = 0; lane < 2; lane++) {
            s32 extent = D_003F3900[(tex >> (26 + lane * 4)) & 15];
            s32 value = (s32)WORD(request, 0x10 + 4 * lane);
            VECTOR(work, 0x360).i[lane] = ((value % (extent * 65536)) >> 4) / extent;
        }
        VECTOR(work, 0x360).i[2] = VECTOR(work, 0x360).i[3] = 0;
    }
    opPrimitiveDmaWait();
    opPrimitiveDmaStart(work + 0x100);
    D_006F2E60[quad ? 0 : 1] += remaining;
    stride = (work[0x1F7] >> 4) + 2;
    HALF(work, 0x2C2) = stride;
    HALF(work, 0x2C0) = stride * 16;
    while (remaining) {
        u8 *packet;
        OpPrimitiveVector *out;
        unsigned emitted = 0;
        bank ^= 1;
        packet = work + 0x800 + bank * 0x800;
        VECTOR(packet, 16) = VECTOR(work, 0x1F0);
        out = &VECTOR(packet, 32);
        do {
            unsigned qwc = opPrimitiveEmit(type, record, OP_PTR(work, 0x394),
                &VECTOR(work, 0x350), &VECTOR(work, 0x370), &VECTOR(work, 0x360),
                &VECTOR(D_004F43A0, 0x30), VECTOR(D_004F43A0, 0x40).f[3],
                VECTOR(D_004F43A0, 0x50).f[3], WORD(work, 0x300), out);
            if (qwc) {
                emitted++;
                out += qwc;
            }
            record += recordSize;
            remaining--;
        } while (emitted < 8 && remaining > 0);
        WORD(work, quad ? 0x1E4 : 0x1E0) += emitted;
        if (emitted) {
            opPrimitiveDmaWait();
            opPrimitiveSealPacket(packet, emitted);
            opPrimitiveDmaStart(packet);
        }
    }
    return record;
}

#ifdef __mips__
/* vf24..27 are the projected-position matrix; vf20..23 optionally supply
 * a second depth transform. vf28 holds the homogeneous input position. */
static __inline__ void opPrimitiveProjectVertex(OpPrimitiveVector *out, int hasDepthMatrix)
{
    u32 status;
    VU0_OP("vmulax.xyzw ACC, $vf24, $vf28x");
    VU0_OP("vmadday.xyzw ACC, $vf25, $vf28y");
    VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf28z");
    VU0_OP("vmaddw.xyzw $vf31, $vf27, $vf28w");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vnop");
    VU0_OP("vdiv Q, $vf0w, $vf31w");
    VU0_CFC2_NI(status, 17);
    VU0_SQC2(0, 0, out);
    if ((status & 0x11) == 0) {
        if (hasDepthMatrix) {
            VU0_OP("vmulax.xyzw ACC, $vf20, $vf28x");
            VU0_OP("vmadday.xyzw ACC, $vf21, $vf28y");
            VU0_OP("vmaddaz.xyzw ACC, $vf22, $vf28z");
            VU0_OP("vmaddw.xyzw $vf30, $vf23, $vf28w");
        }
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyz $vf29, $vf31, Q");
        VU0_OP("vmulq.w $vf29, $vf0, Q");
        if (hasDepthMatrix) {
            VU0_OP("vdiv Q, $vf0w, $vf30w");
            VU0_OP("vwaitq");
            VU0_OP("vmulq.z $vf29, $vf30, Q");
        }
        VU0_SQC2(29, 0, out);
    }
}
#else
static OpPrimitiveVector opPrimitiveTransform(const OpPrimitiveVector *matrix, const float *p)
{
    OpPrimitiveVector result;
    unsigned i;
    for (i = 0; i < 4; i++) {
        float v = matrix[0].f[i] * p[0];
        v += matrix[1].f[i] * p[1];
        v += matrix[2].f[i] * p[2];
        result.f[i] = v + matrix[3].f[i];
    }
    return result;
}

#endif

static void opPrimitiveProject(const u8 *model, u8 *request, u8 *work, int depth)
{
    OpPrimitiveVector *out = OP_PTR(request, 4);
    const OpPrimitiveVector *matrix = OP_PTR(request, 0x20);
    const OpPrimitiveVector *depthMatrix = OP_PTR(request, 0x44);
    const u8 *src = OP_PTR(request, 0x38);
    unsigned count = HALF(model, 0x12);
    unsigned unpacked = (WORD(model, 0) | WORD(request, 0)) & 0x400;
    unsigned i, lane;
    WORD(work, 0x394) = WORD(request, 4);
    WORD(work, 0x390) = WORD(request, 4) + (s16)count * 16;
    if (!depthMatrix) WORD(request, 0x44) = WORD(request, 0x20);
#ifdef __mips__
    VU0_OP("vmove.xyzw $vf28, $vf0");
    VU0_LQC2(24, 0, matrix);
    VU0_LQC2(25, 16, matrix);
    VU0_LQC2(26, 32, matrix);
    VU0_LQC2(27, 48, matrix);
    if (depthMatrix) {
        VU0_LQC2(20, 0, depthMatrix);
        VU0_LQC2(21, 16, depthMatrix);
        VU0_LQC2(22, 32, depthMatrix);
        VU0_LQC2(23, 48, depthMatrix);
    }
    for (i = 0; i < count; i++) {
        if (unpacked) {
            VU0_LQC2(28, 0, src);
            VU0_OP("vmove.w $vf28, $vf0");
            src += 16;
        } else {
            const s16 *xyz = (const s16 *)src;
            unsigned long long xy = ((unsigned long long)(u32)(s32)xyz[1] << 32) | (u32)(s32)xyz[0];
            u_long128 packed;
            u32 z = (u32)(s32)xyz[2];
            __asm__("pcpyld %0, %1, %2" : "=r"(packed) : "r"(z), "r"(xy));
            VU0_QMTC2_NI(29, packed);
            VU0_OP("vitof0.xyz $vf28, $vf29");
            src += 6;
        }
        opPrimitiveProjectVertex(out + i, depthMatrix != 0);
    }
#else
    for (i = 0; i < count; i++) {
        float p[3];
        OpPrimitiveVector projected;
        for (lane = 0; lane < 3; lane++)
            p[lane] = unpacked ? ((const float *)src)[lane] : ((const s16 *)src)[lane];
        src += unpacked ? 16 : 6;
        projected = opPrimitiveTransform(matrix, p);
        if (projected.f[3] != 0.0f) {
            float q = 1.0f / projected.f[3];
            for (lane = 0; lane < 3; lane++) out[i].f[lane] = projected.f[lane] * q;
            out[i].f[3] = q;
            if (depthMatrix) {
                OpPrimitiveVector z = opPrimitiveTransform(depthMatrix, p);
                out[i].f[2] = z.f[2] * (1.0f / z.f[3]);
            }
        } else {
            for (lane = 0; lane < 3; lane++) out[i].f[lane] = 0.0f;
            out[i].f[3] = 1.0f;
        }
    }
#endif
    for (i = 0; (int)i < (s16)count; i++) out[i].f[2] = (float)depth;
}

static void opPrimitiveStatePackets(u8 *work, u32 state)
{
    unsigned i;
    for (i = 0; i < 2; i++) {
        u8 *p = work + 0x400 + 0x80 * i;
        DOUBLEWORD(p, 0) = 0x70000004;
        DOUBLEWORD(p, 8) = 0;
        DOUBLEWORD(p, 16) = 0x3000000000008001ULL;
        DOUBLEWORD(p, 24) = 0xEEEEEEEE;
    }
    WORD(work, 0x420) = 0x3000D;
    DOUBLEWORD(work, 0x428) = DOUBLEWORD(D_006F2CE0, 0x68);
    VECTOR(work, 0x4A0) = VECTOR(D_006F2CE0, 0x60);
    VECTOR(work, 0x430) = VECTOR(work, 0x4B0) = VECTOR(D_006F2CE0, 0x20);
    WORD(work, 0x434) = state;
    VECTOR(work, 0x440) = VECTOR(work, 0x4C0) = VECTOR(D_006F2CE0, 0x30);
    WORD(work, 0x444) = 0;
}

u32 opPrimitiveDraw(u8 *model, u8 *request, int depth, u32 state)
{
    int index = D_004F3F80;
    u8 *work = D_00703F20[index];
    const u8 *command;
    unsigned i;
    WORD(request, 0) |= 8;
    D_004F3F80 = index + 1;
    D_00703F20[index + 1] = work + 0x1800;
    request = func_002B73D8(model, request, work);
    DOUBLEWORD(work, 0x1E0) = DOUBLEWORD(work, 0x1E8) = 0;
    for (i = 0; i < 4; i++) {
        VECTOR(work, 0x350).f[i] = request[0x18 + i] / 128.0f;
        VECTOR(work, 0x370).f[i] = request[0x1C + i];
    }
    opPrimitiveProject(model, request, work, depth);
    opPrimitiveStatePackets(work, state);
    func_002B3778();
    func_002DBA28(D_003F395C, (void *)((OpAddress)work + 0x80000400U));
    command = model + WORD(model, 4);
    for (;;) {
        s8 type = (s8)command[1];
        if ((unsigned)type > 7) break;
        if (type & 1) {
            func_00120108(D_00575EF0);
            func_002EA328(1);
            break;
        }
        opPrimitiveDispatchPrefix(type, (OpPrimitiveWork *)work, (const OpPrimitiveCommand *)command,
                                  (const OpPrimitiveRequest *)request);
        command = opPrimitiveBatch(work, command, type, request);
    }
    D_006F2E60[4] += WORD(work, 0x1E0);
    D_006F2E60[3] += WORD(work, 0x1E4);
    func_002B3778();
    func_002DBA28(D_003F395C, (void *)((OpAddress)work + 0x80000480U));
    func_002B3778();
    D_004F3F80--;
    return WORD(work, 0x334);
}
