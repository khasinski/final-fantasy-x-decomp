/* tu_008 0x1074a8-0x10ad70: low; ~Ch (config/tu_map.tsv) */
/* Per-frame calculation of all characters. Ch_CalcMain, called by Sg_MainLoop, picks walk, run or water motions,
 * turns and moves the characters, handles gravity and water and advances the animation. ch_neck.c then calls the
 * other parts: mouth, bone matrices, positions of body points and motion events (sounds, battle signals, texture
 * changes). Apply_Envelope skins the vertices and normals for Ch_DrawMain. */
#include "ffx/source_lines.h"
#include "common.h"
#include "ch_func_check.h"
#include "ffx/chr_cmd.h"
#include "ffx/ee_regs.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_motion_names.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/globals.h"
#include "vu0.h"

#ifdef FFX_TARGET_OPM
void DebugPrintf(char *fmt, ...);
extern char g_ChCalcMotionEventFmt[], g_ChCalcMouthVersionExpr[];
extern char g_ChCalcEventBattle[], g_ChCalcEventSound[], g_ChCalcEventTexture[];
extern char g_ChCalcEventEffect[], g_ChCalcEventUnknown[];
#endif

s32 Ch_GetFuka(s32 i)
{
    return g_ChrFuka[i];
}

int Ch_SetFuka(s32 i, s32 ticks)
{
    g_ChrFuka[i] = ticks;
    NO_RESULT;
}

static inline float wrap_angle(float angle)
{
    CH_RETURN_IF_INVALID_ANGLE(angle);
    while (angle > 3.141592f) {
        angle -= 2.0f * 3.141592f;
    }
    while (angle < -3.141592f) {
        angle += 2.0f * 3.141592f;
    }
    return angle;
}

float Sg_AngleApproach(float angle, float target, float step)
{
    float diff = wrap_angle(angle - target);
    float res;

    if (diff == 0.0f) {
        return target;
    }
    if (diff > 0.0f) {
        if (diff < step) {
            step = diff;
        }
        res = angle - step;
    } else {
        if (diff > -step) {
            step = -diff;
        }
        res = angle + step;
    }
    return wrap_angle(res);
}

void Ch_Sound(Chr *chr, s32 a);

#define SET_MOTION_OR_SEQUENCE(chr, mode, id) { \
    int motion = (id); \
    if ((motion & 0xFFFF) < 0x1000) { \
        Ch_SetSysMotion((chr), (mode), motion); \
    } else { \
        Ch_SetSequence((chr), motion); \
    } \
}

void Ch_MoveMotion(Chr *chr)
{
    if ((s32)((s64)((u64)chr->flags.raw << (32 - CHR_FLAG_SMOOTH_TURN)) >> 32) & 1) {
        float step;
        float from, to;

        if (chr->speed > chr->runSpeed) {
            step = 30.0f * 3.141592f / 180.0f;
        } else if (chr->speed != 0.0f) {
            step = 20.0f * 3.141592f / 180.0f;
        } else {
            step = 18.0f * 3.141592f / 180.0f;
        }

        from = wrap_angle(chr->rot);
        to = wrap_angle(chr->dir);
        chr->rot = Sg_AngleApproach(from, to, step);
    }
    if (chr->vm.waitMotion) {
        chr->flags.raw &= ~(1 << CHR_FLAG_MOVE_MOTION);
        return;
    }
    if (chr->speed > chr->runSpeed) {
        SET_MOTION_OR_SEQUENCE(chr, 0, chr->moves[2]);
        chr->vm.waitMotion = 0;
        chr->flags.raw |= (1 << CHR_FLAG_MOVE_MOTION);
    } else if (chr->speed != 0.0f) {
        SET_MOTION_OR_SEQUENCE(chr, 0, chr->moves[1]);
        chr->vm.waitMotion = 0;
        chr->flags.raw |= (1 << CHR_FLAG_MOVE_MOTION);
    } else {
        if ((s32)((s64)((u64)chr->flags.raw << (32 - CHR_FLAG_MOVE_MOTION)) >> 32) & 1) {
            Ch_Sound(chr, 5);
        }
        chr->flags.raw &= ~(1 << CHR_FLAG_MOVE_MOTION);
        SET_MOTION_OR_SEQUENCE(chr, 0, chr->moves[0]);
        chr->vm.waitMotion = 0;
        chr->flags.raw |= (1 << CHR_FLAG_STAND_MOTION);
    }
    Ch_MotionSetLoop(chr, 0);
}

void Sg_SetSuimen(float y)
{
    g_SgWaterSurfaceY = y;
    g_SgWaterLimitY = y;
}

float Sg_GetSuimen(void)
{
    return g_SgWaterSurfaceY;
}

void Sg_SetWaterLimit(float y)
{
    g_SgWaterLimitY = y;
}

void Ch_AutoMotion(Chr *chr)
{
    float speed = chr->speed;
    register float held __asm__("$f2"); /* DEBT(REG): second copy of the speed in f2, distance 3 without it */

    held = speed;
    if ((s32)((s64)((u64)chr->flags.raw << (32 - CHR_FLAG_SMOOTH_TURN)) >> 32) & 1) {
        float step;
        float from, to;

        if (speed > chr->runSpeed) {
            step = (30.0f * 3.141592f / 180.0f);
        } else if (held != 0.0f) {
            step = (20.0f * 3.141592f / 180.0f);
        } else {
            step = (18.0f * 3.141592f / 180.0f);
        }
        from = wrap_angle(chr->rot);
        to = wrap_angle(chr->dir);
        chr->rot = Sg_AngleApproach(from, to, step);
    }
    if (chr->vm.waitMotion == 0) {
        if (chr->speed != 0.0f) {
            if (chr->position.y < g_SgWaterSurfaceY + 1.0f) {
                SET_MOTION_OR_SEQUENCE(chr, 2, chr->moves[18]);
            } else {
                SET_MOTION_OR_SEQUENCE(chr, 2, chr->moves[19]);
            }
            chr->vm.waitMotion = 0;
            if (chr->grav < 1.0) {
                chr->grav += 0.15;
            }
        } else {
            SET_MOTION_OR_SEQUENCE(chr, 2, chr->moves[16]);
            chr->vm.waitMotion = 0;
        }
    }
}

