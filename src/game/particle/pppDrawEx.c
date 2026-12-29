/* tu_311 0x28d740-0x28fdd8: low; unk_28D740 (config/tu_map.tsv) */
/* Extended versions of the particle draw callbacks in pppDraw.c. One group builds the matrices, some with an
 * extra matrix that moves only the depth. The next draws models with more flags, a scrolling texture, or a palette
 * that fades between two colors. The last draws animated 2D shapes, one per object or as a trail of copies along the
 * recorded path. Called by the particle runner through the program tables of the effects. */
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

    sceVu0MulMatrix(base->screenMatrix, g_pppWorldViewMatrix, base->matrix);
    sceVu0CopyMatrix(dst, base->screenMatrix);
    sceVu0MulMatrix(base->screenMatrix, g_pppScreenMatrix, base->screenMatrix);
}

void pppKeDMatFrDraw(ScriptWork *base, PropertyEvent *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleModelMatrix *dst = SLOT_WORK(ParticleModelMatrix, base, ctx, 1);

    sceVu0ScaleVector(base->screenMatrix[0], &base->matrix[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(base->screenMatrix[1], &base->matrix[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(base->screenMatrix[2], &base->matrix[2], mgr->pose.scale[2]);
    sceVu0ApplyMatrix(base->screenMatrix[3], g_pppWorldViewMatrix, &base->position.vector);
    sceVu0CopyMatrix(dst, base->screenMatrix);
    sceVu0MulMatrix(base->screenMatrix, g_pppScreenMatrix, base->screenMatrix);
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
    sceVu0UnitMatrix(base->matrix);
    base->matrix[0].x = scl->x;
    base->matrix[1].y = scl->y;
    base->matrix[2].z = scl->z;
    sceVu0CopyVector(&base->position.vector, &m->x);
}

void pppKeDMatPhtDraw(ScriptWork *base, PropertyEvent *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;

    sceVu0MulMatrix(SLOT_WORK(ParticleModelMatrix, base, ctx, 1), g_pppWorldViewMatrix, SLOT_WORK(ParticleModelMatrix, base, ctx, 0));
    sceVu0ScaleVector(base->screenMatrix[0], &base->matrix[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(base->screenMatrix[1], &base->matrix[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(base->screenMatrix[2], &base->matrix[2], mgr->pose.scale[2]);
    sceVu0ApplyMatrix(base->screenMatrix[3], g_pppWorldViewMatrix, &base->position.vector);
    sceVu0MulMatrix(base->screenMatrix, g_pppScreenMatrix, base->screenMatrix);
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
    sceVu0ScaleVector(base->screenMatrix[0], &base->matrix[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(base->screenMatrix[1], &base->matrix[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(base->screenMatrix[2], &base->matrix[2], mgr->pose.scale[2]);
    sceVu0ApplyMatrix(base->screenMatrix[3], g_pppWorldViewMatrix, &base->position.vector);
    sceVu0MulMatrix(base->screenMatrix, g_pppScreenMatrix, base->screenMatrix);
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

    if (param->resIdx == PARTICLE_NO_RESOURCE) {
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
    draw.alphaBlend = omdAlphaBlend(mdl);
    draw.unused0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.drawParams = 0;
    draw.matrix = draw.secondMatrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawMdlSemi2Draw(ScriptWork *base, ParticleAlphaBlendKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    s16 *colSrc;
    OmdH *mdl;

    if (param->resIdx == PARTICLE_NO_RESOURCE) {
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
    draw.unused0A = 0;
    draw.alphaBlend = param->alphaBlend;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.drawParams = 0;
    draw.matrix = draw.secondMatrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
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
    if (param->motion.resIdx == PARTICLE_NO_RESOURCE) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->motion.resIdx)->shape);
    PARTICLE_MODEL_FLAGS(draw.flags, param->options.flags, mdl);
    draw.alphaBlend = omdAlphaBlend(mdl);
    draw.unused0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.uv.offset.u = (s32)(work->u * 65536.0f);
    draw.uv.offset.v = (s32)(work->v * 65536.0f);
    draw.workBuffer = g_SgPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.drawParams = 0;
    draw.matrix = draw.secondMatrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

/* Moves a sprite toward the viewer or away from it: the offset is added in the view, after the view matrix, or in the
 * world. */
enum { OFFSET_LOCAL, OFFSET_VIEW, OFFSET_WORLD };

typedef struct ParticleOffsetKey {
    u8 pad0[0x10];
    Vec4 offset;
    Vec4 scale;
    u8 space;                   /* OFFSET_* */
} ParticleOffsetKey;

void pppKeZCrctDraw(ScriptWork *base, ParticleOffsetKey *key, T6_PrEnt *ctx)
{
    Vec4 mat[4];
    s32 matrixSlot = PROPERTY_SLOTS(ctx)[0];
    Vec4 *scale = &key->scale;
    T6_ColMgr *mng = ppvMng;
    Vec4 *basis;
    u8 *dst = base->data + matrixSlot;

    basis = base->matrix;
    vu0_scale_basis_vf9(mat, basis, scale);
    *(u_long128 *)&mat[3] = *(u_long128 *)&base->position.vector;

    switch (key->space) {
    case OFFSET_LOCAL:
        {
            Vec4 *m3 = &mat[3];
            VU0_ADD_XYZW_VF10_INPLACE(m3, &key->offset);
            VU0_ABM_MUL_MATRIX_SRC_FIRST(mat, g_pppWorldViewMatrix, mat);
        }
        break;
    case OFFSET_VIEW:
        {
            Vec4 *offset;
            Vec4 *m3;
            VU0_ABM_MUL_MATRIX_SRC_FIRST(mat, g_pppWorldViewMatrix, mat);
            offset = &key->offset;
            m3 = &mat[3];
            VU0_ADD_XYZW_VF10_INPLACE(m3, offset);
        }
        break;
    case OFFSET_WORLD:
        {
            Vec4 *offset;
            Vec4 *m3;
            VU0_ABM_MUL_MATRIX_SRC_FIRST(mat, g_pppWorldMatrix, mat);
            offset = &key->offset;
            m3 = &mat[3];
            VU0_MUL_ADD_XYZ_VF10(m3, offset, mng->pose.scale);
            VU0_ABM_MUL_MATRIX_SRC_FIRST(mat, g_pppCameraMatrix, mat);
        }
        break;
    }

    VU0_ABM_MUL_MATRIX_SRC_FIRST(dst, g_pppScreenMatrix, mat);
}

void pppKeZCrctShpDraw(ScriptWork *base, ParticleOffsetKey *key, T6_PrEnt *ctx)
{
    Vec4 mat[4];
    Vec4 v;
    s32 matrixSlot = PROPERTY_SLOTS(ctx)[0];
    Vec4 *basis = base->matrix;
    float *managerScale = ppvMng->pose.scale;
    u8 *dst = base->data + matrixSlot;
    Vec4 *moved;
    Vec4 *position;
    Vec4 *scale;

    vu0_scale_basis_vf9(mat, basis, managerScale);

    moved = &v;
    scale = &key->scale;
    position = &base->position.vector;
    vu0_mul_xyz_vf10(moved, position, scale);

    switch (key->space) {
    case OFFSET_LOCAL:
        VU0_ADD_XYZW_VF10(moved, moved, &key->offset);
        VU0_ABM_APPLY_POINT_SRC_FIRST(&mat[3], g_pppWorldViewMatrix, moved);
        break;
    case OFFSET_VIEW:
        VU0_ABM_APPLY_POINT_SRC_FIRST(&mat[3], g_pppWorldViewMatrix, moved);
        VU0_ADD_XYZW_VF10(&mat[3], &mat[3], &key->offset);
        break;
    case OFFSET_WORLD:
        VU0_ABM_APPLY_POINT_SRC_FIRST(&mat[3], g_pppWorldMatrix, moved);
        VU0_MUL_ADD_XYZ_VF10(&mat[3], &key->offset, managerScale);
        break;
    }

    VU0_ABM_MUL_MATRIX_SRC_FIRST(dst, g_pppScreenMatrix, mat);
}

void pppDrawMdl3Draw(ScriptWork *base, ParticleModelKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16];
    OmdH *mdl;

    if (param->resIdx == PARTICLE_NO_RESOURCE) {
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
        *(u8 *)&draw.alphaBlend = 0x44;
    } else if (param->options.flags & 2) {
        draw.flags = 4;
        if (!(mdl->flag & 1)) {
            draw.flags = 0xC;
            *(u8 *)&draw.alphaBlend = 0x44;
        } else {
            draw.alphaBlend = omdAlphaBlend(mdl);
        }
    } else {
        if (param->options.flags & 1) {
            draw.flags = 0x80;
        }
        if (!(mdl->flag & 1)) {
            draw.flags |= 8;
        }
        draw.alphaBlend = omdAlphaBlend(mdl);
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
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->matrix);
    }
    if (param->options.useExtraWork) {
        draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 2);
    } else {
        draw.secondMatrix = 0;
    }
    draw.unused0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.drawParams = 0;
    if (param->options.flags & 4) {
        op_md_draw_zbuf(mdl, &draw, 0, 0xFFFFFFFFU);
    } else {
        g_pppPacketPtr = op1_md_draw(mdl, &draw);
    }
}

void pppDrawMdlSemi3Draw(ScriptWork *base, ParticleAlphaBlendKey *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16];
    OmdH *mdl;

    if (param->resIdx == PARTICLE_NO_RESOURCE) {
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
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->matrix);
    }
    if (param->options.useExtraWork) {
        draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 2);
    } else {
        draw.secondMatrix = 0;
    }
    draw.unused0A = 0;
    draw.alphaBlend = param->alphaBlend;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.drawParams = 0;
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
    if (param->motion.resIdx == PARTICLE_NO_RESOURCE) {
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
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->matrix);
    }
    if (param->options.useExtraWork) {
        draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 3);
    } else {
        draw.secondMatrix = 0;
    }
    draw.alphaBlend = omdAlphaBlend(mdl);
    draw.unused0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.offset.u = (s32)(w->u * 65536.0f);
    draw.uv.offset.v = (s32)(w->v * 65536.0f);
    draw.drawParams = 0;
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



void pppDrawShapeX(T6_PrCls *cls, T6_PrDef *def, T6_PrEnt *ctx, s32 index)
{
    ShapeDrawWork shapeWork;
    ScriptWork *object;
    s32 count;

    object = cls->first;
    switch (def->skipAfterFrame) {
    case 0:
        count = cls->count;
        {
            u32 *rgba = &shapeWork.draw.color;
            do {
                ParticleShapeKey **slot = PARTICLE_SHAPE_EVENT_SLOT(object, def, index);
                ParticleShapeKey *key = *slot;
                ParticleShapeKey *next = (ParticleShapeKey *)((u8 *)key + ctx->eventSize);
                s32 *slots;
                ParticleShapeFrameWork *w;
                u8 *source;

                if (next->triggerTime == object->frameTime) {
                    key = next;
                    *slot = key;
                }
                slots = PROPERTY_SLOTS(ctx);
                w = (ParticleShapeFrameWork *)(object->data + slots[0]);
                source = object->data + slots[1];
                if (key->animation != PARTICLE_NO_RESOURCE) {
                    DISC_WORD(ShapeAnimation) *entry = g_PppCurrentHeapMgr->tbl + key->animation;
                    ShapeAnimation *hdr;
                    ShapeFrame *frame;
                    s32 ofs;

                    shapeWork.draw.flags = 0x80;
                    if (key->enable800 != 0) {
                        shapeWork.draw.flags = 0x880;
                    }
                    if (key->enable400 != 0) {
                        shapeWork.draw.flags |= 0x400;
                    }
                    if (key->useSlot4 != 0) {
                        shapeWork.draw.secondMatrix = object->data + slots[3];
                    } else {
                        shapeWork.draw.secondMatrix = 0;
                    }
                    shapeWork.draw.matrix = object->screenMatrix;
                    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
                    shapeWork.draw.field18 = 0;
                    MMI_MUL_COLOR(rgba, source, ppvMng->scale);
                    hdr = DISC_PTR(ShapeAnimation, *entry);
                    frame = &hdr->frames[w->frame];
                    ofs = frame->offset;
                    shapeWork.draw.packet = g_pppPacketPtr;
                    g_pppPacketPtr = op_shape_draw(shapePacketAt(hdr, ofs), &shapeWork.draw);
                    if (g_pppUpdatePaused == 0) {
                        w->time += key->frameStep;
                        if (w->time >= frame->duration) {
                            u16 prev;
                            w->time -= frame->duration;
                            prev = w->frame;
                            w->frame++;
                            if (w->frame >= hdr->packetCount) {
                                if (frame->flags & 0x80) {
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
                object = object->next;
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
