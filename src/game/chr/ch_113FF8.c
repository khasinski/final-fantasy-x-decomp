/* tu_021 0x113ff8-0x115e70: low; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"

typedef struct ClothSpring {
    s16 h0;
    s16 h2;
    float f4;
    float f8;
} ClothSpring;

typedef struct ClothVec4 {
    float x;
    float y;
    float z;
    float w;
} ClothVec4;

float sqrtf(float x);

static __inline__ void vu0_add(void *dst, void *a, void *b)
{
    __asm__ volatile(
        "lqc2       $vf4, 0x0(%1)\n"
        "lqc2       $vf5, 0x0(%2)\n"
        "vadd.xyz   $vf6, $vf4, $vf5\n"
        "sqc2       $vf6, 0x0(%0)\n"
        : : "r"(dst), "r"(a), "r"(b));
}

static __inline__ void vu0_sub(void *dst, void *a, void *b)
{
    __asm__ volatile(
        "lqc2       $vf4, 0x0(%1)\n"
        "lqc2       $vf5, 0x0(%2)\n"
        "vsub.xyz   $vf6, $vf4, $vf5\n"
        "sqc2       $vf6, 0x0(%0)\n"
        : : "r"(dst), "r"(a), "r"(b));
}

static __inline__ float vu0_dot(void *a, void *b)
{
    float ret;
    __asm__ volatile(
        "lqc2       $vf4, 0x0(%1)\n"
        "lqc2       $vf5, 0x0(%2)\n"
        "vmul.xyz   $vf5, $vf4, $vf5\n"
        "vaddy.x    $vf5, $vf5, $vf5y\n"
        "vaddz.x    $vf5, $vf5, $vf5z\n"
        "qmfc2.ni   $2, $vf5\n"
        "mtc1       $2, %0\n"
        : "=f"(ret) : "r"(a), "r"(b) : "$2");
    return ret;
}

static __inline__ void vu0_scale(void *dst, void *src, float s)
{
    __asm__ volatile(
        "lqc2       $vf4, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "qmtc2.ni   $8, $vf5\n"
        "vmulx.xyz  $vf6, $vf4, $vf5x\n"
        "sqc2       $vf6, 0x0(%0)\n"
        : : "r"(dst), "r"(src), "f"(s) : "$8");
}

void Sg_ClothRodMaxPin(ClothSpring *c, int n, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)0x70000000;

    for (; n--; c++) {
        ClothVec4 *v0 = &verts[c->h0];
        ClothVec4 *v1 = &verts[c->h2];
        float d2;

        vu0_sub(sp, v1, v0);
        d2 = vu0_dot(sp, sp);
        if (d2 > c->f8) {
            float d = sqrtf(d2);
            vu0_scale(sp, sp, c->f4 / d);
            vu0_add(v1, v0, sp);
        }
    }
}

void Sg_ClothRodMax(ClothSpring *c, int n, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)0x70000000;

    for (; n--; c++) {
        ClothVec4 *v0 = &verts[c->h0];
        ClothVec4 *v1 = &verts[c->h2];
        float d2;

        vu0_sub(sp, v1, v0);
        d2 = vu0_dot(sp, sp);
        if (d2 > c->f8) {
            float d = sqrtf(d2);
            vu0_scale(sp, sp, ((d - c->f4) / d) * 0.5f);
            vu0_add(v0, v0, sp);
            vu0_sub(v1, v1, sp);
        }
    }
}

void Sg_ClothRodMinPin(ClothSpring *c, int n, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)0x70000000;

    for (; n--; c++) {
        ClothVec4 *v0 = &verts[c->h0];
        ClothVec4 *v1 = &verts[c->h2];
        float d2;

        vu0_sub(sp, v1, v0);
        d2 = vu0_dot(sp, sp);
        if (d2 < c->f8) {
            float d = sqrtf(d2);
            vu0_scale(sp, sp, c->f4 / d);
            vu0_add(v1, v0, sp);
        }
    }
}

void Sg_ClothRodMin(ClothSpring *c, int n, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)0x70000000;

    for (; n--; c++) {
        ClothVec4 *v0 = &verts[c->h0];
        ClothVec4 *v1 = &verts[c->h2];
        float d2;

        vu0_sub(sp, v1, v0);
        d2 = vu0_dot(sp, sp);
        if (d2 < c->f8) {
            float d = sqrtf(d2);
            vu0_scale(sp, sp, ((d - c->f4) / d) * 0.5f);
            vu0_add(v0, v0, sp);
            vu0_sub(v1, v1, sp);
        }
    }
}

void Sg_ClothRodFixPin(ClothSpring *c, int n, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)0x70000000;

    for (; n--; c++) {
        ClothVec4 *v0 = &verts[c->h0];
        ClothVec4 *v1 = &verts[c->h2];
        float d2;
        float d;

        vu0_sub(sp, v1, v0);
        d2 = vu0_dot(sp, sp);
        d = sqrtf(d2);
        vu0_scale(sp, sp, c->f4 / d);
        vu0_add(v1, v0, sp);
    }
}

void Sg_ClothRodFix(ClothSpring *c, int n, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)0x70000000;

    for (; n--; c++) {
        ClothVec4 *v0 = &verts[c->h0];
        ClothVec4 *v1 = &verts[c->h2];
        float d2;
        float d;

        vu0_sub(sp, v1, v0);
        d2 = vu0_dot(sp, sp);
        d = sqrtf(d2);
        vu0_scale(sp, sp, ((d - c->f4) / d) * 0.5f);
        vu0_add(v0, v0, sp);
        vu0_sub(v1, v1, sp);
    }
}

typedef struct ClothVert {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(8))) ClothVert;

typedef struct ClothMeshGroup {
    s8 pad0[8];
    u16 *indices;
    s8 padC[7];
    s8 fixed_count;
    s8 pad14[8];
    s16 vert_count;
    s8 pad1E[6];
} ClothMeshGroup;

typedef struct ClothMeshInfo {
    s8 pad0[0x18];
    u16 group_count;
    s8 pad1A[2];
    ClothMeshGroup *groups;
} ClothMeshInfo;

typedef struct ClothWork {
    ClothMeshInfo *info;
    s8 pad4[4];
    ClothVert *src_verts;
    ClothVert *dst_verts;
    s8 pad10[0x20];
} ClothWork;

typedef struct ClothModelHdr {
    u8 pad0[6];
    u16 cloth_count;
} ClothModelHdr;

typedef struct ChrClothView {
    u8 pad0[0x1C8];
    ClothWork *cloth_works;
    ClothModelHdr *cloth_hdr;
} ChrClothView;

void Ch_ClothResetRelation(Chr *);

/* DEBT(PADDING): stack local padding to match original -0x40 frame */
void Ch_ClothReset2(void *a)
{
    Chr *chr = a;
    ChrClothView *cv = a;
    s32 pad;
    s32 i;

    if (!((s32)(((s64)chr->flags.raw << 11) >> 32) & 1)) {
        return;
    }

    for (i = 0; i < cv->cloth_hdr->cloth_count; i++) {
        ClothWork *slot = &cv->cloth_works[i];
        ClothMeshInfo *info = slot->info;
        ClothVert *dst;
        s32 j;

        if (info->group_count == 0) {
            continue;
        }
        dst = slot->dst_verts;
        if (dst == 0) {
            return;
        }
        for (j = 0; j < info->group_count; j++) {
            ClothMeshGroup *sub = &info->groups[j];
            u16 *idx = sub->indices;
            s32 total = sub->vert_count + sub->fixed_count;
            s32 k;

            for (k = 0; k < sub->vert_count; k++) {
                ClothVert *v = &dst[k + total];
                dst[k] = slot->src_verts[*idx++];
                v->x = v->y = v->z = 0.0f;
                *(ClothVert *)((u8 *)v + (total << 4)) = dst[k];
            }
            dst += total * 3;
        }
    }

    chr->flags.raw |= 0x800000;
    Ch_ClothResetRelation(chr);
    __asm__("" : : "m"(pad)); /* DEBT(ORDER): prevent sibling tail-call and keep stack padding */
}