#undef SET_MOTION_OR_SEQUENCE

s8 Ch_GetMotionType(Chr *chr)
{
    return chr->motionType;
}

void FloatTween_Step(FloatTween *t)
{
    if (t->cur != t->dst) {
        if (t->frames != 0) {
            t->cur = t->cur + (t->dst - t->cur) / (float)t->frames;
        } else {
            t->cur = t->dst;
        }
    }
    if (t->frames != 0) {
        t->frames--;
    }
}

void Ch_GuiSetCalcNormAll(s32 on)
{
    g_ChrGuiCalcNormal = on & 0x1;
}

s32 Ch_GuiGetCalcNormal(void)
{
    return g_ChrGuiCalcNormal;
}

void Ch_ReserveCalcNorm(Chr *chr)
{
    CH_CHECK(g_ChCalc, chr, 527);
    if (!((s32)chr->flags.raw & (1 << CHR_FLAG_CALC_NORMALS))) {
        chr->flags.raw |= (1 << CHR_FLAG_NORMALS_REQUESTED);
    }
}

void Ch_ReserveCalcNorm2(Chr *chr)
{
    CH_CHECK(g_ChCalc, chr, 533);
    if (!((s32)chr->flags.raw & (1 << CHR_FLAG_CALC_NORMALS))) {
        chr->flags.raw |= (1 << CHR_FLAG_NORMALS_ONCE);
    }
}

s32 Ch_SetCalcNorm(Chr *chr, s32 on)
{
    s32 old = (s32)chr->flags.raw & (1 << CHR_FLAG_CALC_NORMALS);

    FLAGS_SET(chr, CHR_FLAG_CALC_NORMALS, on);
    return old;
}

s32 Ch_GetCalcNorm(Chr *chr)
{
    CH_CHECK(g_ChCalc, chr, 545);
    return (s32)chr->flags.raw & (1 << CHR_FLAG_CALC_NORMALS);
}

void Ch_SetCalcNorm2(Chr *chr, s32 on)
{
#ifdef FFX_TARGET_OPM
    extern char g_ChCalcNorm2Fmt[];

    CH_CHECK(g_ChCalc, chr, 550);
    DebugPrintf(g_ChCalcNorm2Fmt, g_SgFrameCount, chr->name, on);
#endif
    FLAGS_SET(chr, CHR_FLAG_NORMALS_IN_TURN, on);
}

void Ch_AllSetCalcNorm(int on)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active) {
            Ch_SetCalcNorm(p, on);
        }
    }
}

void Ch_AllReserveCalcNorm(void)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active) {
            Ch_ReserveCalcNorm(p);
        }
    }
}

void Ch_RequestCalcNormal(void)
{
    g_ChrCalcNormalRequest = 0x1;
}

void Ch_CalcNormalAutoInit(void)
{
    g_ChrCalcNormCursor = 0;
}

void Ch_DrawReserveCalcNorm(void)
{
    s32 n = 500 - Sg_GetFuka(0);
    Chr *p;

    if (n < 39) {
        return;
    }
    n /= 40;
    if (g_ChrCalcNormCursor == 0) {
        g_ChrCalcNormCursor = g_ChrPool;
    }
    p = g_ChrCalcNormCursor;
    while (n != 0) {
        p++;
        if (p >= g_ChrPool + g_ChrPoolCount) {
            p = g_ChrPool;
        }
        if (p == g_ChrCalcNormCursor) {
            break;
        }
        if (p->active && (p->flags.raw & ((1 << CHR_FLAG_NORMALS_IN_TURN_ID) | (1 << CHR_FLAG_NORMALS_IN_TURN))) && ((s32)((u64)p->flags.raw >> CHR_FLAG_DRAWN) & 1)) {
            Ch_ReserveCalcNorm2(p);
            n--;
            g_ChrCalcNormCursor = p;
        }
    }
    if (n != 0) {
        g_ChrCalcNormCursor = 0;
    }
}

void Sg_EnvelopeVtexWeight16(const u16 *records, Vec4 *dst, const Vec4 *matrix);
void Sg_EnvelopeVtexWeight8(const u16 *records, Vec4 *dst, const Vec4 *matrix);
void Sg_EnvelopeNormWeight16(const u16 *records, Vec4 *dst, const Vec4 *matrix);
void Sg_EnvelopeNormWeight8(const u16 *records, Vec4 *dst, const Vec4 *matrix);
struct Vec4;
void sg_normalize(struct Vec4 *vectors, int count);

