/* tu_008 0x1074a8-0x10ad70: low; ~Ch (config/tu_map.tsv) */
#define Ch_ElemCalcQuaternion _hdr_Ch_ElemCalcQuaternion
#define tex_anim_no_set _hdr_tex_anim_no_set
#define Ch_ElemGetAttr _hdr_Ch_ElemGetAttr
#include "common.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_motion_names.h"
#include "ffx/chr_gs_packet.h"
#include "ffx/globals.h"
#include "vu0.h"
#undef Ch_ElemCalcQuaternion
#undef tex_anim_no_set
#undef Ch_ElemGetAttr

/* Float constants. The EE reads them from the small-data section, at an offset below the global pointer ($gp); other
 * compilers use the value. GP_BARRIER makes the EE compiler read the next constant after this point. */
#if defined(_R5900) || defined(__R5900__)
/* DEBT(REG): address float constants relative to the EE global pointer ($gp). */
register u8 *gp __asm__("$28");
#define GP_FLOAT(offset, value) (*(float *)(gp - (offset)))
#define GP_FLOAT_VOLATILE(offset, value) (*(volatile float *)(gp - (offset)))
#define GP_BARRIER() __asm__("" : "+r"(gp))
#define GP_BARRIER_VOLATILE() __asm__ volatile("" : "+r"(gp))
#else
#define GP_FLOAT(offset, value) (value)
#define GP_FLOAT_VOLATILE(offset, value) (value)
#define GP_BARRIER() ((void)0)
#define GP_BARRIER_VOLATILE() ((void)0)
#endif

s32 Ch_GetFuka(s32 i)
{
    return g_ChrFuka[i];
}

void Ch_SetFuka(s32 i, s32 v)
{
    g_ChrFuka[i] = v;
}

float Sg_AngleApproach(float a, float b, float step)
{
    float diff;
    register float c __asm__("$f2");
    float res;

    MIPS_LWC1_GP(c, 0x7F64, 3.141592f);
    diff = a - b;
    if (diff > c) {
        do {
            diff -= GP_FLOAT(0x7F60, 6.283184f);
        } while (diff > c);
    }
    __asm__("");
    c = GP_FLOAT(0x7F5C, -3.141592f);
    if (diff < c) {
        do {
            diff += GP_FLOAT(0x7F58, 6.283184f);
        } while (diff < c);
    }
    if (diff == 0.0f) {
        return b;
    }
    if (diff > 0.0f) {
        if (diff < step) {
            step = diff;
        }
        res = a - step;
    } else {
        if (diff > -step) {
            step = -diff;
        }
        res = a + step;
    }
    diff = GP_FLOAT(0x7F54, 3.141592f);
    if (res > diff) {
        do {
            res -= GP_FLOAT(0x7F50, 6.283184f);
        } while (res > diff);
    }
    GP_BARRIER();
    diff = GP_FLOAT(0x7F4C, -3.141592f);
    if (res < diff) {
        do {
            res += GP_FLOAT(0x7F48, 6.283184f);
        } while (res < diff);
    }
    return res;
}

void Ch_Sound(Chr *chr, s32 a);

static inline float wrap_angle(float angle)
{
    while (angle > 3.141592f) {
        angle -= 2.0f * 3.141592f;
    }
    while (angle < -3.141592f) {
        angle += 2.0f * 3.141592f;
    }
    return angle;
}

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
    if ((s32)((s64)((u64)chr->flags.raw << 22) >> 32) & 1) {
        float step;
        float from, to;

        if (chr->f160 > chr->f17C) {
            step = 30.0f * 3.141592f / 180.0f;
        } else if (chr->f160 != 0.0f) {
            step = 20.0f * 3.141592f / 180.0f;
        } else {
            step = 18.0f * 3.141592f / 180.0f;
        }

        from = wrap_angle(chr->f164);
        to = wrap_angle(chr->f174);
        chr->f164 = Sg_AngleApproach(from, to, step);
    }
    if (chr->vm.b2A) {
        chr->flags.raw &= (s32)0xF7FFFFFF;
        return;
    }
    if (chr->f160 > chr->f17C) {
        SET_MOTION_OR_SEQUENCE(chr, 0, chr->w768[2]);
        chr->vm.b2A = 0;
        chr->flags.raw |= 0x8000000;
    } else if (chr->f160 != 0.0f) {
        SET_MOTION_OR_SEQUENCE(chr, 0, chr->w768[1]);
        chr->vm.b2A = 0;
        chr->flags.raw |= 0x8000000;
    } else {
        if ((s32)((s64)((u64)chr->flags.raw << 5) >> 32) & 1) {
            Ch_Sound(chr, 5);
        }
        chr->flags.raw &= (s32)0xF7FFFFFF;
        SET_MOTION_OR_SEQUENCE(chr, 0, chr->w768[0]);
        chr->vm.b2A = 0;
        chr->flags.raw |= 0x4000000;
    }
    Ch_MotionSetLoop(chr, 0);
}