s32 Ch_ClothReset(void *a) /* DEBT(TYPE): declared in funcs.h as returning s32, no value is produced */
{
    Ch_ReserveCalcNorm2(a);
    Ch_ClothReset2(a);
}

/* DEBT(TYPE): global type guessed from the access width only */
void func_001148E0(float v)
{
    D_0057F640 = v;
}

void Sg_GlobalSetWind(float x, float y, float z)
{
    g_SgWindDirH = y;
    g_SgWindDirV = z;
    g_SgWindSpeed = x;
}

void Sg_GlobalGetWind(float *x, float *y, float *z)
{
    if (y != 0) {
        *y = g_SgWindDirH;
    }
    if (z != 0) {
        *z = g_SgWindDirV;
    }
    if (x != 0) {
        *x = g_SgWindSpeed;
    }
}

void Sg_GlobalInitWind(void) {
    g_SgWindDirH = 0.0f;
    g_SgWindDirV = 0.0f;
    g_SgWindSpeed = 0.01f;
}

void Ch_WindSetEnable(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 33, v);
}

s32 Ch_WindGetEnable(Chr *chr)
{
    return (s32)((u64)chr->flags.raw >> 33) & 1;
}

void Ch_WindSet(Chr *chr, float x, float y, float z)
{
    chr->f810 = y;
    chr->f814 = z;
    chr->f818 = x;
    Ch_WindSetEnable(chr, 1);
}