void Apply_Envelope(Chr *chr)
{
    Vec4 m0[4];
    Vec4 m1[4];
    s32 do_norm = 0;
    s32 prev;
    s32 i;

    if (g_ChrGuiCalcNormal != 0 || ((s32)chr->flags.raw & (1 << CHR_FLAG_CALC_NORMALS)) || (FLAGS_BIT(chr, CHR_FLAG_NORMALS_REQUESTED) && g_ChrCalcNormalRequest != 0) || FLAGS_BIT(chr, CHR_FLAG_NORMALS_ONCE)) {
        s32 b4;

        do_norm = 1;
        if (FLAGS_BIT(chr, CHR_FLAG_NORMALS_REQUESTED)) {
            chr->flags.raw &= ~(1 << CHR_FLAG_NORMALS_REQUESTED);
            g_ChrCalcNormalRequest--;
        }
        b4 = FLAGS_BIT(chr, CHR_FLAG_NORMALS_ONCE);
        if (b4 != 0) {
            chr->flags.raw = (chr->flags.raw & ~(1 << CHR_FLAG_NORMALS_ONCE)) | ((s64)(b4 ^ 1) << CHR_FLAG_NORMALS_ONCE);
        }
    }
    prev = -1;
    for (i = 0; i < chr->hdr->envelopeCount; i++) {
        ChrNormEntry *e = &DISC_PTR(ChrNormEntry, chr->hdr->positionEnvelopes)[i];

        if (prev != e->baseBone) {
            prev = e->baseBone;
            sceVu0InversMatrix(m1, chr->slots[prev].baseMatrix);
        }
        sceVu0MulMatrix(m0, m1, chr->slots[e->bone].baseMatrix);
        if (e->weight16 != 0) {
            Sg_EnvelopeVtexWeight16(DISC_PTR(u16, e->records), chr->ents[e->model].positions, m0);
        } else {
            Sg_EnvelopeVtexWeight8(DISC_PTR(u16, e->records), chr->ents[e->model].positions, m0);
        }
        if (do_norm != 0) {
            e = &DISC_PTR(ChrNormEntry, chr->hdr->normalEnvelopes)[i];
            if (e->records != 0) {
                if (e->weight16 != 0) {
                    Sg_EnvelopeNormWeight16(DISC_PTR(u16, e->records), chr->ents[e->model].normals, m0);
                } else {
                    Sg_EnvelopeNormWeight8(DISC_PTR(u16, e->records), chr->ents[e->model].normals, m0);
                }
            }
        }
    }
    if (do_norm != 0) {
        for (i = 0; i < chr->hdr->modelCount; i++) {
            ChrEnt *ent = &chr->ents[i];

            sg_normalize(ent->normals, ent->data->normalCount);
        }
    }
}

void Ch_SetRotX(Chr *chr, float angle, float degreesPerFrame)
{
    CH_CHECK(g_ChCalc, chr, 664);
    if (degreesPerFrame != 0.0f) {
        chr->rotXTarget = wrap_angle(angle);
        chr->rotXStep = degreesPerFrame * 3.141592f / 180.0f;
    } else {
        chr->rotX = chr->rotXTarget = wrap_angle(angle);
        chr->rotXStep = 0.0f;
    }
}

extern char g_ChrRadianErrorFmt[];
#ifdef FFX_TARGET_OPM
extern char g_ChCalcRadianExpr[], g_ChCalcModelExpr[], g_ChCalcElementExpr[];
#endif
void sceVu0UnitMatrix(void *);
void sceVu0CopyMatrix(void *, void *);
void sceVu0RotMatrixX(void *, void *, float);
void sceVu0RotMatrixY(void *, void *, float);
void sceVu0RotMatrixZ(void *, void *, float);
float Sg_AngleApproach(float, float, float);
void Ch_ElemCalcQuaternion(ChrSlot *slot);

typedef union {
    u64 d[2];
    Vec4 v;
} Vec4CE;

#define SPAD_MAT ((float (*)[4])0x70000000)

/* Reports an angle beyond ten turns, then brings it into -pi..pi. */
static inline float check_angle(float angle)
{
    if (!(angle < 62.83184f && angle > -62.83184f)) {
        sprintf(g_SgStringWorkBuf, g_ChrRadianErrorFmt, angle);
#ifdef FFX_TARGET_OPM
        if (!(angle < 62.83184f && angle > -62.83184f)) {
            int ra;
            MIPS_STORE_RA_T7(&ra);
            Sg_Assert(0, g_ChCalcRadianExpr, g_ChCalcSource, 680, g_SgStringWorkBuf, ra);
        }
#endif
    }
    while (angle > 3.141592f) {
        angle -= 2.0f * 3.141592f;
    }
    while (angle < -3.141592f) {
        angle += 2.0f * 3.141592f;
    }
    return angle;
}

