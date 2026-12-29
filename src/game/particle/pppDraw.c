/* tu_293 0x26cce0-0x26dad8: low; unk_26CCE0 (config/tu_map.tsv) */
/* Matrix and draw callbacks of particle objects, called by the particle runner in pppMain.c through the program
 * tables of the effects. The matrix part builds the object matrix from position and scale, can multiply it by the
 * scale that the RCEF code sets, and turns it into a screen matrix. The draw part draws a model, a model with a
 * scrolling texture, or an animated 2D shape in the color of the object. */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"

void func_0026CCE0(void) {
}

void pppMatrixScl(ScriptWork *base, int a, T6_PrEnt *ctx)
{
    R6Vec3 *trans = SLOT_WORK(R6Vec3, base, ctx, 0);
    R6Vec3 *scale = SLOT_WORK(R6Vec3, base, ctx, 1);

    sceVu0UnitMatrix(base->matrix);
    base->matrix[0].x = scale->x;
    base->matrix[1].y = scale->y;
    base->matrix[2].z = scale->z;
    base->position.vector.x = trans->x;
    base->position.vector.y = trans->y;
    base->position.vector.z = trans->z;
}

typedef struct ParentTransformKey {
    s32 frameTime;
    u32 classIndex;
} ParentTransformKey;

void pppMatrixParentLoc(ScriptWork *base, ParentTransformKey *key) {
    Vec4 *v;
    Vec4 *m;

    if (key->classIndex != SCRIPT_CLASS_NONE) {
        v = &base->position.vector;
        m = base->user->matrix;
        VU0_ABM_APPLY_POINT(v, m, v);
    }
}

void pppMatrixLoc(ScriptWork *o, PropertyEvent *unused, T6_PrEnt *ctx) {
    R6Vec3 *w = SLOT_WORK(R6Vec3, o, ctx, 0);

    sceVu0UnitMatrix(o->matrix);
    o->position.vector.x = w->x;
    o->position.vector.y = w->y;
    o->position.vector.z = w->z;
}

typedef struct ParticleScaleKey {
    s32 frameTime;
    float factor, limit;
} ParticleScaleKey;

void pppChrSclXYZMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[0][0] = g_pppChrScale.x + g_pppChrScale.x * k->factor;
    if (k->limit < m[0][0]) {
        m[0][0] = k->limit;
    }
    m[2][2] = m[0][0];
    m[1][1] = g_pppChrScale.y + g_pppChrScale.y * k->factor;
    if (k->limit < m[1][1]) {
        m[1][1] = k->limit;
    }
    sceVu0MulMatrix(o->matrix, m, o->matrix);
}

void pppChrSclXZMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[0][0] = g_pppChrScale.x + g_pppChrScale.x * k->factor;
    if (k->limit < m[0][0]) {
        m[0][0] = k->limit;
    }
    m[2][2] = m[0][0];
    sceVu0MulMatrix(o->matrix, m, o->matrix);
}

extern float g_pppChrScaleY;

void pppChrSclYMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[1][1] = g_pppChrScaleY + g_pppChrScaleY * k->factor;
    if (k->limit < m[1][1]) {
        m[1][1] = k->limit;
    }
    sceVu0MulMatrix(o->matrix, m, o->matrix);
}

void pppChrYSclXYZMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[1][1] = g_pppChrScaleY + g_pppChrScaleY * k->factor;
    if (k->limit < m[1][1]) {
        m[1][1] = k->limit;
    }
    m[0][0] = m[1][1] = m[2][2];
    sceVu0MulMatrix(o->matrix, m, o->matrix);
}

void pppChrXSclXYZMatrix(ScriptWork *o, ParticleScaleKey *k)
{
    float m[4][4];

    sceVu0UnitMatrix(m);
    m[0][0] = g_pppChrScale.x + g_pppChrScale.x * k->factor;
    if (k->limit < m[0][0]) {
        m[0][0] = k->limit;
    }
    m[1][1] = m[2][2] = m[0][0];
    sceVu0MulMatrix(o->matrix, m, o->matrix);
}

