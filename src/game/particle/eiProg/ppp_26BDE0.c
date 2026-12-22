/* tu_292 0x26bde0-0x26cce0: low; ~ppp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

#include "vu0.h"

extern float eff_sin_t[];

/* eff_sin_t: 4096-entry sine table indexed by a 16-bit angle (0x10000 = full turn) */
#define EFF_SIN(a) eff_sin_t[((u32)(a) >> 4) & 0xFFF]
#define EFF_COS(a) eff_sin_t[((u32)((a) + 0x4000) >> 4) & 0xFFF]

void pppGetRotMatrixX(void *dst, u32 rot) {
    float (*m)[4] = dst;
    float cosine;
    float sine;

    sine = EFF_SIN(rot);
    cosine = EFF_COS(rot);
    MMI_ZERO_MAT4(m);
    m[0][0] = 1.0f;
    m[1][1] = cosine;
    m[1][2] = sine;
    m[2][2] = cosine;
    m[3][3] = 1.0f;
    m[2][1] = -sine;
}

void pppGetRotMatrixY(void *dst, u32 rot) {
    float (*m)[4] = dst;
    float cosine;
    float sine = EFF_SIN(rot);

    cosine = EFF_COS(rot);
    MMI_ZERO_MAT4(m);
    m[0][0] = cosine;
    m[0][2] = -sine;
    m[1][1] = 1.0f;
    m[2][0] = sine;
    m[2][2] = cosine;
    m[3][3] = 1.0f;
}

void pppGetRotMatrixZ(void *dst, u32 rot) {
    float (*m)[4] = dst;
    float cosine;
    float sine;

    sine = EFF_SIN(rot);
    cosine = EFF_COS(rot);
    MMI_ZERO_MAT4(m);
    m[0][0] = cosine;
    m[0][1] = sine;
    m[2][2] = 1.0f;
    m[1][1] = cosine;
    m[3][3] = 1.0f;
    m[1][0] = -sine;
}

/* Each composite rotation builds the axes in reverse application order. */
typedef struct RotationMatrices {
    Vec4 first[4];
    Vec4 second[4];
    Vec4 combined[4];
    Vec4 third[4];
} RotationMatrices __attribute__((aligned(16)));

void pppGetRotMatrixXYZ(void *dst, s32 *angles)
{
    RotationMatrices m;

    pppGetRotMatrixZ(m.first, angles[2]);
    pppGetRotMatrixY(m.second, angles[1]);
    VU0_ABM_MUL_MATRIX(m.combined, m.first, m.second);
    pppGetRotMatrixX(m.third, angles[0]);
    VU0_ABM_MUL_MATRIX(dst, m.combined, m.third);
}

void pppGetRotMatrixXZY(void *dst, s32 *angles)
{
    RotationMatrices m;

    pppGetRotMatrixY(m.first, angles[1]);
    pppGetRotMatrixZ(m.second, angles[2]);
    VU0_ABM_MUL_MATRIX(m.combined, m.first, m.second);
    pppGetRotMatrixX(m.third, angles[0]);
    VU0_ABM_MUL_MATRIX(dst, m.combined, m.third);
}

void pppGetRotMatrixYZX(void *dst, s32 *angles)
{
    RotationMatrices m;

    pppGetRotMatrixX(m.first, angles[0]);
    pppGetRotMatrixZ(m.second, angles[2]);
    VU0_ABM_MUL_MATRIX(m.combined, m.first, m.second);
    pppGetRotMatrixY(m.third, angles[1]);
    VU0_ABM_MUL_MATRIX(dst, m.combined, m.third);
}

void pppGetRotMatrixYXZ(void *dst, s32 *angles)
{
    RotationMatrices m;

    pppGetRotMatrixZ(m.first, angles[2]);
    pppGetRotMatrixX(m.second, angles[0]);
    VU0_ABM_MUL_MATRIX(m.combined, m.first, m.second);
    pppGetRotMatrixY(m.third, angles[1]);
    VU0_ABM_MUL_MATRIX(dst, m.combined, m.third);
}

void pppGetRotMatrixZXY(void *dst, s32 *angles)
{
    RotationMatrices m;

    pppGetRotMatrixY(m.first, angles[1]);
    pppGetRotMatrixX(m.second, angles[0]);
    VU0_ABM_MUL_MATRIX(m.combined, m.first, m.second);
    pppGetRotMatrixZ(m.third, angles[2]);
    VU0_ABM_MUL_MATRIX(dst, m.combined, m.third);
}

void pppGetRotMatrixZYX(void *dst, s32 *angles)
{
    RotationMatrices m;

    pppGetRotMatrixX(m.first, angles[0]);
    pppGetRotMatrixY(m.second, angles[1]);
    VU0_ABM_MUL_MATRIX(m.combined, m.first, m.second);
    pppGetRotMatrixZ(m.third, angles[2]);
    VU0_ABM_MUL_MATRIX(dst, m.combined, m.third);
}