void Ch_CalcElement(Chr *chr)
{
    float scale;
    float m0[4][4];
    float m40[4][4];
    Vec4CE v80;
    s32 i;
    ChrSlot *slot;

    CH_CHECK_LOCAL(g_ChCalc, chr, 696);
    slot = &chr->rootBone;
    sceVu0UnitMatrix(slot->baseMatrix);
    sceVu0UnitMatrix(slot->matrix10);
    sceVu0UnitMatrix(slot->matrix50);
#ifdef FFX_TARGET_OPM
    CH_ASSERT(g_ChCalc, chr->ents, g_ChCalcModelExpr, 703, 0);
    CH_ASSERT(g_ChCalc, chr->slots, g_ChCalcElementExpr, 704, 0);
#endif
    if (chr->bindTarget != 0) {
        Chr *parent;
        ChrParam *p;
        float sc;

        sceVu0UnitMatrix(SPAD_MAT);
        parent = chr->bindTarget;
        scale = 1.0f / parent->param->dataScale;
        sc = chr->bindScale * scale;
        SPAD_MAT[2][2] = sc;
        SPAD_MAT[1][1] = sc;
        SPAD_MAT[0][0] = sc;
        sceVu0MulMatrix(m0, parent->slots[chr->bindElement].baseMatrix, SPAD_MAT);
        v80 = *(Vec4CE *)chr->bindOffset;
        p = chr->bindTarget->param;
        v80.v.x *= p->dataScale;
        v80.v.y *= p->dataScale;
        v80.v.z *= p->dataScale;
        sceVu0ApplyMatrix(&v80, m0, &v80);
        m0[3][0] = v80.v.x;
        m0[3][1] = v80.v.y;
        m0[3][2] = v80.v.z;
        sceVu0MulMatrix(slot->matrix10, chr->bindTarget->rootBone.matrix10, m0);
    } else if (chr->orgMatrix != 0) {
        sceVu0CopyMatrix(slot->matrix10, chr->orgMatrix);
    } else {
        float ry;

        sceVu0UnitMatrix(SPAD_MAT);
        scale = chr->param->dataScale / chr->param->motionScale * 0.01f;
        SPAD_MAT[0][0] = chr->scaleX * scale;
        SPAD_MAT[1][1] = chr->scaleY * scale;
        SPAD_MAT[2][2] = chr->scaleZ * scale;
        if (chr->rotXTarget != 0.0f) {
            chr->rotX = Sg_AngleApproach(chr->rotX, chr->rotXTarget, chr->rotXStep);
            sceVu0RotMatrixX(SPAD_MAT, SPAD_MAT, chr->rotX);
        }
        ry = check_angle(-chr->rot - 3.141592f / 2.0f);
        sceVu0RotMatrixY(SPAD_MAT, SPAD_MAT, ry);
        SPAD_MAT[3][0] = chr->position.x + chr->offsetX;
        SPAD_MAT[3][1] = chr->position.y + chr->offsetY;
        SPAD_MAT[3][2] = chr->position.z + chr->offsetZ;
        sceVu0CopyMatrix(slot->matrix10, SPAD_MAT);
    }
    sceVu0UnitMatrix(m40);
    {
        float f114 = chr->orgMatrixScale;
        float f3C = chr->param->invDataScale;
        m40[0][0] = f3C / (chr->scaleX * f114);
        m40[1][1] = f3C / (chr->scaleY * f114);
        m40[2][2] = f3C / (chr->scaleZ * f114);
    }
    sceVu0MulMatrix(slot->matrix50, slot->matrix10, m40);
    slot = chr->slots;
    for (i = 0; i < chr->hdr->boneCount; i++, slot++) {
        if (slot->replaceMatrix != 0) {
            sceVu0CopyMatrix(slot->baseMatrix, slot->replaceMatrix);
            slot->replaceMatrix = 0;
        } else {
            sceVu0UnitMatrix(SPAD_MAT);
            SPAD_MAT[0][0] = slot->scale[0];
            SPAD_MAT[1][1] = slot->scale[1];
            SPAD_MAT[2][2] = slot->scale[2];
            sceVu0RotMatrixX(SPAD_MAT, SPAD_MAT, slot->rotation[0]);
            sceVu0RotMatrixY(SPAD_MAT, SPAD_MAT, slot->rotation[1]);
            sceVu0RotMatrixZ(SPAD_MAT, SPAD_MAT, slot->rotation[2]);
            SPAD_MAT[3][0] = slot->translation[0];
            SPAD_MAT[3][1] = slot->translation[1];
            SPAD_MAT[3][2] = slot->translation[2];
            sceVu0MulMatrix(slot->baseMatrix, slot->parent->baseMatrix, SPAD_MAT);
            if (slot->quatMatrix != 0) {
                Ch_ElemCalcQuaternion(slot);
            }
        }
    }
}

s32 Ch_ElemGetDirect(Chr *chr, s32 key)
{
    ParamTbl *t = chr->param->tbl6C;
    ParamEntry *e;
    s32 n = t->entries[2].count;

    n--;
    e = DISC_PTR(ParamEntry, t->entries[2].address);
    while (n != -1) {
        if ((e->key & 0x3FFF) == key) {
            return e->val;
        }
        e++;
        n--;
    }
    return 0;
}

s32 Ch_ElemGetAttr(Chr *chr, s32 key, void *attr, void *vec)
{
    Vec4 *d = (Vec4 *)vec;
    ChrParam *p;
    ParamTbl *t;
    ParamEntry *e;
    s32 *out = attr;
    s32 n;

    *out = 0;
    if (d != 0) {
        d->x = d->y = d->z = 0.0f;
        d->w = 1.0f;
    }
    p = chr->param;
    t = p->tbl6C;
    if (t == 0) {
        return 0;
    }
    n = t->entries[2].count;
    n--;
    e = DISC_PTR(ParamEntry, t->entries[2].address);
    while (n != -1) {
        if ((e->key & 0x3FFF) == key) {
            *out = e->val;
            switch (e->key & 0xC000) {
            case 0:
                if (d != 0) {
                    d->x = d->y = d->z = 0.0f;
                    d->w = 1.0f;
                }
                return 0;
            case 0x4000:
                if (d != 0) {
                    float s = 10000.0f / p->dataScale / p->dataScale * p->motionScale;

                    d->x = e->offset[0] * s;
                    d->y = e->offset[1] * s;
                    d->z = e->offset[2] * s;
                    d->w = 1.0f;
                }
                return 1;
            case 0x8000:
                return 2;
            }
            return 0;
        }
        e++;
        n--;
    }
    return 0;
}

s32 Ch_OptposGetExist(Chr *chr, s32 i)
{
    return chr->optPositions[i].w != 0;
}

void Ch_OptposGet(Chr *a, int i, void *b)
{
    Chr *chr = a;
    ChrVector *dst = b;

    if (chr->optPositions[i].w == 0.0f) {
        if (chr->optPositions[0].w == 0.0f) {
            dst->x = chr->rootBone.matrix10[3][0];
            dst->y = chr->rootBone.matrix10[3][1];
            dst->z = chr->rootBone.matrix10[3][2];
            dst->w = 1.0f;
        } else {
            *dst = chr->optPositions[0];
        }
    } else {
        *dst = chr->optPositions[i];
    }
}