void Ch_WindGet(Chr *chr, float *x, float *y, float *z)
{
    if (y != 0) {
        *y = chr->f810;
    }
    if (z != 0) {
        *z = chr->f814;
    }
    if (x != 0) {
        *x = chr->f818;
    }
}

void Sg_MatrixApplyVec3(Vec4 *dst, const Vec4 *basis, const Vec4 *direction)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0(%1)\n"
                     "vmulax.xyzw ACC, $vf4, $vf7x\n"
                     "vmadday.xyzw ACC, $vf5, $vf7y\n"
                     "vmaddz.xyzw $vf8, $vf6, $vf7z\n"
                     "sqc2     $vf8, 0(%2)"
                     :
                     : "r"(basis), "r"(direction), "r"(dst)
                     : "memory");
}

void Ch_ClothSetFast(Chr *c) {
 c->h81C = 1;
 c->u828.s.f828 = 0;
 switch(c->h00) {
 case 7: case 107: c->h81E=20; break;
 case 2: case 3: case 45: case 102: case 103: c->h81E=10; c->u828.s.f828=2.0f; break;
 case 6: case 106: c->h81E=15; break;
 case 1: case 4: case 44: case 101: case 104: case 122: c->h81E=10; break;
 default:c->h81E=1;break;
 }
}

void Ch_ClothSetAtariJimenCheck(Chr *chr)
{
    chr->u828.flags2 &= ~(1UL << 35);
    if (chr->h00 == 2 || chr->h00 == 0x66) {
        switch (chr->vm.sequence) {
        case 0x2113D:
        case 0x2113E:
        case 0x2113F:
        case 0x6610CC:
            chr->u828.flags2 |= (1UL << 35);
            break;
        }
    }
}

void Ch_ClothSetParaEdit(s8 v)
{
    g_ChrClothParaEdit = v;
}

s8 Ch_ClothGetParaEdit(void)
{
    return g_ChrClothParaEdit;
}

/* DEBT(TYPE): global type guessed from the access width only */
void Ch_ClothSetY(float v)
{
    g_ChrClothY = v;
}

/* DEBT(TYPE): global type guessed from the access width only */
void Ch_ClothSetXZ(float v)
{
    g_ChrClothXZ = v;
}

void Ch_ClothEnableGrav(Chr *chr, int v)
{
    u64 *w = &chr->u828.flags2;

    *w = (*w & ~(1L << 32)) | ((u64)(v & 1) << 32);
}




typedef struct ClothGrp {
    s16 h0;
    s16 h2;
    float f4;
    u16 *idx;
    s16 *springs;
    u8 pad10[2];
    s8 b12;
    s8 b13;
    s16 *p14;
    float f18;
    s16 h1C;
    s16 h1E;
    struct { u8 pad0[0x10]; s16 h10; u8 pad12[0xE]; } *p20;
} ClothGrp;

