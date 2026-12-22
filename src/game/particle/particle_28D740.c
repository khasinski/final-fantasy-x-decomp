/* tu_311 0x28d740-0x28fdd8: low; unk_28D740 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "particle_trail.h"

void pppKeTkFadeCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 0);

    w->value = 0.0f;
    w->velocity = 0.0f;
    w->acceleration = 0.0f;
}

void pppKeDMatDraw(ScriptWork *base, PropertyEvent *msg, T6_PrEnt *ctx)
{
    ParticleModelMatrix *dst = SLOT_WORK(ParticleModelMatrix, base, ctx, 1);

    sceVu0MulMatrix(base->m50, g_pppWorldViewMatrix, base->m10);
    sceVu0CopyMatrix(dst, base->m50);
    sceVu0MulMatrix(base->m50, g_pppScreenMatrix, base->m50);
}

void pppKeDMatFrDraw(ScriptWork *base, PropertyEvent *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleModelMatrix *dst = SLOT_WORK(ParticleModelMatrix, base, ctx, 1);

    sceVu0ScaleVector(base->m50[0], &base->m10[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(base->m50[1], &base->m10[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(base->m50[2], &base->m10[2], mgr->pose.scale[2]);
    sceVu0ApplyMatrix(base->m50[3], g_pppWorldViewMatrix, &base->position.vector);
    sceVu0CopyMatrix(dst, base->m50);
    sceVu0MulMatrix(base->m50, g_pppScreenMatrix, base->m50);
}

void pppKeMatPht(ScriptWork *base, PropertyEvent *msg, T6_PrEnt *ctx)
{
    Vec4 *pos = SLOT_WORK(Vec4, base, ctx, 0);
    s32 *rot = SLOT_WORK(s32, base, ctx, 1);
    Vec4 *scl = SLOT_WORK(Vec4, base, ctx, 2);
    ParticleModelMatrix *m = SLOT_WORK(ParticleModelMatrix, base, ctx, 3);
    Vec4 *r1;
    Vec4 *r2;

    pppGetRotMatrixZYX(m, rot);
    VU0_SCALE_XYZ_BITS_INPLACE(m, scl->x);
    r1 = &m->basis[1];
    VU0_SCALE_XYZ_BITS_INPLACE(r1, scl->y);
    r2 = &m->basis[2];
    VU0_SCALE_XYZ_BITS_INPLACE(r2, scl->z);
    m->x = pos->x;
    m->y = pos->y;
    m->z = pos->z;
    sceVu0UnitMatrix(base->m10);
    base->m10[0].x = scl->x;
    base->m10[1].y = scl->y;
    base->m10[2].z = scl->z;
    sceVu0CopyVector(&base->position.vector, &m->x);
}

void pppKeDMatPhtDraw(ScriptWork *base, PropertyEvent *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;

    sceVu0MulMatrix(SLOT_WORK(ParticleModelMatrix, base, ctx, 1), g_pppWorldViewMatrix, SLOT_WORK(ParticleModelMatrix, base, ctx, 0));
    sceVu0ScaleVector(base->m50[0], &base->m10[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(base->m50[1], &base->m10[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(base->m50[2], &base->m10[2], mgr->pose.scale[2]);
    sceVu0ApplyMatrix(base->m50[3], g_pppWorldViewMatrix, &base->position.vector);
    sceVu0MulMatrix(base->m50, g_pppScreenMatrix, base->m50);
}

void pppKeDMatPhtFrDraw(ScriptWork *base, PropertyEvent *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    T6_Row *dst = SLOT_WORK(T6_Row, base, ctx, 1);
    T6_Row *src = SLOT_WORK(T6_Row, base, ctx, 0);

    sceVu0ScaleVector(dst[0], src[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(dst[1], src[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(dst[2], src[2], mgr->pose.scale[2]);
    sceVu0ApplyMatrix(dst[3], g_pppWorldViewMatrix, src[3]);
    sceVu0ScaleVector(base->m50[0], &base->m10[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(base->m50[1], &base->m10[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(base->m50[2], &base->m10[2], mgr->pose.scale[2]);
    sceVu0ApplyMatrix(base->m50[3], g_pppWorldViewMatrix, &base->position.vector);
    sceVu0MulMatrix(base->m50, g_pppScreenMatrix, base->m50);
}


#define PARTICLE_MODEL_FLAGS(result, options, model) { \
    result = 0; \
    if ((options) & 2) { \
        result = 4; \
        if (!((model)->flag & 1)) { \
            result = 0xC; \
        } \
    } else { \
        if ((options) & 1) { \
            result = 0x80; \
        } \
        if (!((model)->flag & 1)) { \
            result |= 8; \
        } \
    } \
    if (!((model)->flag & 2)) { \
        result |= 0x10; \
    } \
}

void pppDrawMdl2Draw(ScriptWork *base, ParticleModelKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    OmdH *mdl;

    if (param->resIdx == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->resIdx)->shape);
    draw.flags = 0;
    if (param->options.flags & 2) {
        draw.flags = 4;
        if (!(mdl->flag & 1)) {
            draw.flags = 0xC;
        }
    } else {
        if (param->options.flags & 1) {
            draw.flags = 0x80;
        }
        if (!(mdl->flag & 1)) {
            draw.flags |= 8;
        }
    }
    if (param->options.flags == 4) {
        draw.flags = 8;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.matrix = draw.secondMatrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawMdlSemi2Draw(ScriptWork *base, ParticleDrawIdKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    s16 *colSrc;
    OmdH *mdl;

    if (param->resIdx == 0xFFFF) {
        return;
    }
    colSrc = SLOT_WORK(s16, base, ctx, 0);
    draw.color.channel[3] = (colSrc[3] * ppvMng->scale[3]) >> 19;
    MMI_MUL_COLOR(draw.color.channel, colSrc, ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->resIdx)->shape);
    PARTICLE_MODEL_FLAGS(draw.flags, param->options.flags, mdl);
    draw.x0A = 0;
    draw.drawId = param->drawId;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.matrix = draw.secondMatrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawMdlTs2Con(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);

    PARTICLE_RESET_UV(w);
}

void pppDrawMdlTs2Draw(ScriptWork *base, const ParticleUvKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    ParticleUvMotion *work = SLOT_WORK(ParticleUvMotion, base, ctx, 2);
    OmdH *mdl;

    if (g_pppUpdatePaused == 0) {
        PARTICLE_STEP_MODEL_UV(work, &param->motion, base);
    }
    if (param->motion.resIdx == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->motion.resIdx)->shape);
    PARTICLE_MODEL_FLAGS(draw.flags, param->options.flags, mdl);
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.uv.offset.u = (s32)(work->u * 65536.0f);
    draw.uv.offset.v = (s32)(work->v * 65536.0f);
    draw.workBuffer = g_SgPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.x40 = 0;
    draw.matrix = draw.secondMatrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

#define VU0_MUL_MAT4(m_ptr, src_m, dst_m) do { \
        VU0_LQC2(28, 0, (m_ptr)); \
        VU0_LQC2(29, 0x10, (m_ptr)); \
        VU0_LQC2(30, 0x20, (m_ptr)); \
        VU0_LQC2(31, 0x30, (m_ptr)); \
        VU0_LQC2(24, 0, (src_m)); \
        VU0_LQC2(25, 0x10, (src_m)); \
        VU0_LQC2(26, 0x20, (src_m)); \
        VU0_LQC2(27, 0x30, (src_m)); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z"); \
        VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w"); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z"); \
        VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w"); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z"); \
        VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w"); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z"); \
        VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w"); \
        VU0_SQC2(24, 0, (dst_m)); \
        VU0_SQC2(25, 0x10, (dst_m)); \
        VU0_SQC2(26, 0x20, (dst_m)); \
        VU0_SQC2(27, 0x30, (dst_m)); \
    } while (0)

void pppKeZCrctDraw(u8 *base, u8 *param, T6_PrEnt *ctx)
{
    Vec4 mat[4];
    register s32 slot0 __asm__("$2") = PROPERTY_SLOTS(ctx)[0]; /* DEBT(REG): form the work address from v0 before the VU0 transform */
    u8 *p20 = param + 0x20;
    u8 *mng = (u8 *)ppvMng;
    u8 *b10;
    register u8 *dst __asm__("$9") = base + (slot0 + 0xA0);

    b10 = base + 0x10;
    __asm__ volatile("lqc2     $vf9, 0(%0)\n"
                     "lqc2     $vf10, 0(%1)\n"
                     "lqc2     $vf11, 0x10(%1)\n"
                     "lqc2     $vf12, 0x20(%1)\n"
                     "vmulx.xyz $vf10, $vf10, $vf9x\n"
                     "vmuly.xyz $vf11, $vf11, $vf9y\n"
                     "vmulz.xyz $vf12, $vf12, $vf9z\n"
                     "sqc2     $vf10, 0(%2)\n"
                     "sqc2     $vf11, 0x10(%2)\n"
                     "sqc2     $vf12, 0x20(%2)"
                     :
                     : "r"(p20), "r"(b10), "r"(mat)
                     : "memory");
    *(u_long128 *)&mat[3] = *(u_long128 *)(base + 0x40);

    switch (*(u8 *)(param + 0x30)) {
    case 0:
        {
            Vec4 *m3 = &mat[3];
            __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                             "lqc2     $vf11, 0(%1)\n"
                             "vadd.xyzw $vf10, $vf10, $vf11\n"
                             "sqc2     $vf10, 0(%0)"
                             :
                             : "r"(m3), "r"((param + 0x10))
                             : "memory");
            VU0_MUL_MAT4(g_pppWorldViewMatrix, mat, mat);
        }
        break;
    case 1:
        {
            u8 *p10;
            Vec4 *m3;
            VU0_MUL_MAT4(g_pppWorldViewMatrix, mat, mat);
            p10 = param + 0x10;
            m3 = &mat[3];
            __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                             "lqc2     $vf11, 0(%1)\n"
                             "vadd.xyzw $vf10, $vf10, $vf11\n"
                             "sqc2     $vf10, 0(%0)"
                             :
                             : "r"(m3), "r"(p10)
                             : "memory");
        }
        break;
    case 2:
        {
            u8 *p10;
            Vec4 *m3;
            VU0_MUL_MAT4(g_pppWorldMatrix, mat, mat);
            p10 = 0x10 + param;
            m3 = &mat[3];
            __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                             "lqc2     $vf11, 0(%1)\n"
                             "lqc2     $vf12, 0(%1)\n"
                             "vmul.xyz $vf10, $vf10, $vf11\n"
                             "vadd.xyz $vf12, $vf12, $vf10\n"
                             "sqc2     $vf12, 0(%2)"
                             :
                             : "r"(p10), "r"((mng + 0x60)), "r"(m3)
                             : "memory");
            VU0_MUL_MAT4(g_pppCameraMatrix, mat, mat);
        }
        break;
    }

    VU0_MUL_MAT4(g_pppScreenMatrix, mat, dst);
}