void Ch_OptposGetCameraRef(Chr *chr, ChrVector *dst)
{
    *dst = chr->cameraRef;
}

void Ch_OptposGetBase(Chr *chr, void *dst)
{
    Ch_OptposGet(chr, 0, dst);
}

s32 Ch_OptposGetElement(Chr *chr, s32 point, Vec4 *offset)
{
    s32 out;

    Ch_ElemGetAttr(chr, point, &out, offset);
    return out;
}

void Ch_OptposGetMatrix(Chr *chr, s32 point, sptr offset, void *matrix)
{
    s32 out;

    Ch_ElemGetAttr(chr, point, &out, (void *)offset);
    Ch_ElemGetMatrix(chr, out, matrix);
}

void Ch_OptposGetBottom(Chr *chr, ChrVector *dst)
{
    *dst = chr->bottom;
}

void Ch_OptposGetTop(Chr *chr, ChrVector *dst)
{
    *dst = chr->top;
}


void Ch_OptposCalc(Chr *chr)
{
    ChrParam *p;
    ParamTbl *t;
    ParamEntry *e;
    s32 i;
    s32 n;
    float s;
    ChrVector v0;
    ChrVector v1;
    ChrVector v2;
    ChrVector v3;
    float m[4][4];
    float dy1;
    float dy2;

    for (i = 21; i >= 0; i--) {
        chr->optPositions[i].w = 0.0f;
    }
    p = chr->param;
    t = p->tbl6C;
    if (t == 0) {
        return;
    }
    s = 10000.0f / p->dataScale / p->dataScale * p->motionScale;
    n = t->entries[2].count;
    e = DISC_PTR(ParamEntry, t->entries[2].address);
    for (i = 0; i < n; i++, e++) {
        s32 idx = e->key & 0x3FFF;

        sceVu0MulMatrix(m, chr->rootBone.matrix10, chr->slots[e->val].baseMatrix);
        switch ((s16)e->key & 0xC000) {
        case 0:
        case 0x8000:
            chr->optPositions[idx].x = m[3][0];
            chr->optPositions[idx].y = m[3][1];
            chr->optPositions[idx].z = m[3][2];
            break;
        case 0x4000:
            v1.x = e->offset[0] * s;
            v1.y = e->offset[1] * s;
            v1.z = e->offset[2] * s;
            v1.w = 1.0f;
            sceVu0ApplyMatrix(&chr->optPositions[idx], m, &v1);
            break;
        }
        chr->optPositions[idx].w = 1.0f;
    }
    Ch_OptposGet(chr, 0, &v2);
    chr->cameraRef = v2;
    chr->cameraRef.y -= chr->camHeight;
    Ch_OptposGet(chr, 7, &v2);
    Ch_OptposGet(chr, 8, &v3);
    v2.x = (v2.x + v3.x) * 0.5f;
    v2.z = (v2.z + v3.z) * 0.5f;
    v2.y = (v2.y > v3.y) ? v2.y : v3.y;
    Ch_OptposGet(chr, 1, &v3);
    chr->previousBottom = chr->bottom;
    v2.x = v3.x = (v3.x + v2.x) * 0.5f;
    v2.z = v3.z = (v3.z + v2.z) * 0.5f;
    chr->bottom = v2;
    chr->top = v3;
    dy1 = chr->top.y - chr->bottom.y;
    if (dy1 < 0.0f) {
        dy1 = -dy1;
    }
    chr->optHeight = dy1;
    dy2 = chr->position.y - chr->bottom.y;
    if (dy2 < 0.0f) {
        dy2 = -dy2;
    }
    v2.y -= dy1 * 0.8f;
    chr->bottomDistance = dy2;
    chr->lightTarget = v2;
}

#ifdef FFX_TARGET_OPM
extern char g_ChCalcReplaceMatrixFmt[], g_ChCalcQuatMatrixFmt[];
#endif

void Ch_ElemSetReplaceMatrix(Chr *chr, s32 i, void *matrix)
{
#ifdef FFX_TARGET_OPM
    if ((u32)matrix & 15) {
        DebugPrintf(g_ChCalcReplaceMatrixFmt, chr->name, i, matrix);
        BREAK();
    }
#endif
    chr->slots[i].replaceMatrix = matrix;
}

void Ch_ElemSetQuatMatrix(Chr *chr, s32 i, float ratio, void *matrix)
{
#ifdef FFX_TARGET_OPM
    if ((u32)matrix & 15) {
        DebugPrintf(g_ChCalcQuatMatrixFmt, chr->name, i, matrix);
        BREAK();
    }
#endif
    chr->slots[i].quatMatrix = matrix;
    chr->slots[i].quatRatio = ratio;
}

float Sg_VectorGetLength2(float *a, float *b)
{
    float d[3];

    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    return sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
}