typedef struct ClothInfoB {
    u16 h0;
    u8 pad2[0x16];
    u16 group_count;
    u8 pad1A[2];
    ClothGrp *groups;
} ClothInfoB;

typedef struct ClothWorkB {
    ClothInfoB *info;
    s8 pad4[4];
    ClothVert *src_verts;
    ClothVert *dst_verts;
    s8 pad10[0x10];
    float f20, f24, f28;
    u8 pad2C[4];
} ClothWorkB;

typedef struct ClothCol {
    float f0;
    float f4;
    s16 h8;
    s16 hA;
    float fC;
    u8 pad10[0x30];
} ClothCol;

typedef struct ClothHdrB {
    u8 pad0[6];
    u16 cloth_count;
    u8 pad8[0x24];
    u16 h2C;
    u8 pad2E[2];
    ClothCol *cols;
} ClothHdrB;

void Sg_CreateVectorFromHV(void *out, float a, float b);
void sceVu0TransposeMatrix(void *a, void *b);
void sceVu0InversMatrix(void *a, void *b);
void sceVu0ApplyMatrix(void *out, void *m, void *in);

#define CF(off, T) (*(T *)((u8 *)chr + (off)))
#define SPR ((ClothVec4 *)0x70000000)
#define BONE(n) ((u8 *)CF(0x320, u8 *) + (n) * 0x140 + 0x90)