void pppKeZCrctShpDraw(u8 *base, u8 *param, T6_PrEnt *ctx)
{
    Vec4 mat[4];
    Vec4 v;
    s32 slot0 = PROPERTY_SLOTS(ctx)[0];
    u8 *b10 = base + 0x10;
    u8 *mng60 = (u8 *)ppvMng + 0x60;
    u8 *dst = base + (slot0 + 0xA0);
    Vec4 *vp;
    u8 *b40;
    u8 *p20;
    u8 *p10;
    Vec4 *m3;
    void *m;

    __asm__ volatile("lqc2     $vf9, 0(%0)\n"
                     "lqc2     $vf10, 0(%1)\n"
                     "lqc2     $vf11, 0x10(%1)\n"
                     "lqc2     $vf12, 0x20(%1)\n"
                     "vmulx.xyz $vf10, $vf10, $vf9x\n"
                     "vmuly.xyz $vf11, $vf11, $vf9y\n"
                     "vmulz.xyz $vf12, $vf12, $vf9z\n"
                     "sqc2     $vf10, 0(%2)\n"
                     "sqc2     $vf11, 0x10(%2)\n"
                     "sqc2     $vf12, 0x20(%2)"
                     :
                     : "r"(mng60), "r"(b10), "r"(mat)
                     : "memory");

    vp = &v;
    p20 = param + 0x20;
    b40 = base + 0x40;
    __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                     "lqc2     $vf11, 0(%1)\n"
                     "vmul.xyz $vf10, $vf10, $vf11\n"
                     "sqc2     $vf10, 0(%2)"
                     :
                     : "r"(b40), "r"(p20), "r"(vp)
                     : "memory");

    switch (*(u8 *)(param + 0x30)) {
    case 0:
        {
            void *m0;
            Vec4 *m30;
            p10 = param + 0x10;
            __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                             "lqc2     $vf11, 0(%1)\n"
                             "vadd.xyzw $vf10, $vf10, $vf11\n"
                             "sqc2     $vf10, 0(%0)"
                             :
                             : "r"(vp), "r"(p10)
                             : "memory");

            m0 = g_pppWorldViewMatrix;
            m30 = &mat[3];
            __asm__ volatile("lqc2     $vf27, 0(%0)\n"
                             "lqc2     $vf28, 0(%1)\n"
                             "lqc2     $vf29, 0x10(%1)\n"
                             "lqc2     $vf30, 0x20(%1)\n"
                             "lqc2     $vf31, 0x30(%1)\n"
                             "vmulax.xyzw ACC, $vf28, $vf27x\n"
                             "vmadday.xyzw ACC, $vf29, $vf27y\n"
                             "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                             "vmaddw.xyzw $vf26, $vf31, $vf0w\n"
                             "sqc2     $vf26, 0(%2)"
                             :
                             : "r"(vp), "r"(m0), "r"(m30)
                             : "memory");
        }
        break;
    case 1:
        {
            register u8 *p10_1 __asm__("$4");
            m = g_pppWorldViewMatrix;
            m3 = &mat[3];
            __asm__ volatile("lqc2     $vf27, 0(%0)\n"
                             "lqc2     $vf28, 0(%1)\n"
                             "lqc2     $vf29, 0x10(%1)\n"
                             "lqc2     $vf30, 0x20(%1)\n"
                             "lqc2     $vf31, 0x30(%1)\n"
                             "vmulax.xyzw ACC, $vf28, $vf27x\n"
                             "vmadday.xyzw ACC, $vf29, $vf27y\n"
                             "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                             "vmaddw.xyzw $vf26, $vf31, $vf0w\n"
                             "sqc2     $vf26, 0(%2)"
                             :
                             : "r"(vp), "r"(m), "r"(m3)
                             : "memory");

            p10_1 = param + 0x10;
            __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                             "lqc2     $vf11, 0(%1)\n"
                             "vadd.xyzw $vf10, $vf10, $vf11\n"
                             "sqc2     $vf10, 0(%0)"
                             :
                             : "r"(m3), "r"(p10_1)
                             : "memory");
        }
        break;
    case 2:
        {
            Vec4 *m3_2;
            register u8 *p10_2 __asm__("$3");
            m = g_pppWorldMatrix;
            m3_2 = &mat[3];
            __asm__ volatile("lqc2     $vf27, 0(%0)\n"
                             "lqc2     $vf28, 0(%1)\n"
                             "lqc2     $vf29, 0x10(%1)\n"
                             "lqc2     $vf30, 0x20(%1)\n"
                             "lqc2     $vf31, 0x30(%1)\n"
                             "vmulax.xyzw ACC, $vf28, $vf27x\n"
                             "vmadday.xyzw ACC, $vf29, $vf27y\n"
                             "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                             "vmaddw.xyzw $vf26, $vf31, $vf0w\n"
                             "sqc2     $vf26, 0(%2)"
                             :
                             : "r"(vp), "r"(m), "r"(m3_2)
                             : "memory");

            p10_2 = param + 0x10;
            __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                             "lqc2     $vf11, 0(%1)\n"
                             "lqc2     $vf12, 0(%1)\n"
                             "vmul.xyz $vf10, $vf10, $vf11\n"
                             "vadd.xyz $vf12, $vf12, $vf10\n"
                             "sqc2     $vf12, 0(%2)"
                             :
                             : "r"(p10_2), "r"(mng60), "r"(m3_2)
                             : "memory");
        }
        break;
    }

    __asm__ volatile("lqc2     $vf28, 0(%0)\n"
                     "lqc2     $vf29, 0x10(%0)\n"
                     "lqc2     $vf30, 0x20(%0)\n"
                     "lqc2     $vf31, 0x30(%0)\n"
                     "lqc2     $vf24, 0(%1)\n"
                     "lqc2     $vf25, 0x10(%1)\n"
                     "lqc2     $vf26, 0x20(%1)\n"
                     "lqc2     $vf27, 0x30(%1)\n"
                     "vmulax.xyzw ACC, $vf28, $vf24x\n"
                     "vmadday.xyzw ACC, $vf29, $vf24y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf24z\n"
                     "vmaddw.xyzw $vf24, $vf31, $vf24w\n"
                     "vmulax.xyzw ACC, $vf28, $vf25x\n"
                     "vmadday.xyzw ACC, $vf29, $vf25y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf25z\n"
                     "vmaddw.xyzw $vf25, $vf31, $vf25w\n"
                     "vmulax.xyzw ACC, $vf28, $vf26x\n"
                     "vmadday.xyzw ACC, $vf29, $vf26y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf26z\n"
                     "vmaddw.xyzw $vf26, $vf31, $vf26w\n"
                     "vmulax.xyzw ACC, $vf28, $vf27x\n"
                     "vmadday.xyzw ACC, $vf29, $vf27y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf27z\n"
                     "vmaddw.xyzw $vf27, $vf31, $vf27w\n"
                     "sqc2     $vf24, 0(%2)\n"
                     "sqc2     $vf25, 0x10(%2)\n"
                     "sqc2     $vf26, 0x20(%2)\n"
                     "sqc2     $vf27, 0x30(%2)"
                     :
                     : "r"(g_pppScreenMatrix), "r"(mat), "r"(dst)
                     : "memory");
}

