/* tu_021 0x113ff8-0x115e70: low; ~Ch (config/tu_map.tsv) */
/* Cloth simulation of characters. Ch_DrawMain runs it for each drawn character: it moves the loose vertices of the
 * cloth by gravity, wind and the motion of the body, keeps their distances with rods (longest, shortest or fixed
 * length), and pushes them out of the body's collision shapes. Extra passes settle the cloth when the character jumps
 * to another place; their number depends on the character. It also holds the global and per-character wind. */
#include "common.h"
#include "ffx/ee_regs.h"
#include "vu0.h"
#include "ffx/vu0_lib.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/chr_motion_names.h"

typedef struct ClothSpring {
    s16 from, to;       /* vertices */
    float length;
    float lengthSquared;
} ClothSpring;

typedef struct ClothVec4 {
    float x;
    float y;
    float z;
    float w;
} ClothVec4;

float sqrtf(float x);

void Sg_ClothRodMaxPin(ClothSpring *rod, int count, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)EE_SCRATCHPAD;

    for (; count--; rod++) {
        ClothVec4 *v0 = &verts[rod->from];
        ClothVec4 *v1 = &verts[rod->to];
        float d2;

        vu0_sub_xyz_vf4(sp, v1, v0);
        d2 = vu0_dot_xyz_vf4(sp, sp);
        if (d2 > rod->lengthSquared) {
            float d = sqrtf(d2);
            vu0_scale_xyz_vf4(sp, sp, rod->length / d);
            vu0_add_xyz_vf4(v1, v0, sp);
        }
    }
}

void Sg_ClothRodMax(ClothSpring *rod, int count, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)EE_SCRATCHPAD;

    for (; count--; rod++) {
        ClothVec4 *v0 = &verts[rod->from];
        ClothVec4 *v1 = &verts[rod->to];
        float d2;

        vu0_sub_xyz_vf4(sp, v1, v0);
        d2 = vu0_dot_xyz_vf4(sp, sp);
        if (d2 > rod->lengthSquared) {
            float d = sqrtf(d2);
            vu0_scale_xyz_vf4(sp, sp, ((d - rod->length) / d) * 0.5f);
            vu0_add_xyz_vf4(v0, v0, sp);
            vu0_sub_xyz_vf4(v1, v1, sp);
        }
    }
}

void Sg_ClothRodMinPin(ClothSpring *rod, int count, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)EE_SCRATCHPAD;

    for (; count--; rod++) {
        ClothVec4 *v0 = &verts[rod->from];
        ClothVec4 *v1 = &verts[rod->to];
        float d2;

        vu0_sub_xyz_vf4(sp, v1, v0);
        d2 = vu0_dot_xyz_vf4(sp, sp);
        if (d2 < rod->lengthSquared) {
            float d = sqrtf(d2);
            vu0_scale_xyz_vf4(sp, sp, rod->length / d);
            vu0_add_xyz_vf4(v1, v0, sp);
        }
    }
}

void Sg_ClothRodMin(ClothSpring *rod, int count, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)EE_SCRATCHPAD;

    for (; count--; rod++) {
        ClothVec4 *v0 = &verts[rod->from];
        ClothVec4 *v1 = &verts[rod->to];
        float d2;

        vu0_sub_xyz_vf4(sp, v1, v0);
        d2 = vu0_dot_xyz_vf4(sp, sp);
        if (d2 < rod->lengthSquared) {
            float d = sqrtf(d2);
            vu0_scale_xyz_vf4(sp, sp, ((d - rod->length) / d) * 0.5f);
            vu0_add_xyz_vf4(v0, v0, sp);
            vu0_sub_xyz_vf4(v1, v1, sp);
        }
    }
}

void Sg_ClothRodFixPin(ClothSpring *rod, int count, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)EE_SCRATCHPAD;

    for (; count--; rod++) {
        ClothVec4 *v0 = &verts[rod->from];
        ClothVec4 *v1 = &verts[rod->to];
        float d2;
        float d;

        vu0_sub_xyz_vf4(sp, v1, v0);
        d2 = vu0_dot_xyz_vf4(sp, sp);
        d = sqrtf(d2);
        vu0_scale_xyz_vf4(sp, sp, rod->length / d);
        vu0_add_xyz_vf4(v1, v0, sp);
    }
}