void Sg_SetSuimen(float v)
{
    g_SgWaterSurfaceY = v;
    g_SgWaterLimitY = v;
}

float Sg_GetSuimen(void)
{
    return g_SgWaterSurfaceY;
}

void Sg_SetWaterLimit(float v)
{
    g_SgWaterLimitY = v;
}

void Ch_AutoMotion(Chr *chr)
{
    float speed = chr->f160;
    register float held __asm__("$f2");

    held = speed;
    if ((s32)((s64)((u64)chr->flags.raw << 22) >> 32) & 1) {
        float step;
        float from, to;

        if (speed > chr->f17C) {
            step = (30.0f * 3.141592f / 180.0f);
        } else if (held != 0.0f) {
            step = (20.0f * 3.141592f / 180.0f);
        } else {
            step = (18.0f * 3.141592f / 180.0f);
        }
        from = wrap_angle(chr->f164);
        to = wrap_angle(chr->f174);
        chr->f164 = Sg_AngleApproach(from, to, step);
    }
    if (chr->vm.b2A == 0) {
        if (chr->f160 != 0.0f) {
            if (chr->position.value.y < g_SgWaterSurfaceY + 1.0f) {
                SET_MOTION_OR_SEQUENCE(chr, 2, chr->w768[18]);
            } else {
                SET_MOTION_OR_SEQUENCE(chr, 2, chr->w768[19]);
            }
            chr->vm.b2A = 0;
            if (func_002EC198(func_002ED038(chr->f510), 1.0) < 0) {
                chr->f510 = func_002EC440(func_002EBBB0(func_002ED038(chr->f510), 0.15));
            }
        } else {
            SET_MOTION_OR_SEQUENCE(chr, 2, chr->w768[16]);
            chr->vm.b2A = 0;
        }
    }
}

#undef SET_MOTION_OR_SEQUENCE

s8 Ch_GetMotionType(Chr *chr)
{
    return chr->b192;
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

void Ch_GuiSetCalcNormAll(s32 v)
{
    g_ChrGuiCalcNormal = v & 0x1;
}

s32 Ch_GuiGetCalcNormal(void)
{
    return g_ChrGuiCalcNormal;
}

void Ch_ReserveCalcNorm(Chr *chr)
{
    if (!((s32)chr->flags.raw & 1)) {
        chr->flags.raw |= 8;
    }
}

void Ch_ReserveCalcNorm2(Chr *chr)
{
    if (!((s32)chr->flags.raw & 1)) {
        chr->flags.raw |= 0x10;
    }
}

s32 Ch_SetCalcNorm(Chr *chr, s32 v)
{
    s32 old = (s32)chr->flags.raw & 1;

    FLAGS_SET(chr, 0, v);
    return old;
}

s32 Ch_GetCalcNorm(Chr *chr)
{
    return (s32)chr->flags.raw & 0x1;
}

void Ch_SetCalcNorm2(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 2, v);
}

int Ch_AllSetCalcNorm(int v) /* DEBT(TYPE): declared int in q2.h, returns nothing */
{
    Chr *p;

    for (p = g_ChrPool; p != g_ChrPool + g_ChrPoolCount; p++) {
        if (p->active) {
            Ch_SetCalcNorm(p, v);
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
        if (p->active && (p->flags.raw & 6) && ((s32)((u64)p->flags.raw >> 38) & 1)) {
            Ch_ReserveCalcNorm2(p);
            n--;
            g_ChrCalcNormCursor = p;
        }
    }
    if (n != 0) {
        g_ChrCalcNormCursor = 0;
    }
}

void sceVu0InversMatrix(void *dst, void *src);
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

    if (g_ChrGuiCalcNormal != 0 || ((s32)chr->flags.raw & 1) || (FLAGS_BIT(chr, 3) && g_ChrCalcNormalRequest != 0) || FLAGS_BIT(chr, 4)) {
        s32 b4;

        do_norm = 1;
        if (FLAGS_BIT(chr, 3)) {
            chr->flags.raw &= ~8;
            g_ChrCalcNormalRequest--;
        }
        b4 = FLAGS_BIT(chr, 4);
        if (b4 != 0) {
            chr->flags.raw = (chr->flags.raw & ~0x10) | ((s64)(b4 ^ 1) << 4);
        }
    }
    prev = -1;
    for (i = 0; i < chr->hdr->h08; i++) {
        ChrNormEntry *e = &DISC_PTR(ChrNormEntry, chr->hdr->p14)[i];

        if (prev != e->h04) {
            prev = e->h04;
            sceVu0InversMatrix(m1, chr->slots[prev].u90);
        }
        sceVu0MulMatrix(m0, m1, chr->slots[e->h00].u90);
        if (e->h06 != 0) {
            Sg_EnvelopeVtexWeight16(DISC_PTR(u16, e->records), chr->ents[e->h02].positions, m0);
        } else {
            Sg_EnvelopeVtexWeight8(DISC_PTR(u16, e->records), chr->ents[e->h02].positions, m0);
        }
        if (do_norm != 0) {
            e = &DISC_PTR(ChrNormEntry, chr->hdr->p24)[i];
            if (e->records != 0) {
                if (e->h06 != 0) {
                    Sg_EnvelopeNormWeight16(DISC_PTR(u16, e->records), chr->ents[e->h02].normals, m0);
                } else {
                    Sg_EnvelopeNormWeight8(DISC_PTR(u16, e->records), chr->ents[e->h02].normals, m0);
                }
            }
        }
    }
    if (do_norm != 0) {
        for (i = 0; i < chr->hdr->h06; i++) {
            ChrEnt *ent = &chr->ents[i];

            sg_normalize(ent->normals, ent->data->h16);
        }
    }
}