void pppDrawMdl3Draw(ScriptWork *base, ParticleModelKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16];
    OmdH *mdl;

    if (param->resIdx == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->resIdx)->shape);
    draw.flags = 0;
    if (param->options.flags & 4) {
        draw.flags = 0xC;
        *(u8 *)&draw.drawId = 0x44;
    } else if (param->options.flags & 2) {
        draw.flags = 4;
        if (!(mdl->flag & 1)) {
            draw.flags = 0xC;
            *(u8 *)&draw.drawId = 0x44;
        } else {
            draw.drawId = omdDrawId(mdl);
        }
    } else {
        if (param->options.flags & 1) {
            draw.flags = 0x80;
        }
        if (!(mdl->flag & 1)) {
            draw.flags |= 8;
        }
        draw.drawId = omdDrawId(mdl);
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    if (param->options.enable200) {
        draw.flags |= 0x200;
    }
    if (param->options.enable100) {
        draw.flags |= 0x100;
    }
    if (param->options.useMatrix) {
        draw.flags |= 0x2000;
        draw.viewMatrix = mat;
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->m10);
    }
    if (param->options.useExtraWork) {
        draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 2);
    } else {
        draw.secondMatrix = 0;
    }
    draw.x0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    if (param->options.flags & 4) {
        op_md_draw_zbuf(mdl, &draw, 0, 0xFFFFFFFFU);
    } else {
        g_pppPacketPtr = op1_md_draw(mdl, &draw);
    }
}