void pppDrawMatrix(ScriptWork *p) {
    sceVu0MulMatrix(p->screenMatrix, &g_pppWorldScreenMatrix, p->matrix);
}

void pppDrawMatrixFront(ScriptWork *o)
{
    T6_ColMgr *mgr = ppvMng;

    sceVu0ScaleVector(o->screenMatrix[0], &o->matrix[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(o->screenMatrix[1], &o->matrix[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(o->screenMatrix[2], &o->matrix[2], mgr->pose.scale[2]);
    sceVu0ApplyMatrix(o->screenMatrix[3], g_pppWorldViewMatrix, &o->position.vector);
    sceVu0MulMatrix(o->screenMatrix, g_pppScreenMatrix, o->screenMatrix);
}

extern void sceVu0MulVector(void *dst, void *a, void *b);

void pppDrawMatrixNoRot(ScriptWork *o)
{
    T6_ColMgr *mgr = ppvMng;

    sceVu0ScaleVector(o->screenMatrix[0], &o->matrix[0], mgr->pose.scale[0]);
    sceVu0ScaleVector(o->screenMatrix[1], &o->matrix[1], mgr->pose.scale[1]);
    sceVu0ScaleVector(o->screenMatrix[2], &o->matrix[2], mgr->pose.scale[2]);
    sceVu0MulVector(o->screenMatrix[3], &o->position.vector, mgr->pose.scale);
    o->screenMatrix[3][0] += g_pppWorldViewMatrix[3].x;
    o->screenMatrix[3][1] += g_pppWorldViewMatrix[3].y;
    o->screenMatrix[3][2] += g_pppWorldViewMatrix[3].z;
    sceVu0MulMatrix(o->screenMatrix, g_pppScreenMatrix, o->screenMatrix);
}

extern char g_pppWoodViewMatrixRow1[];
extern void sceVu0OuterProduct(void *d, void *a, void *b);

void pppDrawMatrixWoodSta(void) {
    float b[4];
    float a[4];
    float c[4];
    Vec4 *base = g_pppWorldViewMatrix;
    u_long128 *o;
    u_long128 *q;

    a[3] = 0;
    a[0] = base[1].x;
    a[1] = base[1].y;
    a[2] = base[1].z;
    sceVu0Normalize(a, a);
    o = (u_long128 *)g_pppWoodViewMatrixRow1;
    *o = *(u_long128 *)a;
    b[0] = a[1];
    b[1] = -a[0];
    b[2] = 0;
    b[3] = 0;
    sceVu0Normalize(b, b);
    q = o - 1;
    q[0] = *(u_long128 *)b;
    sceVu0OuterProduct(c, b, a);
    sceVu0Normalize(c, c);
    q[3] = *(u_long128 *)&g_pppWorldViewMatrix[3];
    q[2] = *(u_long128 *)c;
    sceVu0MulMatrix(g_pppWoodScreenMatrix, g_pppScreenMatrix, q);
}

typedef union ScriptWorkRows {
    ScriptWork script;
    u_long128 rows[sizeof(ScriptWork) / sizeof(u_long128)];
} ScriptWorkRows;

void pppDrawMatrixWood(ScriptWorkRows *storage)
{
    ScriptWork *work = &storage->script;
    T6_ColMgr *manager = ppvMng;
    float (*output)[4] = work->screenMatrix;

    sceVu0ScaleVector(output, &work->matrix[0], manager->pose.scale[0]);
    sceVu0ScaleVector(work->screenMatrix[1], &work->matrix[1], manager->pose.scale[1]);
    sceVu0ScaleVector(work->screenMatrix[2], &work->matrix[2], manager->pose.scale[2]);
    storage->rows[offsetof(ScriptWork, screenMatrix[3]) / sizeof(u_long128)] =
        storage->rows[offsetof(ScriptWork, position) / sizeof(u_long128)];
    sceVu0MulMatrix(output, g_pppWoodScreenMatrix, output);
    sceVu0ApplyMatrix(work->screenMatrix[3], g_pppWorldScreenMatrix, &work->position.vector);
}

void pppDrawMdlDraw(ScriptWork *base, ParticleModelKey *param, T6_PrEnt *ctx)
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
    if (mdl->flag & 1) {
        draw.flags = 0x80;
    } else {
        draw.flags = 0xC;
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
    draw.matrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.drawParams = 0;
    draw.secondMatrix = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawMdlSemiDraw(ScriptWork *base, ParticleAlphaBlendKey *param, T6_PrEnt *ctx)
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
    draw.flags = 0x80;
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.unused0A = 0;
    draw.alphaBlend = param->alphaBlend;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.workBuffer = g_SgPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.drawParams = 0;
    draw.secondMatrix = draw.matrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawMdlTsCon(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);

    PARTICLE_RESET_UV(w);
}

void pppDrawMdlTsDraw(ScriptWork *base, const ParticleModelUv *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);
    OmdH *mdl;

    if (g_pppUpdatePaused == 0) {
        PARTICLE_STEP_MODEL_UV(w, param, base);
    }
    if (param->resIdx == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(param->resIdx)->shape);
    if (mdl->flag & 1) {
        draw.flags = 0x80;
    } else {
        draw.flags = 0xC;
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
    draw.matrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.offset.u = (s32)(w->u * 65536.0f);
    draw.uv.offset.v = (s32)(w->v * 65536.0f);
    draw.drawParams = 0;
    draw.secondMatrix = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawShapeCon(ScriptWork *base, T6_PrEnt *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h0 = w->h2 = 0;
}

void pppDrawShape0(ScriptWork *base, ParticleShapeKey *key, T6_PrEnt *ctx)
{
    ShapeDrawWork shapeWork;
    u8 *rgba;
    ParticleShapeFrameWork *w;
    DISC_WORD(ShapeAnimation) *entry;
    ShapeAnimation *data;
    ShapeFrame *frame;
    s32 ofs;

    w = SLOT_WORK(ParticleShapeFrameWork, base, ctx, 0);
    rgba = SLOT_WORK(u8, base, ctx, 1);
    if (key->animation == PARTICLE_NO_RESOURCE) {
        return;
    }
    entry = g_PppCurrentHeapMgr->tbl + key->animation;
    shapeWork.draw.secondMatrix = base->screenMatrix;
    shapeWork.draw.matrix = base->screenMatrix;
    shapeWork.draw.flags = 0x80;
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
    shapeWork.draw.field18 = 0;
    MMI_MUL_COLOR(SHAPE_RGBA(shapeWork.draw), rgba, ppvMng->scale);
    data = DISC_PTR(ShapeAnimation, *entry);
    frame = &data->frames[w->frame];
    ofs = frame->offset;
    shapeWork.draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op_shape_draw(shapePacketAt(data, ofs), &shapeWork.draw);
    if (g_pppUpdatePaused == 0) {
        w->time += key->frameStep;
        if (w->time >= frame->duration) {
            u16 old = w->frame;
            w->time -= (u16)frame->duration;
            w->frame = old + 1;
            if (w->frame >= data->packetCount) {
                if (frame->flags & 0x80) {
                    w->frame = 0;
                    w->time = 0;
                } else {
                    w->frame = old;
                    w->time = 0;
                }
            }
        }
    }
}


void pppDrawShape(T6_PrCls *cls, T6_PrDef *def, T6_PrEnt *ctx, int index)
{
    ScriptWork *object;
    int count;
    ParticleShapeKey **slot;
    ParticleShapeKey *key;
    ParticleShapeKey *next;

    object = cls->first;
    switch (def->skipAfterFrame) {
    case 0:
        count = cls->count;
        do {
            slot = PARTICLE_SHAPE_EVENT_SLOT(object, def, index);
            key = *slot;
            next = (ParticleShapeKey *)((u8 *)key + ctx->eventSize);
            if (next->triggerTime == object->frameTime) {
                key = next;
                *slot = key;
            }
            pppDrawShape0(object, key, ctx);
            count--;
            object = object->next;
        } while (count != 0);
        break;
    }
}