void Ch_SetRotX(Chr *chr, float a, float b)
{
    float c;

    if (b != 0.0f) {
        c = GP_FLOAT(0x7EEC, 3.141592f);
        if (a > c) {
            do {
                a -= GP_FLOAT(0x7EE8, 6.283184f);
            } while (a > c);
        }
        GP_BARRIER();
        c = GP_FLOAT(0x7EE4, -3.141592f);
        if (a < c) {
            do {
                a += GP_FLOAT(0x7EE0, 6.283184f);
            } while (a < c);
        }
        GP_BARRIER_VOLATILE();
        c = GP_FLOAT(0x7EDC, 3.141592f);
        chr->f16C = a;
        chr->f170 = b * c / 180.0f;
    } else {
        __asm__("");
        c = GP_FLOAT(0x7ED8, 3.141592f);
        if (a > c) {
            do {
                a -= GP_FLOAT(0x7ED4, 6.283184f);
            } while (a > c);
        }
        GP_BARRIER();
        c = GP_FLOAT(0x7ED0, -3.141592f);
        if (a < c) {
            do {
                a += GP_FLOAT(0x7ECC, 6.283184f);
            } while (a < c);
        }
        chr->f16C = a;
        chr->f168 = a;
        chr->f170 = 0.0f;
    }
}

extern char g_ChrRadianErrorFmt[];
void sceVu0UnitMatrix(void *);
void sceVu0CopyMatrix(void *, void *);
void sceVu0RotMatrixX(void *, void *, float);
void sceVu0RotMatrixY(void *, void *, float);
void sceVu0RotMatrixZ(void *, void *, float);
void sceVu0ApplyMatrix(void *, void *, void *);
float Sg_AngleApproach(float, float, float);
void Ch_ElemCalcQuaternion(ChrSlot *slot);

typedef union {
    u64 d[2];
    Vec4 v;
} Vec4CE;

#define SPAD_MAT ((float (*)[4])0x70000000)