float Sg_VectorGetLength(float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void Ch_IdEnableShade(Chr *chr, s32 on)
{
    FLAGS_SET(chr, CHR_FLAG_MAP_SHADE, on);
}

typedef struct {
    u8 pad00[0x40];
    float pos40[4];
    u8 pad50[0x40];
    float pos90[4];
    float posA0[4];
    float posB0[4];
} ChrShadeView;

s32 Ch_IdGetShade0(Chr *chr);
s32 Ch_IdGetShade1(Chr *chr);
s32 Ch_IdGetShade2(Chr *chr);
void Ch_SetShadeID(Chr *chr, float v, s32 frames);

void Ch_IdShadeCalc(Chr *chr)
{
    ChrShadeView *sv = (ChrShadeView *)chr;
    float v[4];

    if (Sg_IdExistShade() == 0) {
        return;
    }
    if (!FLAGS_BIT(chr, CHR_FLAG_MAP_SHADE)) {
        return;
    }
    v[0] = Sg_VectorGetLength2(sv->pos40, sv->pos90);
    v[1] = Sg_VectorGetLength2(sv->pos40, sv->posA0);
    v[2] = Sg_VectorGetLength2(sv->pos40, sv->posB0);
    sceVu0Normalize(v, v);
    v[0] = 1.0f - v[0];
    v[1] = 1.0f - v[1];
    v[2] = 1.0f - v[2];
    sceVu0Normalize(v, v);
    v[0] *= Ch_IdGetShade0(chr) / 31.0f;
    v[1] *= Ch_IdGetShade1(chr) / 31.0f;
    v[2] *= Ch_IdGetShade2(chr) / 31.0f;
    Ch_SetShadeID(chr, Sg_VectorGetLength(v), 3);
}

void Ch_EffectSetMotionEventFunc(Chr *chr, ChrMotionCallback callback, s32 context)
{
    chr->eventCallback = callback;
    chr->eventContext = context;
}

void Ch_SetDumpMotEv(s8 on)
{
    g_ChrDumpMotEv = on;
}

s8 Ch_GetDumpMotEv(void)
{
    return g_ChrDumpMotEv;
}

s32 MsEffectSignal(s32 id, s32 a, s32 b);
void tex_anim_no_set(s32 a, s32 b, s32 c);

void Ch_MotEvent(Chr *chr)
{
    ChrMotionEvent *ev;
    s32 cur;
    s32 prev;
    s32 i;

    if (chr->events == 0) {
        return;
    }
    cur = chr->appliedFrame >> 8;
    prev = chr->previousEventFrame;
    if (prev < cur) {
        for (i = 0, ev = chr->events; i < chr->eventCount; i++) {
            s32 step;
#ifdef FFX_TARGET_OPM
            const char *name;
#endif
            if (prev < ev->endFrame && cur >= ev->startFrame) {
                switch (ev->kind) {
                case 5:
                    MsEffectSignal(chr->battleChrNum, ev->value, 0);
#ifdef FFX_TARGET_OPM
                    name = g_ChCalcEventBattle;
#endif
                    break;
                case 1:
                    Ch_Sound(chr, ev->value);
#ifdef FFX_TARGET_OPM
                    name = g_ChCalcEventSound;
#endif
                    break;
                case 3:
                    if (chr->textureAnim != 0) {
                        tex_anim_no_set(chr->textureAnimSlot, (u16)ev->value >> 8, (u16)ev->value & 0xFF);
                    }
#ifdef FFX_TARGET_OPM
                    name = g_ChCalcEventTexture;
#endif
                    break;
                case 2:
                    if (chr->eventCallback != 0) {
                        chr->eventCallback(chr->eventContext, ev->value);
                    }
#ifdef FFX_TARGET_OPM
                    name = g_ChCalcEventEffect;
#endif
                    break;
#ifdef FFX_TARGET_OPM
                default:
                    name = g_ChCalcEventUnknown;
                    break;
#endif
                }
#ifdef FFX_TARGET_OPM
                if (g_ChrDumpMotEv) {
                    DebugPrintf(g_ChCalcMotionEventFmt, g_SgFrameCount, chr->name, name, ev->kind, i, cur,
                                chr->previousEventFrame, ev->value, ev->startFrame, ev->endFrame);
                }
#endif
            }
            step = ev->extraWords * 4 + (s32)sizeof(*ev);
            ev = (ChrMotionEvent *)((u8 *)ev + step);
        }
    }
    chr->previousEventFrame = cur;
}

void Ch_AllClearFlags24(void)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active) {
            p->flags.raw &= ~(1L << CHR_FLAG_ANIMATED);
            p->flags.raw &= ~(1L << CHR_FLAG_MOVED);
            p->flags.raw &= ~(1L << CHR_FLAG_STAND_MOTION);
        }
    }
}

void chr_texanim_memory_move(ChrParamSub *a, int b);

void Ch_MoveChrBlk(ParamTbl *a, ParamTbl *b)
{
    ChrParam *blk = 0;
    s32 i;
    Chr *chr;
    sptr diff;

    for (i = 0; i < 40; i++) {
        if (chrblk[i].id != -1 && chrblk[i].tbl6C == b) {
            blk = &chrblk[i];
        }
    }
    if (blk != 0) {
        Ch_CbArcMapping(blk, a);
        diff = (uptr)a - (uptr)b;
        for (chr = g_ChrPool; chr != g_ChrPool + g_ChrPoolCount; chr++) {
            if (chr->active && chr->param == blk) {
                Ch_CbMapping(chr, blk);
                EE_PROTO(s32 (*)(Chr *), Ch_TextureReMapping)(chr); /* an int result is reserved here, Ch_TextureSetup calls it as void */
                if (chr->textureAnim != 0) {
                    chr_texanim_memory_move(chr->param->textures, chr->textureAnimSlot);
                }
                if (chr->boneRemap != 0) {
                    chr->boneRemap = (ChrBoneRemap *)((u8 *)chr->boneRemap + diff);
                }
            }
        }
    }
}

void Ch_ClothResetRelation(Chr *chr)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active && !FLAGS_BIT(p, CHR_FLAG_CLOTH_RESET) && p != chr && p->bindTarget == chr) {
            Ch_ClothReset(p);
        }
    }
}

void Ch_ClothResetAll(void)
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active) {
            Ch_ClothReset(p);
        }
    }
}

extern char g_ChrBlkSrcFileName[];