/* DEBT(TYPE): non-void (no value is produced): v0 stays live at the exit, which keeps the first flag test out of the delay slot */
s32 Sg_ClothStep(Chr *chr)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    ClothVert v100;
    ClothVert pad110;
    ClothVert v120;
    ClothVert pad130[2];
    ClothVec4 v150;
    ClothVec4 v160;
    ClothVec4 v170;
    ClothVec4 v180;
    float pad190[16];
    float scale, wind, f27, f25, f23, dist, f28, f24, f20, damp, len;
    ClothWorkB *work;
    ClothInfoB *info;
    int repeat;
    int soft;
    int reset;
    int total;
    int has_plane;
    ClothVert *wp;
    int i, j, k, c;
    ClothCol *col;
    ClothVec4 *cw;
    ClothVert *v;
    ClothVec4 *spr = (ClothVec4 *)0x70000000;

    if (!((s32)(((s64)chr->flags.raw << 11) >> 32) & 1)) {
        return;
    }
    if (!((s32)(((s64)chr->flags.raw << 10) >> 32) & 1)) {
        return;
    }
    scale = *(float *)(CF(0x1D0, u8 *) + 0x3C);
    if ((u32)(chr->u828.flags2 >> 35) & 1) {
        chr->u828.flags2 &= ~(1UL << 34);
    }
    has_plane = (u32)(chr->u828.flags2 >> 35) & 1;
    if ((u32)((u64)chr->flags.raw >> 33) & 1) {
        wind = chr->f818 * scale;
        Sg_CreateVectorFromHV(&v120, chr->f810, chr->f814);
    } else {
        wind = g_SgWindSpeed * scale;
        Sg_CreateVectorFromHV(&v120, g_SgWindDirH, g_SgWindDirV);
    }
    f27 = CF(0x820, float);
    wp = &v100;
    f25 = CF(0x824, float);
    vu0_sub(wp, &CF(0x690, float), &CF(0x6A0, float));
    f23 = CF(0x14, float) - CF(0x24, float);
    dist = sqrtf(vu0_dot(wp, wp));
    f28 = 0.0f;
    if (MsBattleCheck() != 0) {
        chr->u828.flags2 &= ~(1UL << 34);
        dist = 0.0f;
        f24 = 17.0f;
        f23 = 0.0f;
        if (CF(0, u16) == 3 && (u32)(CF(0x738, s32) - 0x310B0) < 2) {
            f25 = 0.0f;
            f27 = 0.0f;
        }
        if (chr->u828.s.f828 != 0.0f) {
            f28 = chr->u828.s.f828;
        }
    } else {
        int far = (0.1f < dist) ? 1 : 0;
        if (far) {
            f24 = 3.4f;
            if ((u32)(chr->u828.flags2 >> 33) & 1) {
                f24 = 1.7f;
            }
        } else {
            f24 = 0.3f;
            if ((u32)(chr->u828.flags2 >> 33) & 1) {
                f24 = 0.15f;
            }
        }
    }
    f20 = scale * scale;
    chr->u828.flags2 &= ~(1UL << 33);
    repeat = 0;
    f23 *= f20;
    reset = 0;
    if (chr->h81C != 0 || f24 < dist || ((u32)(chr->u828.flags2 >> 34) & 1)) {
        reset = 1;
        repeat = chr->h81E;
    }
    chr->u828.flags2 &= ~(1UL << 34);
    if (has_plane) {
        CF(0x1C, float) = 1.0f;
        v170.x = 0.0f;
        v170.y = 0.0f;
        v170.z = 0.0f;
        v170.w = 1.0f;
        sceVu0TransposeMatrix(m3, &CF(0x230, float));
        {
            ClothVec4 *p170;

            Sg_MatrixApplyVec3((p170 = &v170, (Vec4 *)&v180), (Vec4 *)m3, (Vec4 *)&CF(0x80, float));
            sceVu0ApplyMatrix(&v160, &CF(0x1F0, float), p170);
        }
    }
    do {
        for (i = 0; i < CF(0x1CC, ClothHdrB *)->cloth_count; i++) {
            ClothVert *verts;

            work = &CF(0x1C8, ClothWorkB *)[i];
            info = work->info;
            if (info->group_count == 0) {
                continue;
            }
            sceVu0MulMatrix(m1, &CF(0x1F0, float), BONE(info->h0));
            soft = chr->h81C == 0;
            if ((s32)(((s64)chr->flags.raw << 9) >> 32) & 1) {
                v150.x = v150.y = v150.z = 0.0f;
            } else {
                v150.x = work->f20 - m1[12];
                v150.y = work->f24 - m1[13];
                v150.z = work->f28 - m1[14];
                len = vu0_dot(&v150, &v150);
                len = sqrtf(len);
                if (f24 < len) {
                    soft = 0;
                    reset = 1;
                    repeat = chr->h81E;
                    v150.x = v150.y = v150.z = 0.0f;
                } else {
                    len = len / 1.7f;
                    v150.x *= f20;
                    v150.y *= f20;
                    v150.z *= f20;
                    len = len * len;
                    if (f28 != 0.0f) {
                        if (chr->u828.s.f828 < len) {
                            len = chr->u828.s.f828;
                        }
                    }
                    if ((s32)(chr->u828.flags2 >> 32) & 1) {
                        v150.y = (v150.y + f23) * f27;
                    } else {
                        v150.y = 0.0f;
                    }
                    {
                        float t = f25 * len;

                        v150.x *= t;
                        v150.z *= t;
                    }
                }
            }
            work->f20 = m1[12];
            work->f24 = m1[13];
            work->f28 = m1[14];
            sceVu0InversMatrix(m0, m1);
            for (c = 0; c < CF(0x1CC, ClothHdrB *)->h2C; c++) {
                col = &CF(0x1CC, ClothHdrB *)->cols[c];
                cw = (ClothVec4 *)(CF(0x324, u8 *) + c * 0x60);

                sceVu0MulMatrix(m2, &CF(0x1F0, float), BONE(col->hA));
                if ((u32)((u16)col->h8 - 1) < 2) {
                    Sg_MatrixApplyVec3((Vec4 *)(cw + 1), (Vec4 *)BONE(col->hA), (Vec4 *)((u8 *)col + 0x20));
                }
                sceVu0ApplyMatrix(SPR, m2, (u8 *)col + 0x10);
                sceVu0ApplyMatrix(cw, m0, SPR);
                cw->x *= f20;
                cw->y *= f20;
                cw->z *= f20;
            }
            if (has_plane) {
                sceVu0ApplyMatrix(&v170, m0, &v160);
                v170.x *= f20;
                v170.y *= f20;
                v170.z *= f20;
            }
            sceVu0InversMatrix(m3, BONE(info->h0));
            verts = work->dst_verts;
            for (j = 0; j < info->group_count; j++) {
                ClothGrp *grp = &info->groups[j];
                u16 *idx;
                s16 *sp;
                int type;

                damp = 0.0f;
                if (soft) {
                    damp = grp->f18;
                }
                {
                    int r = func_002EFD78() % 1000;

                    v100 = v120;
                    len = (float)r * wind;
                    v100.x = v100.x * len + v150.x;
                    v100.y = v100.y * len + v150.y;
                    v100.z = v100.z * len + v150.z;
                }
                if (reset) {
                    v100.y = scale * 100.0f * 1000.0f;
                } else {
                    v100.y = v100.y + grp->f4 * scale;
                }
                v100.y = v100.y + grp->f4 * scale;
                k = 0;
                Sg_MatrixApplyVec3((Vec4 *)wp, (Vec4 *)m0, (Vec4 *)wp);
                for (; k < grp->b13; k++) {
                    sceVu0MulMatrix(m2, m3, BONE(grp->p20[k].h10));
                    sceVu0ApplyMatrix(&verts[grp->h1C + k], m2, &grp->p20[k]);
                }
                total = grp->h1C + grp->b13;
                idx = grp->idx;
                for (k = 0; k < grp->h0; k++) {
                    verts[k] = work->src_verts[*idx++];
                }
                if (soft) {
                    for (k = grp->h0; k < grp->h1C; k++) {
                        verts[k].x += v100.x + verts[k + total].x;
                        verts[k].y += v100.y + verts[k + total].y;
                        verts[k].z += v100.z + verts[k + total].z;
                    }
                } else {
                    for (k = grp->h0; k < grp->h1C; k++) {
                        verts[k].x += v100.x;
                        verts[k].y += v100.y;
                        verts[k].z += v100.z;
                    }
                }
                sp = grp->springs;
                while ((type = *sp) != 0) {
                    int n = sp[1];

                    sp += 6;

                    switch (type) {
                    case 1:
                        Sg_ClothRodMaxPin((ClothSpring *)sp, n, (ClothVec4 *)verts);
                        break;
                    case 2:
                        Sg_ClothRodMax((ClothSpring *)sp, n, (ClothVec4 *)verts);
                        break;
                    case 3:
                        Sg_ClothRodMinPin((ClothSpring *)sp, n, (ClothVec4 *)verts);
                        break;
                    case 4:
                        Sg_ClothRodMin((ClothSpring *)sp, n, (ClothVec4 *)verts);
                        break;
                    case 5:
                        Sg_ClothRodFixPin((ClothSpring *)sp, n, (ClothVec4 *)verts);
                        break;
                    case 6:
                        Sg_ClothRodFix((ClothSpring *)sp, n, (ClothVec4 *)verts);
                        break;
                    }
                    sp = (s16 *)((ClothSpring *)sp + n);
                }
                for (k = grp->h0; k < grp->h1C - grp->h1E; k++) {
                    ClothVert *vel, *prev;

                    v = &verts[k];

                    for (c = 0; c < grp->b12; c++) {
                        int ci = grp->p14[c];

                        col = &CF(0x1CC, ClothHdrB *)->cols[ci];
                        cw = (ClothVec4 *)(CF(0x324, u8 *) + ci * 0x60);

                        if (col->h8 == 0) {
                            vu0_sub(spr, v, cw);
                            len = vu0_dot(spr, spr);
                            if (len < col->f4) {
                                len = sqrtf(len);
                                spr->x /= len;
                                spr->y /= len;
                                spr->z /= len;
                                spr->x *= col->f0 - len;
                                spr->y *= col->f0 - len;
                                spr->z *= col->f0 - len;
                                v->x += spr->x;
                                v->y += spr->y;
                                v->z += spr->z;
                            }
                        } else if (col->h8 == 2) {
                            ClothVec4 v1D0;
                            float d;
                            float e;

                            vu0_sub(&v1D0, v, cw);
                            d = vu0_dot(&v1D0, cw + 1);
                            vu0_scale(spr, cw + 1, d);
                            vu0_sub(spr, &v1D0, spr);
                            e = vu0_dot(spr, spr);
                            d = d * col->fC;
                            len = e + d * d;
                            if (len < col->f4) {
                                len = col->f0 / sqrtf(len);
                                vu0_scale(spr, &v1D0, len);
                                vu0_add(v, cw, spr);
                            }
                        } else if (col->h8 == 1) {
                            vu0_sub(spr, v, cw);
                            len = vu0_dot(spr, cw + 1);
                            if (len < 0.0f) {
                                len = len * 1.2f;
                                vu0_scale(spr, cw + 1, len);
                                vu0_sub(v, v, spr);
                            }
                        }
                    }
                    if (has_plane) {
                        spr->x = v->x - v170.x;
                        spr->y = v->y - v170.y;
                        spr->z = v->z - v170.z;
                        len = spr->x * v180.x + spr->y * v180.y + spr->z * v180.z;
                        if (len < 0.0f) {
                            len *= 1.2f;
                            v->x -= len * v180.x;
                            v->y -= len * v180.y;
                            v->z -= len * v180.z;
                        }
                    }
                    vel = v + total;
                    prev = vel + total;
                    v->w = 1.0f;
                    work->src_verts[*idx] = *v;
                    vel->x = (v->x - prev->x) * damp;
                    vel->y = (v->y - prev->y) * damp;
                    vel->z = (v->z - prev->z) * damp;
                    *prev = *v;
                    idx++;
                }
                for (; k < grp->h1C; k++) {
                    ClothVert *vel, *prev;

                    v = &verts[k];

                    if (has_plane) {
                        spr->x = v->x - v170.x;
                        spr->y = v->y - v170.y;
                        spr->z = v->z - v170.z;
                        len = spr->x * v180.x + spr->y * v180.y + spr->z * v180.z;
                        if (len < 0.0f) {
                            len *= 1.2f;
                            v->x -= len * v180.x;
                            v->y -= len * v180.y;
                            v->z -= len * v180.z;
                        }
                    }
                    vel = v + total;
                    prev = vel + total;
                    v->w = 1.0f;
                    work->src_verts[*idx] = *v;
                    vel->x = (v->x - prev->x) * damp;
                    vel->y = (v->y - prev->y) * damp;
                    vel->z = (v->z - prev->z) * damp;
                    *prev = *v;
                    idx++;
                }
                verts += total * 3;
            }
        }
        reset = 0;
    } while (repeat-- != 0);
    chr->h81C = 0;
    chr->flags.raw &= ~0x800000;
}