void Sg_ClothRodFix(ClothSpring *rod, int count, ClothVec4 *verts)
{
    ClothVec4 *sp = (ClothVec4 *)EE_SCRATCHPAD;

    for (; count--; rod++) {
        ClothVec4 *v0 = &verts[rod->from];
        ClothVec4 *v1 = &verts[rod->to];
        float d2;
        float d;

        vu0_sub_xyz_vf4(sp, v1, v0);
        d2 = vu0_dot_xyz_vf4(sp, sp);
        d = sqrtf(d2);
        vu0_scale_xyz_vf4(sp, sp, ((d - rod->length) / d) * 0.5f);
        vu0_add_xyz_vf4(v0, v0, sp);
        vu0_sub_xyz_vf4(v1, v1, sp);
    }
}

typedef struct ClothVert {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(8))) ClothVert;

/* A vertex that follows a bone. */
typedef struct ClothAnchor {
    float point[4];
    s16 bone;
    u8 pad12[0xE];
} ClothAnchor;

/* The vertices of a group: pinned ones first, loose ones, then the anchors. After them two more arrays of the same
 * length hold the velocities and the previous positions. */
typedef struct ClothMeshGroup {
    s16 pinned_count;       /* taken from the model */
    s16 h2;
    float gravity;
    u16 *indices;
    s16 *springs;           /* lists of ClothSpring with a head of six s16: type and count */
    u8 pad10[2];
    s8 collider_count;
    s8 fixed_count;         /* anchors */
    s16 *colliders;
    float damping;
    s16 vert_count;         /* pinned and loose */
    s16 free_count;         /* the last loose ones ignore the colliders */
    ClothAnchor *anchors;
} ClothMeshGroup;

typedef struct ClothMeshInfo {
    u16 bone;
    u8 pad2[0x16];
    u16 group_count;
    u8 pad1A[2];
    ClothMeshGroup *groups;
} ClothMeshInfo;

typedef struct ClothWork {
    ClothMeshInfo *info;
    s8 pad4[4];
    ClothVert *src_verts;
    ClothVert *dst_verts;
    s8 pad10[0x10];
    float lastX, lastY, lastZ; /* place of the bone in the last step */
    u8 pad2C[4];
} ClothWork;

enum { CLOTH_SPHERE, CLOTH_PLANE, CLOTH_ELLIPSOID };

typedef struct ClothCollider {
    float radius;
    float radiusSquared;
    s16 shape;              /* CLOTH_SPHERE and so on */
    s16 bone;
    float axisScale;        /* of an ellipsoid */
    float center[4];
    float normal[4];        /* or axis */
    u8 pad30[0x10];
} ClothCollider;

typedef struct ClothModelHdr {
    u8 pad0[6];
    u16 cloth_count;
    u8 pad8[0x24];
    u16 collider_count;
    u8 pad2E[2];
    ClothCollider *colliders;
} ClothModelHdr;

typedef struct ChrClothView {
    u8 pad0[0x1C8];
    ClothWork *cloth_works;
    ClothModelHdr *cloth_hdr;
} ChrClothView;

void Ch_ClothResetRelation(Chr *);