void MoveChrBlk_(void)
{
    s32 i;

    for (i = 0; i < 40; i++) {
        if (chrblk[i].id != -1) {
            ParamTbl *old = chrblk[i].tbl6C;
            s32 size = Sg_MemGetSize((u8 *)old);
            ParamTbl *mem;

            Sg_MemSetAlign(0x80);
            mem = user_malloc(size, MEM_OWNER_SUGI, g_ChrBlkSrcFileName, 0x4B8 + CHR_BLOCK_LINE);
            memcpy(mem, old, size);
            user_free(old, MEM_OWNER_SUGI);
            Ch_MoveChrBlk(mem, old);
        }
    }
}

void Ch_GetVel(Chr *chr, float *out)
{
    out[0] = chr->previousPosition.x - chr->position.x;
    out[1] = chr->previousPosition.y - chr->position.y;
    out[2] = chr->previousPosition.z - chr->position.z;
}

void Ch_GetVel2(Chr *chr, float *out)
{
    out[0] = chr->lastDrawPosition.x - chr->position.x;
    out[1] = chr->lastDrawPosition.y - chr->position.y;
    out[2] = chr->lastDrawPosition.z - chr->position.z;
}

void Ch_MoveMotion(Chr *chr);
void Ch_AutoMotion(Chr *chr);
float cosf(float);
float sinf(float);
void Sg_ChrMovePushApart(void);
void Ch_Anim(Chr *chr, s32 a);

void Ch_CalcMain(void)
{
    Chr *p;
    float tmp;
    u32 t0;

    if (Sg_GetPause() != 0) {
        return;
    }
    for (p = g_ChrPool; p != (g_ChrPool + g_ChrPoolCount); p++) {
        if (!p->active) {
            continue;
        }
        p->hideFlags &= CHR_HIDE_EVENT | CHR_HIDE_EFFECT | CHR_HIDE_BATTLE;
        if (p->hideFlags != 0 && p->hideCalc == 0) {
            continue;
        }
        if (!FLAGS_BIT(p, CHR_FLAG_CLIP_MOTION)) {
            switch (p->motionType) {
            case 0:
                Ch_MoveMotion(p);
                break;
            case 2:
                Ch_AutoMotion(p);
                break;
            }
        }
        {
            p->flags.motion.running = p->speed > p->runSpeed;
        }
        if (p->speed != 0.0f) {
            float spd;

            tmp = p->dir;
            if (Sg_GetKeepFps() == 2 && FLAGS_BIT(p, CHR_FLAG_KEEP_FPS)) {
                spd = p->speed * 0.05f * g_SgFrameStepScale;
            } else {
                spd = p->speed * 0.05f;
            }
            p->displacement[0] = cosf(tmp) * spd;
            p->displacement[2] = sinf(tmp) * spd;
            p->flags.raw |= (1ULL << CHR_FLAG_MOVED);
        } else {
            p->displacement[0] = 0.0f;
            p->displacement[2] = 0.0f;
        }
        p->previousPosition = p->position;
    }
    Sg_ChrMovePushApart();
    if (g_SgWaterLimitY < g_SgWaterSurfaceY) {
        g_SgWaterLimitY = g_SgWaterSurfaceY;
    }
    for (p = g_ChrPool; p != (g_ChrPool + g_ChrPoolCount); p++) {
        if (!p->active) {
            continue;
        }
        if (p->hideFlags != 0 && p->hideCalc == 0) {
            continue;
        }
        {
            p->flags.motion.underWater = g_SgWaterSurfaceY < p->position.y - 8.5f;
        }
        switch (p->gravityMode) {
        case 0:
            p->grav = 0.0f;
            if (!FLAGS_BIT(p, CHR_FLAG_NO_MAP_ID)) {
                if (p->groundY < p->position.y) {
                    p->position.y = p->groundY;
                }
            }
            break;
        case 1:
            p->grav = 0.0f;
            p->position.y = p->groundY;
            break;
        case 2: {
            float damp;
            float target;
            float g = 0.32688832f;

            tmp = 0.0f;
            if (g_SgWaterSurfaceY < p->position.y - 8.5f) {
                tmp = 1.0f;
            } else if (g_SgWaterSurfaceY < p->position.y) {
                tmp = (p->position.y - g_SgWaterSurfaceY) / 8.5f;
            }
            if (tmp != 0.0f) {
                damp = 0.5f;
                p->grav -= g * 0.5f;
                if (p->position.y < g_SgWaterLimitY) {
                    p->position.y += (g_SgWaterLimitY - p->position.y) / 10.0f;
                    if (p->grav < 0.0f) {
                        p->grav = 0.0f;
                    }
                }
            } else {
                damp = 1.0f;
                p->grav += g;
            }
            if (p->grav < tmp * -2.0f) {
                p->grav = tmp * -2.0f;
            }
            target = (p->bottomDistance < p->thickness) ? p->thickness : p->bottomDistance;
            p->groundDistance += (target - p->groundDistance) / 30.0f;
            if (p->groundY < p->position.y + p->grav + p->groundDistance) {
                p->grav = 0.0f;
                p->position.y = p->groundY - p->groundDistance;
            }
            p->position.y += p->grav * damp;
            break;
        }
        }
    }
    t0 = EE_T0_COUNT;
    for (p = g_ChrPool; p != (g_ChrPool + g_ChrPoolCount); p++) {
        if (!p->active) {
            continue;
        }
        if (p->hideFlags != 0 && p->hideCalc == 0) {
            continue;
        }
        p->flags.raw |= (1ULL << CHR_FLAG_ANIMATED);
        Ch_Anim(p, FLAGS_BIT(p, CHR_FLAG_ANIMATED));
        {
            s32 i;
            for (i = 0; i < CHR_TWEEN_COUNT; i++) {
                FloatTween_Step(&p->tweens[i]);
            }
        }
    }
    g_ChrFuka[1] = EE_T0_COUNT - t0;
}

void func_00109B80(void) {
}

void Ch_MouthSetAutoTalk(Chr *chr, int on)
{
    chr->mouthAutoTalk = on;
}