void pppDrawMdlSemi3Draw(ScriptWork *base, ParticleDrawIdKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16];
    OmdH *mdl;

    if (param->resIdx == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->resIdx)->shape);
    PARTICLE_MODEL_FLAGS(draw.flags, param->options.flags, mdl);
    if (param->options.enable200) {
        draw.flags |= 0x200;
    }
    if (param->options.enable100) {
        draw.flags |= 0x100;
    }
    if (param->options.useMatrix) {
        draw.flags |= 0x2000;
        draw.viewMatrix = mat;
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->m10);
    }
    if (param->options.useExtraWork) {
        draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 2);
    } else {
        draw.secondMatrix = 0;
    }
    draw.x0A = 0;
    draw.drawId = param->drawId;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawMdlTs3Con(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);

    PARTICLE_RESET_UV(w);
}

void pppDrawMdlTs3Draw(ScriptWork *base, const ParticleUvKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16];
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);
    OmdH *mdl;

    if (g_pppUpdatePaused == 0) {
        PARTICLE_STEP_MODEL_UV(w, &param->motion, base);
    }
    if (param->motion.resIdx == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->motion.resIdx)->shape);
    PARTICLE_MODEL_FLAGS(draw.flags, param->options.flags, mdl);
    if (param->options.enable200) {
        draw.flags |= 0x200;
    }
    if (param->options.enable100) {
        draw.flags |= 0x100;
    }
    if (param->options.useMatrix) {
        draw.flags |= 0x2000;
        draw.viewMatrix = mat;
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->m10);
    }
    if (param->options.useExtraWork) {
        draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 3);
    } else {
        draw.secondMatrix = 0;
    }
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.offset.u = (s32)(w->u * 65536.0f);
    draw.uv.offset.v = (s32)(w->v * 65536.0f);
    draw.x40 = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