void Sg_VecAdd(Vec4 *dst, const Vec4 *a, const Vec4 *b)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vadd.xyz $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(a), "r"(b), "r"(dst)
                     : "memory");
}

void Sg_VecSub(Vec4 *dst, const Vec4 *a, const Vec4 *b)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vsub.xyz $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(a), "r"(b), "r"(dst)
                     : "memory");
}

float Sg_VecDot(const Vec4 *a, const Vec4 *b)
{
    u32 bits;
    float dot;
    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(a) : "memory");
    __asm__ volatile("lqc2 $vf5, 0(%0)" : : "r"(b) : "memory");
    __asm__ volatile("vmul.xyz $vf5, $vf4, $vf5");
    __asm__ volatile("vaddy.x $vf5, $vf5, $vf5y");
    __asm__ volatile("vaddz.x $vf5, $vf5, $vf5z");
    __asm__ volatile("qmfc2.ni %0, $vf5" : "=r"(bits));
    __asm__ volatile("mtc1 %1, %0" : "=f"(dot) : "r"(bits));
    return dot;
}

void Sg_VecScale(Vec4 *dst, const Vec4 *src, float scale)
{
    VU0_SCALE_XYZ(dst, src, scale);
}

void Sg_VecCopy4(u_long128 *dst, u_long128 *src)
{
    register u_long128 t __asm__("$6") = *src; /* DEBT(FAKE): original quadword temp lives in a2 */
    *dst = t;
}