void Ch_ClothReset2(void *a)
{
    Chr *chr = a;
    ChrClothView *cv = a;
    ClothVert unused; /* DEBT(PADDING): unused 16-byte vector in the original frame */
    s32 i;

    if (!((s32)(((s64)chr->flags.raw << (32 - CHR_FLAG_HAS_CLOTH)) >> 32) & 1)) {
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

    chr->flags.raw |= (1 << CHR_FLAG_CLOTH_RESET);
    Ch_ClothResetRelation(chr);
}

void Ch_ClothReset(void *a)
{
    Ch_ReserveCalcNorm2(a);
    Ch_ClothReset2(a);
}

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

void Ch_WindSetEnable(Chr *chr, s32 on)
{
    FLAGS_SET(chr, CHR_FLAG_WIND, on);
}

s32 Ch_WindGetEnable(Chr *chr)
{
    return (s32)((u64)chr->flags.raw >> CHR_FLAG_WIND) & 1;
}

void Ch_WindSet(Chr *chr, float x, float y, float z)
{
    chr->windDirH = y;
    chr->windDirV = z;
    chr->windSpeed = x;
    Ch_WindSetEnable(chr, 1);
}

void Ch_WindGet(Chr *chr, float *x, float *y, float *z)
{
    if (y != 0) {
        *y = chr->windDirH;
    }
    if (z != 0) {
        *z = chr->windDirV;
    }
    if (x != 0) {
        *x = chr->windSpeed;
    }
}

void Sg_MatrixApplyVec3(Vec4 *dst, const Vec4 *basis, const Vec4 *direction)
{
    vu0_apply_basis_vf4(dst, basis, direction);
}

void Ch_ClothSetFast(Chr *c) {
 c->clothFast = 1;
 c->clothState.s.maxFollow = 0;
 switch(c->id) {
 case 7: case 107: c->clothFastRepeat=20; break;
 case 2: case 3: case 45: case 102: case 103: c->clothFastRepeat=10; c->clothState.s.maxFollow=2.0f; break;
 case 6: case 106: c->clothFastRepeat=15; break;
 case 1: case 4: case 44: case 101: case 104: case 122: c->clothFastRepeat=10; break;
 default:c->clothFastRepeat=1;break;
 }
}

int Ch_ClothSetAtariJimenCheck(Chr *chr)
{
    chr->clothState.flags &= ~(1UL << CHR_CLOTH_GROUND_PLANE);
    if (chr->id == 2 || chr->id == 0x66) {
        switch (chr->vm.sequence) {
        case 0x2113D:
        case 0x2113E:
        case 0x2113F:
        case 0x6610CC:
            chr->clothState.flags |= (1UL << CHR_CLOTH_GROUND_PLANE);
            break;
        }
    }
    NO_RESULT;
}

void Ch_ClothSetParaEdit(s8 on)
{
    g_ChrClothParaEdit = on;
}

s8 Ch_ClothGetParaEdit(void)
{
    return g_ChrClothParaEdit;
}

void Ch_ClothSetY(float ratio)
{
    g_ChrClothY = ratio;
}

void Ch_ClothSetXZ(float ratio)
{
    g_ChrClothXZ = ratio;
}

#ifdef FFX_TARGET_OPM
extern char g_ClothHandleExpr[], g_ClothSource[], g_ClothInvalidHandle[], g_ClothModelsExpr[];
extern int g_ChrDisposeCaller;
void Ch_FunctionHistoryPush(s32 *chr);
void Sg_AssertMsg(int flag, const char *expr, const char *file, int line, char *fmt, int pc, ...);
#endif

void Ch_ClothEnableGrav(Chr *chr, int on)
{
    u64 *w;

#ifdef FFX_TARGET_OPM
    MIPS_STORE_RA_T7(&g_ChrDisposeCaller);
    if (chr == 0) {
        int ra;

        MIPS_STORE_RA_T7(&ra);
        Sg_AssertMsg(1, g_ClothHandleExpr, g_ClothSource, 442, g_ClothInvalidHandle, ra);
    }
    Ch_FunctionHistoryPush((s32 *)chr);
    if (chr->hdr->modelCount == 0) {
        int ra;

        MIPS_STORE_RA_T7(&ra);
        Sg_AssertMsg(1, g_ClothModelsExpr, g_ClothSource, 442, 0, ra);
    }
#endif
    w = &chr->clothState.flags;
    *w = (*w & ~(1L << CHR_CLOTH_MOVES_Y)) | ((u64)(on & 1) << CHR_CLOTH_MOVES_Y);
}

void Sg_CreateVectorFromHV(void *out, float a, float b);
void sceVu0TransposeMatrix(void *a, void *b);

#define SPR ((ClothVec4 *)EE_SCRATCHPAD)
#define BONE(n) (chr->slots[n].baseMatrix)
#define CLOTH_HDR(chr) ((ClothModelHdr *)(chr)->hdr)
#define COLLIDER_WORK(chr, n) ((ClothVec4 *)((u8 *)(chr)->collisionWork + (n) * 0x60)) /* center and normal, relative to the cloth */

/* DEBT(TYPE): non-void (no value is produced): v0 stays live at the exit, which keeps the first flag test out of the delay slot */
int Sg_ClothStep(Chr *chr)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float frame[16];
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
    ClothWork *work;
    ClothMeshInfo *info;
    int repeat;
    int soft;
    int reset;
    int total;
    int has_plane;
    ClothVert *wp;
    int i, j, k, c;
    float *m3;
    u16 *idx;
    ClothCollider *col;
    ClothVec4 *cw;
    ClothVert *v;
    ClothVec4 *spr = (ClothVec4 *)EE_SCRATCHPAD;

    if (!((s32)(((s64)chr->flags.raw << (32 - CHR_FLAG_HAS_CLOTH)) >> 32) & 1)) {
        NO_RESULT;
    }
    if (!((s32)(((s64)chr->flags.raw << (32 - CHR_FLAG_CLOTH_ON)) >> 32) & 1)) {
        NO_RESULT;
    }
    scale = chr->param->invDataScale;
    if ((u32)(chr->clothState.flags >> CHR_CLOTH_GROUND_PLANE) & 1) {
        chr->clothState.flags &= ~(1UL << CHR_CLOTH_SETTLE);
    }
    has_plane = (u32)(chr->clothState.flags >> CHR_CLOTH_GROUND_PLANE) & 1;
    if ((u32)((u64)chr->flags.raw >> CHR_FLAG_WIND) & 1) {
        wind = chr->windSpeed * scale;
        Sg_CreateVectorFromHV(&v120, chr->windDirH, chr->windDirV);
    } else {
        wind = g_SgWindSpeed * scale;
        Sg_CreateVectorFromHV(&v120, g_SgWindDirH, g_SgWindDirV);
    }
#ifdef FFX_TARGET_OPM
    if (g_ChrClothParaEdit != 0) {
        f27 = g_ChrClothY;
        f25 = g_ChrClothXZ;
    } else
#endif
    {
        f27 = chr->clothFollowY;
        f25 = chr->clothFollowXZ;
    }
    wp = &v100;
    vu0_sub_xyz_vf4(wp, &chr->previousBottom, &chr->bottom);
    f23 = chr->position.y - chr->previousPosition.y;
    dist = sqrtf(vu0_dot_xyz_vf4(wp, wp));
    f28 = 0.0f;
    if (MsBattleCheck() != 0) {
        chr->clothState.flags &= ~(1UL << CHR_CLOTH_SETTLE);
        dist = 0.0f;
        f24 = 17.0f;
        f23 = 0.0f;
        if (chr->id == 3 && (u32)(chr->vm.sequence - 0x310B0) < 2) {
            f25 = 0.0f;
            f27 = 0.0f;
        }
        if (chr->clothState.s.maxFollow != 0.0f) {
            f28 = chr->clothState.s.maxFollow;
        }
    } else {
        int far = (0.1f < dist) ? 1 : 0;
        if (far) {
            f24 = 3.4f;
            if ((u32)(chr->clothState.flags >> CHR_CLOTH_MOTION_CHANGED) & 1) {
                f24 = 1.7f;
            }
        } else {
            f24 = 0.3f;
            if ((u32)(chr->clothState.flags >> CHR_CLOTH_MOTION_CHANGED) & 1) {
                f24 = 0.15f;
            }
        }
    }
    f20 = scale * scale;
    chr->clothState.flags &= ~(1UL << CHR_CLOTH_MOTION_CHANGED);
    repeat = 0;
    f23 *= f20;
    reset = 0;
    if (chr->clothFast != 0 || f24 < dist || ((u32)(chr->clothState.flags >> CHR_CLOTH_SETTLE) & 1)) {
        reset = 1;
        repeat = chr->clothFastRepeat;
    }
    chr->clothState.flags &= ~(1UL << CHR_CLOTH_SETTLE);
    if (has_plane) {
        chr->position.w = 1.0f;
        v170.x = 0.0f;
        v170.y = 0.0f;
        v170.z = 0.0f;
        v170.w = 1.0f;
        m3 = frame;
        sceVu0TransposeMatrix(m3, chr->rootBone.matrix50);
        {
            ClothVec4 *p170;

            Sg_MatrixApplyVec3((p170 = &v170, (Vec4 *)&v180), (Vec4 *)m3, (Vec4 *)chr->normal);
            sceVu0ApplyMatrix(&v160, chr->rootBone.matrix10, p170);
        }
    }
    do {
        for (i = 0; i < CLOTH_HDR(chr)->cloth_count; i++) {
            ClothVert *verts;

            work = &((ClothWork *)chr->ents)[i];
            info = work->info;
            if (info->group_count == 0) {
                continue;
            }
            sceVu0MulMatrix(m1, chr->rootBone.matrix10, BONE(info->bone));
            soft = chr->clothFast == 0;
            if ((s32)(((s64)chr->flags.raw << (32 - CHR_FLAG_CLOTH_RESET)) >> 32) & 1) {
                v150.x = v150.y = v150.z = 0.0f;
            } else {
                v150.x = work->lastX - m1[12];
                v150.y = work->lastY - m1[13];
                v150.z = work->lastZ - m1[14];
                len = vu0_dot_xyz_vf4(&v150, &v150);
                len = sqrtf(len);
                if (f24 < len) {
                    soft = 0;
                    reset = 1;
                    repeat = chr->clothFastRepeat;
                    v150.x = v150.y = v150.z = 0.0f;
                } else {
                    len = len / 1.7f;
                    v150.x *= f20;
                    v150.y *= f20;
                    v150.z *= f20;
                    len = len * len;
                    if (f28 != 0.0f) {
                        if (chr->clothState.s.maxFollow < len) {
                            len = chr->clothState.s.maxFollow;
                        }
                    }
                    if ((s32)(chr->clothState.flags >> CHR_CLOTH_MOVES_Y) & 1) {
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
            work->lastX = m1[12];
            work->lastY = m1[13];
            work->lastZ = m1[14];
            sceVu0InversMatrix(m0, m1);
            for (c = 0; c < CLOTH_HDR(chr)->collider_count; c++) {
                col = &CLOTH_HDR(chr)->colliders[c];
                cw = COLLIDER_WORK(chr, c);

                sceVu0MulMatrix(m2, chr->rootBone.matrix10, BONE(col->bone));
                if ((u32)((u16)col->shape - CLOTH_PLANE) < 2) {
                    Sg_MatrixApplyVec3((Vec4 *)(cw + 1), (Vec4 *)BONE(col->bone), (Vec4 *)col->normal);
                }
                sceVu0ApplyMatrix(SPR, m2, col->center);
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
            m3 = frame;
            sceVu0InversMatrix(m3, BONE(info->bone));
            verts = work->dst_verts;
            for (j = 0; j < info->group_count; j++) {
                ClothMeshGroup *grp = &info->groups[j];
                s16 *sp;
                int type;

                damp = 0.0f;
                if (soft) {
                    damp = grp->damping;
                }
                {
                    int r = rand() % 1000;

                    v100 = v120;
                    len = (float)r * wind;
                    v100.x = v100.x * len + v150.x;
                    v100.y = v100.y * len + v150.y;
                    v100.z = v100.z * len + v150.z;
                }
                if (reset) {
                    v100.y = scale * 100.0f * 1000.0f;
                } else {
                    v100.y = v100.y + grp->gravity * scale;
                }
                v100.y = v100.y + grp->gravity * scale;
                k = 0;
                Sg_MatrixApplyVec3((Vec4 *)wp, (Vec4 *)m0, (Vec4 *)wp);
                for (; k < grp->fixed_count; k++) {
                    sceVu0MulMatrix(m2, m3, BONE(grp->anchors[k].bone));
                    sceVu0ApplyMatrix(&verts[grp->vert_count + k], m2, &grp->anchors[k]);
                }
                total = grp->vert_count + grp->fixed_count;
                idx = grp->indices;
                for (k = 0; k < grp->pinned_count; k++) {
                    verts[k] = work->src_verts[*idx++];
                }
                if (soft) {
                    for (k = grp->pinned_count; k < grp->vert_count; k++) {
                        verts[k].x += v100.x + verts[k + total].x;
                        verts[k].y += v100.y + verts[k + total].y;
                        verts[k].z += v100.z + verts[k + total].z;
                    }
                } else {
                    for (k = grp->pinned_count; k < grp->vert_count; k++) {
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
                for (k = grp->pinned_count; k < grp->vert_count - grp->free_count; k++) {
                    ClothVert *vel, *prev;

                    v = &verts[k];

                    for (c = 0; c < grp->collider_count; c++) {
                        int ci = grp->colliders[c];

                        col = &CLOTH_HDR(chr)->colliders[ci];
                        cw = COLLIDER_WORK(chr, ci);

                        if (col->shape == CLOTH_SPHERE) {
                            vu0_sub_xyz_vf4(spr, v, cw);
                            len = vu0_dot_xyz_vf4(spr, spr);
                            if (len < col->radiusSquared) {
                                len = sqrtf(len);
                                spr->x /= len;
                                spr->y /= len;
                                spr->z /= len;
                                spr->x *= col->radius - len;
                                spr->y *= col->radius - len;
                                spr->z *= col->radius - len;
                                v->x += spr->x;
                                v->y += spr->y;
                                v->z += spr->z;
                            }
                        } else if (col->shape == CLOTH_ELLIPSOID) {
                            ClothVec4 v1D0;
                            float d;
                            float e;

                            vu0_sub_xyz_vf4(&v1D0, v, cw);
                            d = vu0_dot_xyz_vf4(&v1D0, cw + 1);
                            vu0_scale_xyz_vf4(spr, cw + 1, d);
                            vu0_sub_xyz_vf4(spr, &v1D0, spr);
                            e = vu0_dot_xyz_vf4(spr, spr);
                            d = d * col->axisScale;
                            len = e + d * d;
                            if (len < col->radiusSquared) {
                                len = col->radius / sqrtf(len);
                                vu0_scale_xyz_vf4(spr, &v1D0, len);
                                vu0_add_xyz_vf4(v, cw, spr);
                            }
                        } else if (col->shape == CLOTH_PLANE) {
                            vu0_sub_xyz_vf4(spr, v, cw);
                            len = vu0_dot_xyz_vf4(spr, cw + 1);
                            if (len < 0.0f) {
                                len = len * 1.2f;
                                vu0_scale_xyz_vf4(spr, cw + 1, len);
                                vu0_sub_xyz_vf4(v, v, spr);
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
                for (; k < grp->vert_count; k++) {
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
    chr->clothFast = 0;
    chr->flags.raw &= ~(1 << CHR_FLAG_CLOTH_RESET);
    NO_RESULT;
}

void Sg_VecAdd(Vec4 *dst, const Vec4 *a, const Vec4 *b)
{
    vu0_add_xyz_vf4(dst, a, b);
}

void Sg_VecSub(Vec4 *dst, const Vec4 *a, const Vec4 *b)
{
    vu0_sub_xyz_vf4(dst, a, b);
}

float Sg_VecDot(const Vec4 *a, const Vec4 *b)
{
    return vu0_dot_xyz_vf4(a, b);
}

void Sg_VecScale(Vec4 *dst, const Vec4 *src, float scale)
{
    VU0_SCALE_XYZ(dst, src, scale);
}

void Sg_VecCopy4(u_long128 *dst, u_long128 *src)
{
    libvu0_copy_vector(dst, src);
}