#undef PARTICLE_MODEL_FLAGS

void pppKeMdlTfd3Draw(ScriptWork *base, PppTexFadeParam *key, T6_PrEnt *ctx)
{
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 2);
    s32 id;

    if (g_pppUpdatePaused == 0) {
        float acceleration = w->acceleration;
        float velocity = w->velocity + acceleration;
        float value = w->value + velocity;
        w->velocity = velocity;
        w->value = value;
        if (base->frameTime == key->gradient.triggerTime) {
            w->value = value + key->gradient.delta.value;
            w->velocity = velocity + key->gradient.delta.velocity;
            w->acceleration = acceleration + key->gradient.delta.acceleration;
        }
    }
    id = key->gradient.resIdx;
    if (id != 0xFFFF) {
        s32 off = key->palette * 4;
        u32 tex = PARTICLE_RESOURCE(id)->tex0Hi;
        GsLoadImage *image = &((ParticleFadePacket *)g_pppPacketPtr)->image;
        ParticleFadePacket *packet;
        u32 *colors;

        sceGsSetDefLoadImage(image, ((tex >> 5) & 0x3FFF) + off, 4, (tex >> 19) & 0xF, 0, 0, 0x10, 0x10);
        packet = (ParticleFadePacket *)g_pppPacketPtr;
        colors = packet->colors;
        KeMdl_MkTkClut(key->gradient.startColor, key->gradient.endColor, colors, w->value);
        if (key->flags[0] & 2) {
            FlushCache(0);
            sceGsExecLoadImage(image, colors);
        } else {
            PARTICLE_SET_FADE_TAG(image);
            op_packet_add_wot((OpChain10 *)g_pppPacketPtr, PARTICLE_FADE_QWC, 0, 0);
            g_pppPacketPtr = (u8 *)(packet + 1);
        }
        KeMdl_Draw(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), off, 0, 0,
                      ((key->flags[0] | key->flags[3]) | (key->flags[2] | key->flags[1])) | key->flags[4],
                      SLOT_WORK(ParticleModelMatrix, base, ctx, 3), ppvMng->scale, ppvMng->specular);
    }
}