/* Script slots 0, 1 and 2 hold translation, Euler angles and scale. */
#define RESOLVE_TRANSFORM(o, slots, position, angles, scale) { \
    int scaleOffset = (slots)[2] + (int)sizeof(*(o)); \
    register int positionOffset __asm__("$16") = (slots)[0] + (int)sizeof(*(o)); \
    (angles) = (slots)[1] + (int)sizeof(*(o)); \
    (scale) = (Vec4 *)((char *)(o) + scaleOffset); \
    (position) = (ScriptTranslation *)((char *)(o) + positionOffset); \
    /* DEBT(ORDER): finish resolving the scale and position before the angle address. */ \
    __asm__("" : "+r"(angles) : "r"(scale), "r"(position)); \
}

#define SCALE_SCRIPT_BASIS(basis, scale) { \
    VU0_LQC2(9, 0x0, scale); \
    VU0_LQC2(10, 0x0, basis); \
    VU0_LQC2(11, 0x10, basis); \
    VU0_LQC2(12, 0x20, basis); \
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x"); \
    VU0_OP("vmuly.xyz $vf11, $vf11, $vf9y"); \
    VU0_OP("vmulz.xyz $vf12, $vf12, $vf9z"); \
    VU0_SQC2(10, 0x0, basis); \
    VU0_SQC2(11, 0x10, basis); \
    VU0_SQC2(12, 0x20, basis); \
}

static inline void applyScriptTransform(ScriptWork *o, T6_PrEnt *ctx, void (*rotate)(void *, s32 *))
{
    ScriptTranslation *position;
    Vec4 *scale;
    register Vec4 *basis __asm__("$19");
    int *slots;
    int angles;

    basis = o->m10;
    slots = PROPERTY_SLOTS(ctx);
    RESOLVE_TRANSFORM(o, slots, position, angles, scale);
    rotate(basis, (s32 *)((char *)o + angles));
    SCALE_SCRIPT_BASIS(basis, scale);
    {
        s64 xy = position->xy;
        float z = position->z;
        o->position.paired.xy = xy;
        o->position.paired.z = z;
    }
}

void pppMatrixXYZ(ScriptWork *o, PropertyEvent *event, T6_PrEnt *ctx)
{
    applyScriptTransform(o, ctx, pppGetRotMatrixXYZ);
}

void pppMatrixXZY(ScriptWork *o, PropertyEvent *event, T6_PrEnt *ctx)
{
    applyScriptTransform(o, ctx, pppGetRotMatrixXZY);
}

void pppMatrixYXZ(ScriptWork *o, PropertyEvent *event, T6_PrEnt *ctx)
{
    applyScriptTransform(o, ctx, pppGetRotMatrixYXZ);
}

void pppMatrixYZX(ScriptWork *o, PropertyEvent *event, T6_PrEnt *ctx)
{
    applyScriptTransform(o, ctx, pppGetRotMatrixYZX);
}

void pppMatrixZXY(ScriptWork *o, PropertyEvent *event, T6_PrEnt *ctx)
{
    applyScriptTransform(o, ctx, pppGetRotMatrixZXY);
}

void pppMatrixZYX(ScriptWork *o, PropertyEvent *event, T6_PrEnt *ctx)
{
    applyScriptTransform(o, ctx, pppGetRotMatrixZYX);
}

void pppMatrixFrontXYZ(ScriptWork *o, PropertyEvent *event, T6_PrEnt *ctx)
{
    ScriptTranslation local[4] __attribute__((aligned(16)));
    ScriptTranslation *position;
    Vec4 *scale;
    void *result;
    int *slots;
    void *view;
    void *translation;
    void *projection;
    int angles;

    slots = PROPERTY_SLOTS(ctx);
    RESOLVE_TRANSFORM(o, slots, position, angles, scale);
    pppGetRotMatrixXYZ(local, (s32 *)((char *)o + angles));
    SCALE_SCRIPT_BASIS(local, scale);
    {
        s64 xy = position->xy;
        float z = position->z;
        o->position.paired.xy = xy;
        view = g_pppWorldViewMatrix;
        translation = &local[3];
        local[3].z = z;
    }
    local[0].xy = position->xy;
    __asm__ volatile("lqc2     $vf27, 0x0(%0)\n"
                     "lqc2     $vf28, 0x0(%1)\n"
                     "lqc2     $vf29, 0x10(%1)\n"
                     "lqc2     $vf30, 0x20(%1)\n"
                     "lqc2     $vf31, 0x30(%1)\n"
                     "vmulax.xyzw ACC, $vf28, $vf27x\n"
                     "vmadday.xyzw ACC, $vf29, $vf27y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                     "vmaddw.xyzw $vf26, $vf31, $vf0w\n"
                     "sqc2     $vf26, 0x0(%0)"
                     :
                     : "r"(translation), "r"(view)
                     : "memory");
    result = o->m50;
    projection = g_pppScreenMatrix;
    VU0_ABM_MUL_MATRIX(result, projection, local);
}

void pppMatrixLoop(ScriptWork *o, PropertyEvent *event, T6_PrEnt *ctx)
{
    applyScriptTransform(o, ctx, pppGetRotMatrixXYZ);
}