s8 Ch_MouthGetAutoTalk(Chr *chr)
{
    return chr->mouthAutoTalk;
}

void Ch_GuiSetMouthTh(s32 threshold)
{
    if (threshold < 0) {
        threshold = 0;
    }
    if (threshold > 200) {
        threshold = 200;
    }
    g_ChrMouthTh = threshold;
}

s16 Ch_GuiGetMouthTh(void)
{
    return g_ChrMouthTh;
}

void Ch_GuiSetTalk(s8 a, s8 b)
{
    g_ChrGuiTalkA = a;
    g_ChrGuiTalkB = b;
}

s8 Ch_GuiGetTalk(void)
{
    return g_ChrGuiTalkA;
}

typedef struct {
    s8 talking;
    u8 pad01[3];
    float f04;
    s16 opening;
    s16 goal;
    u8 pad0C;
    u8 framesLeft;
    u8 pad0E;
    u8 step;
} MouthWork;

void Ch_MouthInit(Chr *chr) {
    ((MouthWork *)&chr->mouthAutoTalk)->f04 = 1234.0f;
}

extern u8 g_ChrMouthTalkTable[];

/* Chooses how long the next opening lasts and how fast the mouth gets there. */
static inline void mouth_next(MouthWork *w)
{
    w->framesLeft = ((rand() >> 5) & 3) + 1;
    w->step = rand() >> 5;
    w->step = w->step % 20 + 1;
}

void Ch_Mouth(Chr *chr)
{
    MouthWork *w = (MouthWork *)&chr->mouthAutoTalk;
    int elem;

    switch (g_ChrGuiTalkA) {
    default:
        if (w->talking == 0) { /* DEBT(FAKE): the same steps as case 2; one copy matches only with a goto */
            if (w->opening == w->goal && w->opening == 0) {
                return;
            }
            w->goal = 0;
            mouth_next(w);
            break;
        }
        /* fall through */
    case 1:
    case 3:
        if (w->framesLeft == 0) {
            w->goal = rand() >> 5;
            if (w->goal < 0) {
                w->goal = -w->goal;
            }
            w->goal = w->goal % 100 - 30;
            if (w->goal < 0) {
                w->goal = 0;
            }
            mouth_next(w);
        }
        break;
    case 2:
        if (w->opening == w->goal && w->opening == 0) {
            return;
        }
        w->goal = 0;
        mouth_next(w);
        break;
    }
    if (g_ChrGuiTalkA == 1) {
        w->goal = g_ChrMouthTalkTable[g_ChrGuiTalkB];
    }
    w->framesLeft--;
    if (w->opening != w->goal) {
        if (w->opening > w->goal) {
            w->opening -= w->step;
            if (w->opening < w->goal) {
                w->opening = w->goal;
            }
        } else {
            w->opening += w->step;
            if (w->opening > w->goal) {
                w->opening = w->goal;
            }
        }
    }
    elem = Ch_OptposGetElement(chr, 13, 0);
    if (elem != 0) {
        ChrSlot *slot = &chr->slots[elem];
        float angle = w->opening;

        angle /= 10.0f;
#ifdef FFX_TARGET_OPM
        CH_ASSERT(g_ChCalc, chr->param->version >= 0x1611, g_ChCalcMouthVersionExpr, 1441, 0);
#endif
        if (chr->param->mouthReverse != 0) {
            angle = -angle;
        }
        angle = wrap_angle(angle * 3.141592f / 180.0f);
        slot->rotation[0] = chr->param->mouthRotX;
        slot->rotation[1] = chr->param->mouthRotY;
        slot->rotation[2] = chr->param->mouthRotZ;
        /* The original wraps the angle again after adding it, although nothing reads the result. */
        switch (chr->param->mouthAxis) {
        case 0:
            slot->rotation[0] += angle;
            angle = wrap_angle(angle);
            break;
        case 1:
            slot->rotation[1] += angle;
            angle = wrap_angle(angle);
            break;
        case 2:
            slot->rotation[2] += angle;
            angle = wrap_angle(angle);
            break;
        }
    }
    if (chr->textureAnim != 0) {
        if (w->opening > g_ChrMouthTh) {
            tex_anim_pos_set(chr->textureAnimSlot, 1, 0);
        } else {
            tex_anim_pos_set(chr->textureAnimSlot, 1, 1);
        }
    }
}

void Sg_QuaternionToMatrix(float *q, float (*m)[4]);

void Ch_ElemCalcQuaternion(ChrSlot *slot) {
    float q1[4];
    float q0[4];
    float t = slot->quatRatio;
    float x, y, z;

    if (t != 0.0f) {
        x = slot->pos[0];
        y = slot->pos[1];
        z = slot->pos[2];
        if (t == 1.0f) {
            sceVu0CopyMatrix(slot->baseMatrix, slot->quatMatrix);
        } else if (t != 0.0f) {
            Sg_MatrixToQuaternion((float (*)[4])slot->baseMatrix, q0);
            Sg_MatrixToQuaternion((float (*)[4])slot->quatMatrix, q1);
            Sg_QuaternionSlerp(q0, q1, q1, slot->quatRatio);
            Sg_QuaternionToMatrix(q1, (float (*)[4])slot->baseMatrix);
        }
        slot->pos[0] = x;
        slot->pos[1] = y;
        slot->pos[2] = z;
    }
}

#ifndef FFX_PARTIAL_EE
/* Ch_Mouth uses the GUI level to select a target opening. */
s16 g_ChrMouthTh PAL_DATA("chr_mouth_threshold") = 10;
u8 g_ChrMouthTalkTable[] PAL_DATA("chr_mouth_talk") = { 60, 70, 120, 200 };
#endif