void pppKeMdlTfd3Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 2);

    w->value = 0.0f;
    w->velocity = 0.0f;
    w->acceleration = 0.0f;
}

void pppKeMdlTfdUv3Draw(ScriptWork *base, PppTexFadeUvParam *key, T6_PrEnt *ctx)
{
    ParticleFadeUvWork *w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);
    s32 id;

    if (g_pppUpdatePaused == 0) {
        float acceleration = w->fade.acceleration;
        float au = w->uv.au;
        float av = w->uv.av;
        float velocity = w->fade.velocity + acceleration;
        float vu = w->uv.vu + au;
        float vv = w->uv.vv + av;
        float value = w->fade.value + velocity;
        float u = w->uv.u + vu;
        float v = w->uv.v + vv;
        w->fade.velocity = velocity;
        w->fade.value = value;
        w->uv.vu = vu;
        w->uv.u = u;
        w->uv.vv = vv;
        w->uv.v = v;
        if (base->frameTime == key->gradient.triggerTime) {
            w->fade.value = value + key->gradient.delta.value;
            w->fade.velocity = velocity + key->gradient.delta.velocity;
            w->fade.acceleration = acceleration + key->gradient.delta.acceleration;
            w->uv.u = u + key->delta.u;
            w->uv.vu = vu + key->delta.vu;
            w->uv.au = au + key->delta.au;
            w->uv.v = v + key->delta.v;
            w->uv.vv = vv + key->delta.vv;
            w->uv.av = av + key->delta.av;
        }
    }
    id = key->gradient.resIdx;
    if (id != 0xFFFF) {
        s32 off = key->palette * 4;
        u32 tex = PARTICLE_RESOURCE(id)->tex0Hi;
        GsLoadImage *image = &((ParticleFadePacket *)g_pppPacketPtr)->image;
        ParticleFadePacket *packet;
        u32 *colors;
        sceGsSetDefLoadImage(image, ((tex >> 5) & 0x3FFF) + off, 4, (tex >> 19) & 0xF, 0, 0, 0x10, 0x10);
        PARTICLE_SET_FADE_TAG(image);
        packet = (ParticleFadePacket *)g_pppPacketPtr;
        colors = packet->colors;
        KeMdl_MkTkClut(key->gradient.startColor, key->gradient.endColor, colors, w->fade.value);
        if (key->flags[0] & 2) {
            FlushCache(0);
            sceGsExecLoadImage(image, colors);
        } else {
            PARTICLE_SET_FADE_TAG(image);
            op_packet_add_wot((OpChain10 *)g_pppPacketPtr, PARTICLE_FADE_QWC, 0, 0);
            g_pppPacketPtr = (u8 *)(packet + 1);
        }
        KeMdl_Draw(
            base,
            key->gradient.resIdx,
            SLOT_WORK(ParticleColor16, base, ctx, 0),
            off,
            (s32)w->uv.u,
            (s32)w->uv.v,
            ((key->flags[0] | key->flags[3]) | (key->flags[2] | key->flags[1])) | key->flags[4],
            SLOT_WORK(ParticleModelMatrix, base, ctx, 3),
            ppvMng->scale,
            ppvMng->specular);
    }
}