void Ch_CalcElement(Chr *chr)
{
    register float one __asm__("$f2");
    float m0[4][4];
    float m40[4][4];
    Vec4CE v80;
    s32 i;
    ChrSlot *slot = &chr->rootBone;

    sceVu0UnitMatrix(slot->u90);
    sceVu0UnitMatrix(slot->matrix10);
    sceVu0UnitMatrix(slot->matrix50);
    if (chr->p1A8 != 0) {
        Chr *parent;
        ChrParam *p;
        float sc;

        sceVu0UnitMatrix(SPAD_MAT);
        parent = chr->p1A8;
        {
            one = 1.0f;
            sc = chr->f1C0 * (one / parent->param->f30);
        }
        SPAD_MAT[2][2] = sc;
        SPAD_MAT[1][1] = sc;
        SPAD_MAT[0][0] = sc;
        sceVu0MulMatrix(m0, parent->slots[chr->w1AC].u90, SPAD_MAT);
        v80 = *(Vec4CE *)chr->v1B0;
        p = chr->p1A8->param;
        v80.v.x *= p->f30;
        v80.v.y *= p->f30;
        v80.v.z *= p->f30;
        sceVu0ApplyMatrix(&v80, m0, &v80);
        m0[3][0] = v80.v.x;
        m0[3][1] = v80.v.y;
        m0[3][2] = v80.v.z;
        sceVu0MulMatrix(slot->matrix10, chr->p1A8->rootBone.matrix10, m0);
    } else if (chr->orgMatrix != 0) {
        sceVu0CopyMatrix(slot->matrix10, chr->orgMatrix);
    } else {
        register float ry __asm__("$f20");
        float ry2;
        float pi;
        register float f0 __asm__("$f0");

        sceVu0UnitMatrix(SPAD_MAT);
        {
            float f30 = chr->param->f30;
            one = chr->param->f38;
            one = f30 / one * GP_FLOAT(0x7EC8, 0.01f);
        }
        SPAD_MAT[0][0] = chr->f60 * one;
        SPAD_MAT[1][1] = chr->f64 * one;
        SPAD_MAT[2][2] = chr->f68 * one;
        if (chr->f16C != 0.0f) {
            chr->f168 = Sg_AngleApproach(chr->f168, chr->f16C, chr->f170);
            sceVu0RotMatrixX(SPAD_MAT, SPAD_MAT, chr->f168);
        }
        {
            register float c7ec4 __asm__("$f1") = GP_FLOAT(0x7EC4, 1.570796f);
            f0 = chr->f164;
            ry = -f0 - c7ec4;
        }
        ry2 = ry;
        if (!(ry < GP_FLOAT(0x7EC0, 62.83184f) && ry > GP_FLOAT(0x7EBC, -62.83184f))) {
            func_002F0008(g_SgStringWorkBuf, g_ChrRadianErrorFmt, func_002ED038(ry));
        }
        pi = GP_FLOAT_VOLATILE(0x7EB8, 3.141592f); /* DEBT(FAKE): gp-relative constant read; volatile keeps the load in place */
        if (ry2 > pi) {
            do {
                ry -= GP_FLOAT_VOLATILE(0x7EB4, 6.283184f); /* DEBT(FAKE): gp-relative constant read; volatile keeps the load in place */
            } while (ry > pi);
        }
        f0 = GP_FLOAT_VOLATILE(0x7EB0, -3.141592f); /* DEBT(FAKE): gp-relative constant read; volatile keeps the load in place */
        while (ry < f0) {
            ry += GP_FLOAT(0x7EAC, 6.283184f);
        }
        sceVu0RotMatrixY(SPAD_MAT, SPAD_MAT, ry);
        SPAD_MAT[3][0] = chr->position.value.x + chr->f70;
        SPAD_MAT[3][1] = chr->position.value.y + chr->f74;
        SPAD_MAT[3][2] = chr->position.value.z + chr->f78;
        sceVu0CopyMatrix(slot->matrix10, SPAD_MAT);
    }
    sceVu0UnitMatrix(m40);
    {
        float f114 = chr->f114;
        float f3C = chr->param->f3C;
        m40[0][0] = f3C / (chr->f60 * f114);
        m40[1][1] = f3C / (chr->f64 * f114);
        m40[2][2] = f3C / (chr->f68 * f114);
    }
    sceVu0MulMatrix(slot->matrix50, slot->matrix10, m40);
    slot = chr->slots;
    for (i = 0; i < chr->hdr->h0A; i++, slot++) {
        if (slot->wD0 != 0) {
            sceVu0CopyMatrix(slot->u90, slot->wD0);
            slot->wD0 = 0;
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
            sceVu0MulMatrix(slot->u90, slot->parent->u90, SPAD_MAT);
            if (slot->wD4 != 0) {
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

s32 Ch_ElemGetAttr(Chr *chr, s32 key, s32 *out, void *vec)
{
    Vec4 *d = (Vec4 *)vec;
    ChrParam *p;
    ParamTbl *t;
    ParamEntry *e;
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
                    float c;
                    float s;

                    MIPS_LWC1_GP(c, 0x7EA8, 10000.0f);
                    s = c / p->f30 / p->f30 * p->f38;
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
    return chr->optPositions[i].value.w != 0;
}

void Ch_OptposGet(Chr *a, int i, void *b)
{
    Chr *chr = a;
    ChrVector *dst = b;

    if (chr->optPositions[i].value.w == 0.0f) {
        if (chr->optPositions[0].value.w == 0.0f) {
            dst->value.x = chr->rootBone.matrix10[3][0];
            dst->value.y = chr->rootBone.matrix10[3][1];
            dst->value.z = chr->rootBone.matrix10[3][2];
            dst->value.w = 1.0f;
        } else {
            dst->packed = chr->optPositions[0].packed;
        }
    } else {
        dst->packed = chr->optPositions[i].packed;
    }
}

void Ch_OptposGetCameraRef(Chr *chr, V128 *dst)
{
    *dst = chr->v6C0.packed;
}

void Ch_OptposGetBase(Chr *a, void *b)
{
    Ch_OptposGet(a, 0, b);
}

s32 Ch_OptposGetElement(Chr *a, s32 b, Vec4 *offset)
{
    s32 out;

    Ch_ElemGetAttr(a, b, &out, offset);
    return out;
}

void Ch_OptposGetMatrix(Chr *a, s32 b, sptr c, void *d)
{
    s32 out;

    Ch_ElemGetAttr(a, b, &out, (void *)c);
    Ch_ElemGetMatrix(a, out, d);
}

void Ch_OptposGetBottom(Chr *chr, V128 *dst)
{
    *dst = chr->v6A0.packed;
}

void Ch_OptposGetTop(Chr *chr, V128 *dst)
{
    *dst = chr->v6B0.packed;
}

void sceVu0ApplyMatrix(void *dst, void *m, void *v);

void Ch_OptposCalc(Chr *chr)
{
    ChrParam *p = chr->param;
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
        chr->optPositions[i].value.w = 0.0f;
    }
    t = p->tbl6C;
    if (t == 0) {
        return;
    }
    s = GP_FLOAT(0x7EA4, 10000.0f) / p->f30 / p->f30 * p->f38;
    n = t->entries[2].count;
    e = DISC_PTR(ParamEntry, t->entries[2].address);
    for (i = 0; i < n; i++, e++) {
        s32 idx = e->key & 0x3FFF;

        sceVu0MulMatrix(m, chr->rootBone.matrix10, chr->slots[e->val].u90);
        switch ((s16)e->key & 0xC000) {
        case 0:
        case 0x8000:
            chr->optPositions[idx].value.x = m[3][0];
            chr->optPositions[idx].value.y = m[3][1];
            chr->optPositions[idx].value.z = m[3][2];
            break;
        case 0x4000:
            v1.value.x = e->offset[0] * s;
            v1.value.y = e->offset[1] * s;
            v1.value.z = e->offset[2] * s;
            v1.value.w = 1.0f;
            sceVu0ApplyMatrix(&chr->optPositions[idx], m, &v1);
            break;
        }
        chr->optPositions[idx].value.w = 1.0f;
    }
    Ch_OptposGet(chr, 0, &v2);
    chr->v6C0 = v2;
    chr->v6C0.value.y -= chr->f500;
    Ch_OptposGet(chr, 7, &v2);
    Ch_OptposGet(chr, 8, &v3);
    v2.value.x = (v2.value.x + v3.value.x) * 0.5f;
    v2.value.z = (v2.value.z + v3.value.z) * 0.5f;
    v2.value.y = (v2.value.y > v3.value.y) ? v2.value.y : v3.value.y;
    Ch_OptposGet(chr, 1, &v3);
    chr->previous6A0 = chr->v6A0;
    v2.value.x = v3.value.x = (v3.value.x + v2.value.x) * 0.5f;
    v2.value.z = v3.value.z = (v3.value.z + v2.value.z) * 0.5f;
    chr->v6A0 = v2;
    chr->v6B0 = v3;
    dy1 = chr->v6B0.value.y - chr->v6A0.value.y;
    if (dy1 < 0.0f) {
        dy1 = -dy1;
    }
    chr->optHeight = dy1;
    dy2 = chr->position.value.y - chr->v6A0.value.y;
    if (dy2 < 0.0f) {
        dy2 = -dy2;
    }
    v2.value.y -= dy1 * GP_FLOAT(0x7EA0, 0.8f);
    chr->f520 = dy2;
    chr->v6D0 = v2;
}

void Ch_ElemSetReplaceMatrix(Chr *chr, s32 i, void *v)
{
    chr->slots[i].wD0 = v;
}

void Ch_ElemSetQuatMatrix(Chr *chr, s32 i, float f, void *v)
{
    /* DEBT(ORDER): sw before swc1 in source, scheduler swaps them */
    chr->slots[i].wD4 = v;
    chr->slots[i].fE8 = f;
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

void Ch_IdEnableShade(Chr *chr, s32 v)
{
    FLAGS_SET(chr, 18, v);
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
    if (!FLAGS_BIT(chr, 18)) {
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

void Ch_SetDumpMotEv(s8 v)
{
    g_ChrDumpMotEv = v;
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
    cur = chr->w750 >> 8;
    prev = chr->previousEventFrame;
    if (prev < cur) {
        for (i = 0, ev = chr->events; i < chr->eventCount; i++) {
            s32 step;
            if (prev < ev->endFrame && cur >= ev->startFrame) {
                switch (ev->kind) {
                case 5:
                    MsEffectSignal(chr->w198, ev->value, 0);
                    break;
                case 1:
                    Ch_Sound(chr, ev->value);
                    break;
                case 3:
                    if (chr->textureAnim != 0) {
                        tex_anim_no_set(chr->textureAnimSlot, (u16)ev->value >> 8, (u16)ev->value & 0xFF);
                    }
                    break;
                case 2:
                    if (chr->eventCallback != 0) {
                        chr->eventCallback(chr->eventContext, ev->value);
                    }
                    break;
                }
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
            p->flags.raw &= ~(1L << 24);
            p->flags.raw &= ~(1L << 25);
            p->flags.raw &= ~(1L << 26);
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
        if (chrblk[i].w0 != -1 && chrblk[i].tbl6C == b) {
            blk = &chrblk[i];
        }
    }
    if (blk != 0) {
        Ch_CbArcMapping(blk, a);
        diff = (uptr)a - (uptr)b;
        for (chr = g_ChrPool; chr != g_ChrPool + g_ChrPoolCount; chr++) {
            if (chr->active && chr->param == blk) {
                Ch_CbMapping(chr, blk);
                ((s32 (*)(Chr *))Ch_TextureReMapping)(chr);
                if (chr->textureAnim != 0) {
                    chr_texanim_memory_move(chr->param->sub14, chr->textureAnimSlot);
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
        if (p->active && !FLAGS_BIT(p, 23) && p != chr && p->p1A8 == chr) {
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

int Sg_MemGetSize(u8 *p);
extern char g_ChrBlkSrcFileName[];

void MoveChrBlk_(void)
{
    s32 i;

    for (i = 0; i < 40; i++) {
        if (chrblk[i].w0 != -1) {
            ParamTbl *old = chrblk[i].tbl6C;
            s32 size = Sg_MemGetSize((u8 *)old);
            ParamTbl *mem;

            Sg_MemSetAlign(0x80);
            mem = user_malloc(size, 6, g_ChrBlkSrcFileName, 0x4B8);
            func_002EEF1C(mem, old, size);
            user_free(old, 6);
            Ch_MoveChrBlk(mem, old);
        }
    }
}

void Ch_GetVel(Chr *chr, float *out)
{
    out[0] = chr->previousPosition.value.x - chr->position.value.x;
    out[1] = chr->previousPosition.value.y - chr->position.value.y;
    out[2] = chr->previousPosition.value.z - chr->position.value.z;
}

void Ch_GetVel2(Chr *chr, float *out)
{
    out[0] = chr->lastDrawPosition.value.x - chr->position.value.x;
    out[1] = chr->lastDrawPosition.value.y - chr->position.value.y;
    out[2] = chr->lastDrawPosition.value.z - chr->position.value.z;
}

void Ch_MoveMotion(Chr *chr);
void Ch_AutoMotion(Chr *chr);
float func_002E8648(float);
float func_002E89C0(float);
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
        p->b18C &= 0x13;
        if (p->b18C != 0 && p->b18D == 0) {
            continue;
        }
        if (!FLAGS_BIT(p, 6)) {
            switch (p->b192) {
            case 0:
                Ch_MoveMotion(p);
                break;
            case 2:
                Ch_AutoMotion(p);
                break;
            }
        }
        {
            s32 gt = (p->f160 > p->f17C);
            FLAGS_SET(p, 17, gt);
        }
        if (p->f160 != 0.0f) {
            float spd;

            tmp = p->f174;
            if (Sg_GetKeepFps() == 2 && FLAGS_BIT(p, 20)) {
                spd = p->f160 * GP_FLOAT(0x7E9C, 0.05f) * g_SgFrameStepScale;
            } else {
                spd = p->f160 * GP_FLOAT(0x7E98, 0.05f);
            }
            p->displacement[0] = func_002E8648(tmp) * spd;
            p->displacement[2] = func_002E89C0(tmp) * spd;
            p->flags.raw |= (1ULL << 25);
        } else {
            *(volatile float *)&p->displacement[2] = 0.0f;
            *(volatile float *)&p->displacement[0] = 0.0f;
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
        if (p->b18C != 0 && p->b18D == 0) {
            continue;
        }
        {
            s32 sub = (g_SgWaterSurfaceY < p->position.value.y - 8.5f);
            register s64 flg __asm__("$4") = p->flags.raw; /* DEBT(REG): update the movement flag in a0 before the next character */
            flg = (flg & ~(1LL << 29)) | ((s64)sub << 29);
            p->flags.raw = flg;
        }
        switch (p->gravityMode) {
        case 0:
            p->f510 = 0.0f;
            if (!FLAGS_BIT(p, 7)) {
                if (p->f178 < p->position.value.y) {
                    p->position.value.y = p->f178;
                }
            }
            break;
        case 1:
            p->f510 = 0.0f;
            p->position.value.y = p->f178;
            break;
        case 2: {
            float damp;
            float target;
            float g = GP_FLOAT_VOLATILE(0x7E94, 0.32688832f); /* DEBT(FAKE): gp-relative constant read; volatile keeps the load in place */

            tmp = 0.0f;
            if (g_SgWaterSurfaceY < p->position.value.y - 8.5f) {
                tmp = 1.0f;
            } else if (g_SgWaterSurfaceY < p->position.value.y) {
                tmp = (p->position.value.y - g_SgWaterSurfaceY) / 8.5f;
            }
            if (tmp != 0.0f) {
                damp = 0.5f;
                p->f510 -= g * 0.5f;
                if (p->position.value.y < g_SgWaterLimitY) {
                    p->position.value.y += (g_SgWaterLimitY - p->position.value.y) / 10.0f;
                    if (p->f510 < 0.0f) {
                        p->f510 = 0.0f;
                    }
                }
            } else {
                damp = 1.0f;
                p->f510 += g;
            }
            if (p->f510 < tmp * -2.0f) {
                p->f510 = tmp * -2.0f;
            }
            target = (p->f520 < p->f4F0) ? p->f4F0 : p->f520;
            p->f508 += (target - p->f508) / 30.0f;
            if (p->f178 < p->position.value.y + p->f510 + p->f508) {
                p->f510 = 0.0f;
                p->position.value.y = p->f178 - p->f508;
            }
            p->position.value.y += p->f510 * damp;
            break;
        }
        }
    }
    t0 = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT (HW MMIO) */
    for (p = g_ChrPool; p != (g_ChrPool + g_ChrPoolCount); p++) {
        if (!p->active) {
            continue;
        }
        if (p->b18C != 0 && p->b18D == 0) {
            continue;
        }
        p->flags.raw |= (1ULL << 24);
        Ch_Anim(p, FLAGS_BIT(p, 24));
        {
            s32 i;
            for (i = 0; i < CHR_TWEEN_COUNT; i++) {
                FloatTween_Step(&p->tweens[i]);
            }
        }
    }
    g_ChrFuka[1] = *(volatile u32 *)0x10000000 - t0; /* volatile: EE T0_COUNT (HW MMIO) */
}

void func_00109B80(void) {
}

void Ch_MouthSetAutoTalk(Chr *chr, int v)
{
    chr->b4E0 = v;
}

s8 Ch_MouthGetAutoTalk(Chr *chr)
{
    return chr->b4E0;
}

void Ch_GuiSetMouthTh(s32 v)
{
    if (v < 0) {
        v = 0;
    }
    if (v > 200) {
        v = 200;
    }
    g_ChrMouthTh = v;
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
    s8 b00;
    u8 pad01[3];
    float f04;
    s16 h08;
    s16 h0A;
    u8 pad0C;
    u8 b0D;
    u8 pad0E;
    u8 b0F;
} MouthWork;

void Ch_MouthInit(Chr *chr) {
    ((MouthWork *)&chr->b4E0)->f04 = GP_FLOAT(0x7E90, 1234.0f);
}

extern u8 g_ChrMouthTalkTable[];

void Ch_Mouth(Chr *chr)
{
    register float prod __asm__("$f0");
    float a;
    MouthWork *m = (MouthWork *)&chr->b4E0;
    s32 elem_idx;

    switch (g_ChrGuiTalkA) {
    case 1:
    case 3:
        break;
    case 2:
        goto close_mouth; /* DEBT(GOTO): preserve ee-gcc CFG */
    default:
        if (m->b00 == 0) {
            goto close_mouth; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    }

    if (m->b0D == 0) {
        m->h0A = func_002EFD78() >> 5;
        if (m->h0A < 0) {
            m->h0A = -m->h0A;
        }
        m->h0A = (m->h0A % 100) - 30;
        if (m->h0A < 0) {
            m->h0A = 0;
        }
        goto pick_rand; /* DEBT(GOTO): preserve ee-gcc CFG */
    close_mouth:
        if (m->h08 == m->h0A && m->h08 == 0) {
            return;
        }
        m->h0A = 0;
    pick_rand:
        m->b0D = ((func_002EFD78() >> 5) & 3) + 1;
        {
            register u32 r __asm__("$4") = (u8)(func_002EFD78() >> 5);
            m->b0F = (r % 20) + 1;
        }
    }

    if (g_ChrGuiTalkA == 1) {
        m->h0A = g_ChrMouthTalkTable[g_ChrGuiTalkB];
    }
    m->b0D--;

    if (m->h08 != m->h0A) {
        if (m->h08 > m->h0A) {
            m->h08 -= m->b0F;
            if (m->h08 < m->h0A) {
                m->h08 = m->h0A;
            }
        } else {
            m->h08 += m->b0F;
            if (m->h08 > m->h0A) {
                m->h08 = m->h0A;
            }
        }
    }

    elem_idx = Ch_OptposGetElement(chr, 0xD, 0);
    if (elem_idx != 0) {
        float pi;
        float ang2;
        ChrSlot *elem = &chr->slots[elem_idx];
        ChrParam *info = chr->param;
        register float f44 __asm__("$f4");
        float f48;
        float neg_pi;
        float ang;

        {
            register float deg __asm__("$f2");
            deg = (float)m->h08;
            deg /= 10.0f;
            if ((s8)info->b43 != 0) {
                deg = -deg;
            }
            pi = GP_FLOAT(0x7E8C, 3.141592f);
            prod = deg * pi;
            a = prod / 180.0f;
            if (a > pi) {
                do {
                    a -= GP_FLOAT_VOLATILE(0x7E88, 6.283184f); /* DEBT(FAKE): gp-relative constant read; volatile keeps the load in place */
                } while (a > pi);
            }
            GP_BARRIER();
            neg_pi = GP_FLOAT(0x7E84, -3.141592f);
            if (a < neg_pi) {
                float two_pi = GP_FLOAT(0x7E80, 6.283184f);
                do {
                    a += two_pi;
                } while (a < neg_pi);
            }
            ang = a;
        }

        f44 = info->f44;
        ang2 = ang;
        elem->rotation[0] = f44;
        f48 = info->f48;
        elem->rotation[1] = f48;
        a = info->f4C;
        elem->rotation[2] = a;
        switch ((s8)info->b42) {
        case 0:
            {
                float tmp;
                prod = f44 + ang2;
                __asm__("");
                pi = GP_FLOAT(0x7E7C, 3.141592f);
                tmp = ang2;
                elem->rotation[0] = prod;
                if (tmp > pi) {
                    float two_pi = GP_FLOAT(0x7E78, 6.283184f);
                    do {
                        tmp -= two_pi;
                    } while (tmp > pi);
                }
                GP_BARRIER();
                neg_pi = GP_FLOAT(0x7E74, -3.141592f);
                if (tmp < neg_pi) {
                    float two_pi = GP_FLOAT(0x7E70, 6.283184f);
                    do {
                        tmp += two_pi;
                    } while (tmp < neg_pi);
                }
            }
            break;
        case 1:
            {
                float tmp;
                float sum;
                pi = GP_FLOAT(0x7E6C, 3.141592f);
                sum = f48 + ang2;
                tmp = ang2;
                elem->rotation[1] = sum;
                if (tmp > pi) {
                    float two_pi = GP_FLOAT(0x7E68, 6.283184f);
                    do {
                        tmp -= two_pi;
                    } while (tmp > pi);
                }
                GP_BARRIER();
                neg_pi = GP_FLOAT(0x7E64, -3.141592f);
                if (tmp < neg_pi) {
                    float two_pi = GP_FLOAT(0x7E60, 6.283184f);
                    do {
                        tmp += two_pi;
                    } while (tmp < neg_pi);
                }
            }
            break;
        case 2:
            {
                float sum = a + ang2;
                pi = GP_FLOAT(0x7E5C, 3.141592f);
                a = ang2;
                elem->rotation[2] = sum;
                if (a > pi) {
                    float two_pi = GP_FLOAT(0x7E58, 6.283184f);
                    do {
                        a -= two_pi;
                    } while (a > pi);
                }
                GP_BARRIER();
                neg_pi = GP_FLOAT(0x7E54, -3.141592f);
                if (a < neg_pi) {
                    float two_pi = GP_FLOAT(0x7E50, 6.283184f);
                    do {
                        a += two_pi;
                    } while (a < neg_pi);
                }
            }
            break;
        }
    }

    if (chr->textureAnim != 0) {
        if (m->h08 > g_ChrMouthTh) {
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
    float t = slot->fE8;
    float x, y, z;

    if (t != 0.0f) {
        x = slot->pos[0];
        y = slot->pos[1];
        z = slot->pos[2];
        if (t == 1.0f) {
            sceVu0CopyMatrix(slot->u90, slot->wD4);
        } else if (t != 0.0f) {
            Sg_MatrixToQuaternion((float (*)[4])slot->u90, q0);
            Sg_MatrixToQuaternion((float (*)[4])slot->wD4, q1);
            Sg_QuaternionSlerp(q0, q1, q1, slot->fE8);
            Sg_QuaternionToMatrix(q1, (float (*)[4])slot->u90);
        }
        slot->pos[0] = x;
        slot->pos[1] = y;
        slot->pos[2] = z;
    }
}