void pppKeMdlTfdUv3Con(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleFadeUvWork *w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);

    w->fade.value = w->fade.velocity = w->fade.acceleration =
        w->uv.u = w->uv.vu = w->uv.au = w->uv.v = w->uv.vv = w->uv.av = 0.0f;
}

void pppDrawShapeXCon(ScriptWork *base, T6_PrEnt *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h2 = 0;
    w->h0 = 0;
}


typedef struct {
    u16 time;
    u16 frame;
} Wk28F408;

typedef struct P28Node {
    struct P28Node *next;
    u8 pad4[8];
    s32 wC;
} P28Node;

typedef struct P28List {
    u8 pad0[4];
    P28Node *head;
    u8 pad8[4];
    u16 count;
} P28List;

typedef struct P28Arg1 {
    u8 pad0[0xC];
    int b0 : 1;
    u8 pad10[0x10];
    s32 ofs20;
} P28Arg1;

typedef struct P28Arg2 {
    u8 pad0[4];
    u16 step4;
    u8 pad6[6];
    s32 *info;
} P28Arg2;


void pppDrawShapeX(P28List *a0, P28Arg1 *a1, P28Arg2 *a2, s32 a3)
{
    ShapeDrawWork shapeWork;
    P28Node *node;
    s32 count;

    node = a0->head;
    switch (a1->b0) {
    case 0:
        count = a0->count;
        {
            u32 *colPtr = &shapeWork.draw.color.word;
            do {
                u8 **slot = (u8 **)((u8 *)node + a1->ofs20 + a3 * 4);
                u8 *p = *slot;
                u8 *next = p + a2->step4;
                s32 *info;
                Wk28F408 *w;
                u8 *colSrc;

                if (*(s32 *)next == node->wC) {
                    p = next;
                    *slot = p;
                }
                info = a2->info;
                w = (Wk28F408 *)((u8 *)node + (info[0] + 0xA0));
                colSrc = (u8 *)node + (info[1] + 0xA0);
                if (*(u32 *)(p + 4) != 0xFFFF) {
                    DISC_WORD(ShapeAnimation) *entry = g_PppCurrentHeapMgr->tbl + *(u32 *)(p + 4);
                    ShapeAnimation *hdr;
                    ShapeFrame *key;
                    s32 ofs;

                    shapeWork.draw.flags = 0x80;
                    if (p[0xC] != 0) {
                        shapeWork.draw.flags = 0x880;
                    }
                    if (p[0xD] != 0) {
                        shapeWork.draw.flags |= 0x400;
                    }
                    if (p[0xE] != 0) {
                        shapeWork.draw.secondMatrix = (u8 *)node + (info[3] + 0xA0);
                    } else {
                        shapeWork.draw.secondMatrix = 0;
                    }
                    shapeWork.draw.matrix = (u8 *)node + 0x50;
                    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
                    shapeWork.draw.field18 = 0;
                    MMI_MUL_COLOR(colPtr, colSrc, ppvMng->scale);
                    hdr = DISC_PTR(ShapeAnimation, *entry);
                    key = &hdr->frames[w->frame];
                    ofs = key->offset;
                    shapeWork.draw.packet = g_pppPacketPtr;
                    g_pppPacketPtr = op_shape_draw(shapePacketAt(hdr, ofs), &shapeWork.draw);
                    if (g_pppUpdatePaused == 0) {
                        w->time += *(u16 *)(p + 8);
                        if (w->time >= key->duration) {
                            u16 prev;
                            w->time -= key->duration;
                            prev = w->frame;
                            w->frame++;
                            if (w->frame >= hdr->packetCount) {
                                if (key->flags & 0x80) {
                                    w->frame = 0;
                                    w->time = 0;
                                } else {
                                    w->frame = prev;
                                    w->time = 0;
                                }
                            }
                        }
                    }
                }
                count--;
                node = node->next;
            } while (count != 0);
        }
        break;
    }
}

void pppKeShpTailX(ScriptWork *base, PropertyEvent *ev, T6_PrEnt *ctx)
{
    particleTrailRecord(base, ctx);
}

/* Draws the shape n times along the ring of recorded positions, stepping a fixed distance back along the path for
 * each copy while the colour and the scale fade linearly, then advances the shape animation. */
void pppKeShpTailXDraw(ScriptWork *base, ParticleTrailKey *ev, T6_PrEnt *ctx)
{
    enum { extended = 1 };
#define TRAIL_GRADIENT 0
#include "particle_trail_draw.inc"
#undef TRAIL_GRADIENT
}


void pppKeShpTailXCon(ScriptWork *base, T6_PrEnt *ctx)
{
    particleTrailReset(base, ctx);
}
