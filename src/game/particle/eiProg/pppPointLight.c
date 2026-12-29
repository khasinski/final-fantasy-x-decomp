/* tu_313 0x291120-0x2931b0: medium; ~ppp (config/tu_map.tsv) */
/* Particle programs for models that turn around their own center and for point lights. The first group finds the
 * center of a model and rotates and scales around it. The light programs keep position, color and radius of a light
 * and two light levels that change over time; models and shapes are then drawn with up to four of these lights, or
 * the lights are written out in world space. Also sets up the callback list of the lens flares. */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_light.h"
#include "ffx/particle_work_ext.h"

void sceVu0DivVectorXYZ(void *dst, const void *src, float divisor);

typedef struct KeOfsPtKey {
    int frameTime;
    u8 pad4[0xC];
    float translationDelta[3];
    u8 pad1C[4];
    float pivotOffset[3];
    u32 model;
} KeOfsPtKey;

typedef struct KeOfsPtWork {
    Vec4 translation;
    Vec4 center;
    Vec4 pivotOffset;
} KeOfsPtWork;

/* Mean of the face centers. Each face has the same weight. */
static inline void KeOfsPtCenter(Vec4 *out, OmdH *h)
{
    Vec4 sum;
    Vec4 c;
    OmdPrimH *g;
    OmdPrimH *next;
    T6_LtPt *vb;
    int left;
    int i;

    c.w = 0.0f;
    sum.x = sum.y = sum.z = sum.w = 0.0f;
    g = omdPrimitives(h);
    vb = omdVertices(h);
    left = h->pc;
    if (left > 0) {
        do {
            next = g + 1;
            switch (g->ptype) {
            case OMD_G3: {
                OmdG3 *p = (OmdG3 *)(g + 1);

                for (i = 0; i < g->pc; i++, p++) {
                    c.x = (float)vb[p->v[0]].x;
                    c.y = (float)vb[p->v[0]].y;
                    c.z = (float)vb[p->v[0]].z;
                    c.x += (float)vb[p->v[1]].x;
                    c.y += (float)vb[p->v[1]].y;
                    c.z += (float)vb[p->v[1]].z;
                    c.x += (float)vb[p->v[2]].x;
                    c.y += (float)vb[p->v[2]].y;
                    c.z += (float)vb[p->v[2]].z;
                    sceVu0DivVectorXYZ(&c, &c, 3.0f);
                    sceVu0AddVector(&sum, &sum, &c);
                }
                next = (OmdPrimH *)p;
                break;
            }
            case OMD_GT3: {
                OmdGT3 *p = (OmdGT3 *)(g + 1);

                for (i = 0; i < g->pc; i++, p++) {
                    c.x = (float)vb[p->v[0]].x;
                    c.y = (float)vb[p->v[0]].y;
                    c.z = (float)vb[p->v[0]].z;
                    c.x += (float)vb[p->v[1]].x;
                    c.y += (float)vb[p->v[1]].y;
                    c.z += (float)vb[p->v[1]].z;
                    c.x += (float)vb[p->v[2]].x;
                    c.y += (float)vb[p->v[2]].y;
                    c.z += (float)vb[p->v[2]].z;
                    sceVu0DivVectorXYZ(&c, &c, 3.0f);
                    sceVu0AddVector(&sum, &sum, &c);
                }
                next = (OmdPrimH *)p;
                break;
            }
            case OMD_G4: {
                OmdG4 *p = (OmdG4 *)(g + 1);

                for (i = 0; i < g->pc; i++, p++) {
                    c.x = (float)vb[p->v[0]].x;
                    c.y = (float)vb[p->v[0]].y;
                    c.z = (float)vb[p->v[0]].z;
                    c.x += (float)vb[p->v[1]].x;
                    c.y += (float)vb[p->v[1]].y;
                    c.z += (float)vb[p->v[1]].z;
                    c.x += (float)vb[p->v[2]].x;
                    c.y += (float)vb[p->v[2]].y;
                    c.z += (float)vb[p->v[2]].z;
                    c.x += (float)vb[p->v[3]].x;
                    c.y += (float)vb[p->v[3]].y;
                    c.z += (float)vb[p->v[3]].z;
                    sceVu0DivVectorXYZ(&c, &c, 4.0f);
                    sceVu0AddVector(&sum, &sum, &c);
                }
                next = (OmdPrimH *)p;
                break;
            }
            case OMD_GT4: {
                OmdGT4 *p = (OmdGT4 *)(g + 1);

                for (i = 0; i < g->pc; i++, p++) {
                    c.x = (float)vb[p->v[0]].x;
                    c.y = (float)vb[p->v[0]].y;
                    c.z = (float)vb[p->v[0]].z;
                    c.x += (float)vb[p->v[1]].x;
                    c.y += (float)vb[p->v[1]].y;
                    c.z += (float)vb[p->v[1]].z;
                    c.x += (float)vb[p->v[2]].x;
                    c.y += (float)vb[p->v[2]].y;
                    c.z += (float)vb[p->v[2]].z;
                    c.x += (float)vb[p->v[3]].x;
                    c.y += (float)vb[p->v[3]].y;
                    c.z += (float)vb[p->v[3]].z;
                    sceVu0DivVectorXYZ(&c, &c, 4.0f);
                    sceVu0AddVector(&sum, &sum, &c);
                }
                next = (OmdPrimH *)p;
                break;
            }
            default:
                break;
            }
            left -= g->pc;
            g = next;
        } while (left > 0);
    }
    if (h->pc > 0) {
        sceVu0DivVectorXYZ(&sum, &sum, h->pc);
    }
    sum.w = 1.0f;
    sceVu0CopyVector(out, &sum);
}

void pppKeOfsPt(ScriptWork *base, KeOfsPtKey *key, T6_PrEnt *ctx)
{
    KeOfsPtWork *w = SLOT_WORK(KeOfsPtWork, base, ctx, 0);
    OmdH *h;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    if (base->frameTime != key->frameTime) {
        return;
    }
    if (base->frameTime == 0) {
        if (key->model == 0xFFFF) {
            return;
        }
        h = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[key->model].shape);
        KeOfsPtCenter(&w->center, h);
    }
    w->translation.x += key->translationDelta[0];
    w->translation.y += key->translationDelta[1];
    w->translation.z += key->translationDelta[2];
    w->pivotOffset.x = key->pivotOffset[0];
    w->pivotOffset.y = key->pivotOffset[1];
    w->pivotOffset.z = key->pivotOffset[2];
}

void pppKeOfsPtCon(ScriptWork *base, T6_PrEnt *ctx) {
    KeOfsPtWork *w = SLOT_WORK(KeOfsPtWork, base, ctx, 0);

    w->pivotOffset.w = w->translation.x = w->translation.y = w->translation.z = 0.0f;
}

void func_00291918(void) {
}

/* Rotate and scale around the model center plus the scripted pivot offset. */
void pppKeOfsMatXYZ(ScriptWork *base, PropertyEvent *event, T6_PrEnt *ctx)
{
    Vec4 pivot;
    Vec4 transformed;
    Vec4 *matrix = base->matrix;
    s32 *slots = PROPERTY_SLOTS(ctx);
    s32 *angle;
    Vec4 *scale;
    KeOfsPtWork *work;
    Vec4 *row;
    float zero;
    float one;
    Vec4 *offset;
    Vec4 *sum;
    Vec4 *center;

    work = (KeOfsPtWork *)((char *)(base + 1) + slots[0]);
    angle = (s32 *)((char *)(base + 1) + slots[1]);
    scale = (Vec4 *)((char *)(base + 1) + slots[2]);
    pppGetRotMatrixXYZ(matrix, angle);
    VU0_SCALE_XYZ_BITS_INPLACE(matrix, scale->x);

    row = &matrix[1];
    VU0_SCALE_XYZ_BITS_INPLACE(row, scale->y);

    row = &matrix[2];
    VU0_SCALE_XYZ_BITS_INPLACE(row, scale->z);

    one = 1.0f;
    center = &work->center;
    zero = 0.0f;
    offset = &work->pivotOffset;
    base->position.vector.w = one;
    sum = &pivot;
    base->position.vector.z = zero;
    base->position.vector.y = zero;
    base->position.vector.x = zero;
    sceVu0AddVector(sum, center, offset);
    sceVu0ApplyMatrix(&transformed, matrix, &pivot);
    base->position.vector.x = (pivot.x + work->translation.x) - transformed.x;
    base->position.vector.y = (pivot.y + work->translation.y) - transformed.y;
    base->position.vector.z = (pivot.z + work->translation.z) - transformed.z;
    base->position.vector.w = one;
}

/* Events add to the motion before the current frame is integrated. */
typedef struct LightMotion {
    float acceleration, velocity, value;
} LightMotion;

/* Light channels are signed, with 1.0 represented by 0x4000. */
enum { PARTICLE_LIGHT_ONE = 0x4000 };

typedef struct ParticleLightColor {
    s16 channel[4];
} ParticleLightColor;

typedef struct PointLightWork {
    LightMotion radius;
    Vec4 *pos;
    ParticleLightColor *color;
} PointLightWork;

typedef struct PointLightEvent {
    s32 frameTime;
    LightMotion radius;
} PointLightEvent;

typedef struct LightLevels {
    LightMotion light, base;
} LightLevels;

typedef struct LightLevelsEvent {
    s32 frameTime;
    LightLevels delta;
} LightLevelsEvent;

void pppNeiPointLight(ScriptWork *base, const PointLightEvent *event, T6_PrEnt *ctx)
{
    PointLightWork *work = SLOT_WORK(PointLightWork, base, ctx, 0);
    float velocity;

    if (g_pppUpdatePaused == 0) {
        if (event->frameTime == base->frameTime) {
            work->radius.acceleration += event->radius.acceleration;
            work->pos = SLOT_WORK(Vec4, base, ctx, 1);
            work->color = SLOT_WORK(ParticleLightColor, base, ctx, 2);
            work->radius.velocity += event->radius.velocity;
            work->radius.value += event->radius.value;
        }
        velocity = work->radius.velocity + work->radius.acceleration;
        work->radius.velocity = velocity;
        work->radius.value += velocity;
    }
}

void pppNeiPointLightCon(ScriptWork *base, T6_PrEnt *ctx) {
    PointLightWork *w = SLOT_WORK(PointLightWork, base, ctx, 0);

    w->radius.acceleration = w->radius.velocity = w->radius.value = 0.0f;
}

void pppNeiLightEikyo(ScriptWork *base, const LightLevelsEvent *event, T6_PrEnt *ctx)
{
    LightLevels *work = SLOT_WORK(LightLevels, base, ctx, 0);
    float first;
    float second;

    if (g_pppUpdatePaused == 0) {
        if (event->frameTime == base->frameTime) {
            work->light.acceleration += event->delta.light.acceleration;
            work->light.velocity += event->delta.light.velocity;
            work->light.value += event->delta.light.value;
            work->base.acceleration += event->delta.base.acceleration;
            work->base.velocity += event->delta.base.velocity;
            work->base.value += event->delta.base.value;
        }
        first = work->light.velocity + work->light.acceleration;
        second = work->base.velocity + work->base.acceleration;
        work->light.velocity = first;
        work->base.velocity = second;
        work->light.value += first;
        work->base.value += second;
    }
}

void pppNeiLightEikyoCon(ScriptWork *base, T6_PrEnt *ctx)
{
    LightLevels *w = SLOT_WORK(LightLevels, base, ctx, 0);

    w->base.acceleration = w->base.velocity = w->base.value =
        w->light.acceleration = w->light.velocity = w->light.value = 0.0f;
}

typedef struct ModelLights {
    ScriptWorkRef light[4];
    ScriptWorkRef levels;
} ModelLights;

typedef struct ModelEvent {
    s32 frameTime;
    u32 model;
    ModelLights lights;
} ModelEvent;

typedef struct ModelDrawEvent {
    s32 frameTime;
    u32 model;
    u16 alphaBlend;
    u8 padA[2];
    ModelLights lights;
} ModelDrawEvent;

typedef struct ModelScrollEvent {
    ParticleModelUv motion;
    ModelLights lights;
} ModelScrollEvent;

/* The three model event handlers have separate entry points for the same light conversion. */
#define DEFINE_MODEL_LIGHT(name) \
void name(V2Vec4 *pos, V2Vec4 *color, const ScriptWorkRef *ref) \
{ \
    PointLightWork *w; \
    Vec4 *source; \
    const ParticleLightColor *channels; \
 \
    if (ref->classIndex != SCRIPT_CLASS_NONE) { \
        w = scriptWorkRef(ref); \
        channels = w->color; \
        source = w->pos; \
        pos->vec.x = source->x; \
        pos->vec.y = source->y; \
        pos->vec.z = source->z; \
        pos->vec.w = w->radius.value; \
        color->vec.x = dptofp(dpmul(fptodp(channels->channel[0]), 1.0 / PARTICLE_LIGHT_ONE)); \
        color->vec.y = dptofp(dpmul(fptodp(channels->channel[1]), 1.0 / PARTICLE_LIGHT_ONE)); \
        color->vec.z = dptofp(dpmul(fptodp(channels->channel[2]), 1.0 / PARTICLE_LIGHT_ONE)); \
        color->vec.w = dptofp(dpmul(fptodp(channels->channel[3]), 1.0 / PARTICLE_LIGHT_ONE)); \
    } else { \
        pos->q = 0; \
        color->q = 0; \
        pos->vec.w = 1.0f; \
    } \
}

DEFINE_MODEL_LIGHT(pppNeiMdlLightSetup)

void pppNeiDrawMdlPointLightDraw(ScriptWork *base, const ModelEvent *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    OmdH *mdl;
    u32 idx;

    if (param->model == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    {
        T6_LtRes *res = &g_PppCurrentHeapMgr->res[param->model];
        mdl = DISC_PTR(OmdH, res->shape);
    }
    if (mdl->flag & 1) {
        draw.flags = 0xC0;
    } else {
        draw.flags = 0x4C;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.alphaBlend = omdAlphaBlend(mdl);
    draw.unused0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    idx = param->lights.levels.classIndex;
    if (idx != SCRIPT_CLASS_NONE) {
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = dptoul(dpmul(fptodp(p->light.value), 128.0));
        draw.baseLevel = dptoul(dpmul(fptodp(p->base.value), 128.0));
        pppNeiMdlLightSetup(&g_pppLightPositions.rows[0], &g_pppLightColors.rows[0], &param->lights.light[0]);
        pppNeiMdlLightSetup(&g_pppLightPositions.rows[1], &g_pppLightColors.rows[1], &param->lights.light[1]);
        pppNeiMdlLightSetup(&g_pppLightPositions.rows[2], &g_pppLightColors.rows[2], &param->lights.light[2]);
        pppNeiMdlLightSetup(&g_pppLightPositions.rows[3], &g_pppLightColors.rows[3], &param->lights.light[3]);
    }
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
    g_pppPacketPtr = op1_md_draw((OmdH *)mdl, &draw);
}

DEFINE_MODEL_LIGHT(pppNeiMdlSemiLightSetup)

void pppNeiDrawMdlSemiPointLightDraw(ScriptWork *base, const ModelDrawEvent *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    OmdH *mdl;
    u32 idx;

    if (param->model == 0xFFFF) {
        return;
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    draw.flags = 0xC0;
    {
        T6_LtRes *res = &g_PppCurrentHeapMgr->res[param->model];
        mdl = DISC_PTR(OmdH, res->shape);
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.unused0A = 0;
    draw.alphaBlend = param->alphaBlend;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    idx = param->lights.levels.classIndex;
    if (idx != SCRIPT_CLASS_NONE) {
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = dptoul(dpmul(fptodp(p->light.value), 128.0));
        draw.baseLevel = dptoul(dpmul(fptodp(p->base.value), 128.0));
        pppNeiMdlSemiLightSetup(&g_pppLightPositions.rows[0], &g_pppLightColors.rows[0], &param->lights.light[0]);
        pppNeiMdlSemiLightSetup(&g_pppLightPositions.rows[1], &g_pppLightColors.rows[1], &param->lights.light[1]);
        pppNeiMdlSemiLightSetup(&g_pppLightPositions.rows[2], &g_pppLightColors.rows[2], &param->lights.light[2]);
        pppNeiMdlSemiLightSetup(&g_pppLightPositions.rows[3], &g_pppLightColors.rows[3], &param->lights.light[3]);
    }
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.drawParams = 0;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->screenMatrix;
    draw.secondMatrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw((OmdH *)mdl, &draw);
}

void pppNeiDrawMdlTsPointLightCon(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);

    PARTICLE_RESET_UV(w);
}

DEFINE_MODEL_LIGHT(pppNeiMdlTsLightSetup)
#undef DEFINE_MODEL_LIGHT

void pppNeiDrawMdlTsPointLightDraw(ScriptWork *base, const ModelScrollEvent *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    ParticleUvMotion *work = SLOT_WORK(ParticleUvMotion, base, ctx, 2);
    OmdH *mdl;
    u32 idx;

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
    {
        T6_LtRes *res = &g_PppCurrentHeapMgr->res[param->motion.resIdx];
        mdl = DISC_PTR(OmdH, res->shape);
    }
    if (mdl->flag & 1) {
        draw.flags = 0xC0;
    } else {
        draw.flags = 0x4C;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.alphaBlend = omdAlphaBlend(mdl);
    draw.unused0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    idx = param->lights.levels.classIndex;
    if (idx != SCRIPT_CLASS_NONE) {
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = dptoul(dpmul(fptodp(p->light.value), 128.0));
        draw.baseLevel = dptoul(dpmul(fptodp(p->base.value), 128.0));
        pppNeiMdlTsLightSetup(&g_pppLightPositions.rows[0], &g_pppLightColors.rows[0], &param->lights.light[0]);
        pppNeiMdlTsLightSetup(&g_pppLightPositions.rows[1], &g_pppLightColors.rows[1], &param->lights.light[1]);
        pppNeiMdlTsLightSetup(&g_pppLightPositions.rows[2], &g_pppLightColors.rows[2], &param->lights.light[2]);
        pppNeiMdlTsLightSetup(&g_pppLightPositions.rows[3], &g_pppLightColors.rows[3], &param->lights.light[3]);
    }
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.uv.offset.u = (s32)(work->u * 65536.0f);
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.uv.offset.v = (s32)(work->v * 65536.0f);
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.drawParams = 0;
    draw.secondMatrix = 0;
    g_pppPacketPtr = op1_md_draw((OmdH *)mdl, &draw);
}

void pppNeiDrawShapePointLightCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFrameCursor *w = SLOT_WORK(ParticleFrameCursor, base, ctx, 0);

    w->frame.word = 0;
    w->elapsed = 0;
}

void pppNeiPointLightAdd(ScriptWork *base, const ScriptWorkRef *param, float *out)
{
    V2Vec4 pos;
    Vec4 *objectPosition;
    PointLightWork *src;
    Vec4 *p;
    const ParticleLightColor *col;
    float dist;
    float r;

    if (param->classIndex == SCRIPT_CLASS_NONE) {
        return;
    }
    {
        src = SCRIPT_WORK_FIELD(ppvMng->classes[param->classIndex].first, param);
    }
    objectPosition = &base->position.vector;
    p = src->pos;
    col = src->color;
    pos.vec.x = p->x;
    pos.vec.y = p->y;
    pos.vec.z = p->z;
    VU0_DISTANCE_XYZ_VF9(dist, &pos, objectPosition);
    r = src->radius.value;
    if (r < dist) {
        dist = (r / dist) * (1.0 / 64.0);
        out[0] += (float)col->channel[0] * dist;
        out[1] += (float)col->channel[1] * dist;
        out[2] += (float)col->channel[2] * dist;
        out[3] += (float)col->channel[3] * dist;
    } else {
        out[0] += (float)col->channel[0] * (1.0 / 64.0);
        out[1] += (float)col->channel[1] * (1.0 / 64.0);
        out[2] += (float)col->channel[2] * (1.0 / 64.0);
        out[3] += (float)col->channel[3] * (1.0 / 64.0);
    }
}


typedef struct ShapeLightEvent {
    s32 frameTime;
    u32 shape;
    u16 step;
    u8 padA[2];
    ModelLights lights;
} ShapeLightEvent;

void pppNeiDrawShapePointLightDraw(ScriptWork *base, const ShapeLightEvent *param, T6_PrEnt *ctx)
{
    ShapeDrawWork work;
    V2Vec4 sum;
    ParticleFrameCursor *w = SLOT_WORK(ParticleFrameCursor, base, ctx, 0);
    ParticleLightColor *color = SLOT_WORK(ParticleLightColor, base, ctx, 1);
    DISC_WORD(ShapeAnimation) *entry;
    ShapeAnimation *anim;
    ShapeFrame *frame;
    OpShapePacket *shape;

    if (param->shape == 0xFFFF) {
        return;
    }
    if (param->lights.levels.classIndex != SCRIPT_CLASS_NONE) {
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        u8 light = (u32)(p->light.value * 128.0);
        u8 ambient = (u32)(p->base.value * 128.0);
        int value;

        sum.q = 0;
        pppNeiPointLightAdd(base, &param->lights.light[0], sum.f);
        pppNeiPointLightAdd(base, &param->lights.light[1], sum.f);
        pppNeiPointLightAdd(base, &param->lights.light[2], sum.f);
        pppNeiPointLightAdd(base, &param->lights.light[3], sum.f);
        value = ((color->channel[0] * ambient) >> 7) + (s32)sum.f[0] * light;
        if (value > 0x7FFF) {
            value = 0x7FFF;
        }
        SHAPE_RGBA(work.draw)[0] = (value * ppvMng->scale[0]) >> 19;
        value = ((color->channel[1] * ambient) >> 7) + (s32)sum.f[1] * light;
        if (value > 0x7FFF) {
            value = 0x7FFF;
        }
        SHAPE_RGBA(work.draw)[1] = (value * ppvMng->scale[1]) >> 19;
        value = ((color->channel[2] * ambient) >> 7) + (s32)sum.f[2] * light;
        if (value > 0x7FFF) {
            value = 0x7FFF;
        }
        SHAPE_RGBA(work.draw)[2] = (value * ppvMng->scale[2]) >> 19;
        value = ((color->channel[3] * ambient) >> 7) + (s32)sum.f[3] * light;
        if (value > 0x7FFF) {
            value = 0x7FFF;
        }
        SHAPE_RGBA(work.draw)[3] = (value * ppvMng->scale[3]) >> 19;
    } else {
        MMI_MUL_COLOR(SHAPE_RGBA(work.draw), color, ppvMng->scale);
    }
    entry = &g_PppCurrentHeapMgr->tbl[param->shape];
    *(u64 *)&work.draw.params = 0; /* DEBT(CAST): clear all four parameters with one doubleword store. */
    work.draw.secondMatrix = base->screenMatrix;
    work.draw.matrix = base->screenMatrix;
    work.draw.flags = 0x80;
    work.draw.field18 = 0;
    anim = DISC_PTR(ShapeAnimation, *entry);
    frame = &anim->frames[w->frame.word];
    shape = shapePacketAt(anim, frame->offset);
    work.draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op_shape_draw(shape, &work.draw);
    if (g_pppUpdatePaused == 0) {
        w->elapsed += param->step;
        if (w->elapsed >= frame->duration) {
            u16 old = w->frame.word;

            w->elapsed -= (u16)frame->duration;
            w->frame.word = old + 1;
            if (w->frame.word >= anim->packetCount) {
                if (frame->flags & 0x80) {
                    w->frame.word = 0;
                    w->elapsed = 0;
                } else {
                    w->frame.word = old;
                    w->elapsed = 0;
                }
            }
        }
    }
}

void pppPObjPosRot(V2Vec4 *position, V2Vec4 *color, const ScriptWorkRef *ref) {
    u32 idx = ref->classIndex;
    if (idx != SCRIPT_CLASS_NONE) {
        float sp00[4];
        T6_ColMgr *mng = ppvMng;
        PointLightWork *p = SCRIPT_WORK_FIELD(mng->classes[idx].first, ref);
        Vec4 *src = p->pos;
        const ParticleLightColor *channels = p->color;
        sp00[0] = src->x;
        sp00[1] = src->y;
        sp00[2] = src->z;
        sp00[3] = 1.0f;
        sceVu0ApplyMatrix(position->f, &g_pppWorldMatrix, sp00);
        position->f[3] = p->radius.value * mng->pose.scale[0];
        color->f[0] = (float)((double)(float)channels->channel[0] * (1.0 / PARTICLE_LIGHT_ONE));
        color->f[1] = (float)((double)(float)channels->channel[1] * (1.0 / PARTICLE_LIGHT_ONE));
        color->f[2] = (float)((double)(float)channels->channel[2] * (1.0 / PARTICLE_LIGHT_ONE));
        color->f[3] = (float)((double)(float)channels->channel[3] * (1.0 / PARTICLE_LIGHT_ONE));
    } else {
        position->q = 0;
        color->q = 0;
        position->f[3] = 1.0f;
    }
}

typedef struct {
    V2Vec4 color[4];
    V2Vec4 pos[4];
    s32 enabled;
    u32 pad84;
    u8 lightLevel;
    u8 baseLevel;
} ModelLightWork;

void pppNeiChrPointLightDraw(ScriptWork *base, const ModelEvent *event, T6_PrEnt *ctx) {
    LightLevels *levels;
    ModelLightWork *work;
    s32 idx;

    idx = event->lights.levels.classIndex;
    if (idx != SCRIPT_CLASS_NONE) {
        work = SLOT_WORK(ModelLightWork, base, ctx, 0);
        if (work->enabled != 0) {
            levels = scriptWorkRef(&event->lights.levels);
            work->lightLevel = dptoul(dpmul(fptodp(levels->light.value), 128.0));
            work->baseLevel = dptoul(dpmul(fptodp(levels->base.value), 128.0));
            pppPObjPosRot(&work->pos[0], &work->color[0], &event->lights.light[0]);
            pppPObjPosRot(&work->pos[1], &work->color[1], &event->lights.light[1]);
            pppPObjPosRot(&work->pos[2], &work->color[2], &event->lights.light[2]);
            pppPObjPosRot(&work->pos[3], &work->color[3], &event->lights.light[3]);
        }
    }
}

void pppNeiChrPointLightCon(void) {
}

void pppNeiChrPointLightDes(void) {
}

void pppOtListInit(void) {
    pppCallbackListInit(&g_pppOtList);
}

void pppEffectMatrixHookStub(void *unused1, void *unused2) {
}

void pppCameraMatrixHookStub(void *unused1, void *unused2) {
}

void func_00293168(void) {
}

void *pppDbgAlloc(HHead *h, int size) {
    return pppAlloc(h, size);
}

void func_00293190(void) {
}

void func_00293198(void) {
}

void *pppGetPropOpsFull(void) {
    return g_pppPropOpsFull;
}

#ifndef FFX_PARTIAL_EE
#include "ppp_property_ops.h"

/* Complete property dictionary returned by pppGetPropOpsFull. Property
 * numbers are part of the effect file format, including the empty rows. */
T6_PrOps g_pppPropOpsFull[] PAL_DATA("ppp_full") = {
    /* 0..38. Resource pools. */
    { { 0 } },
    { { 0 } },
    { PPP_CREATE(pppKeThResCon) },
    { PPP_CREATE(pppKeThRes8Con) },
    { PPP_CREATE(pppKeThRes8x4Con) },
    { PPP_CREATE(pppKeThRes8x128Con) },
    { PPP_CREATE(pppKeThRes16Con) },
    { PPP_CREATE(pppKeThRes16x4Con) },
    { PPP_CREATE(pppKeThRes16x64Con) },
    { PPP_CREATE(pppKeThRes24Con) },
    { PPP_CREATE(pppKeThRes24x4Con) },
    { PPP_CREATE(pppKeThRes32Con) },
    { PPP_CREATE(pppKeThRes32x4Con) },
    { PPP_CREATE(pppKeThRes32x32Con) },
    { PPP_CREATE(pppKeThRes40Con) },
    { PPP_CREATE(pppKeThRes40x4Con) },
    { PPP_CREATE(pppKeThRes48Con) },
    { PPP_CREATE(pppKeThRes48x4Con) },
    { PPP_CREATE(pppKeThRes64Con) },
    { PPP_CREATE(pppKeThRes64x4Con) },
    { PPP_CREATE(pppKeThRes64x16Con) },
    { PPP_CREATE(pppKeThRes128Con) },
    { PPP_CREATE(pppKeThRes128x4Con) },
    { PPP_CREATE(pppKeThRes128x8Con) },
    { PPP_CREATE(pppKeThRes255Con) },
    { PPP_CREATE(pppKeThRes255x4Con) },
    { PPP_CREATE(pppKeThRes16x8Con) },
    { PPP_CREATE(pppKeThRes16x16Con) },
    { PPP_CREATE(pppKeThRes16x24Con) },
    { PPP_CREATE(pppKeThRes24x8Con) },
    { PPP_CREATE(pppKeThRes24x16Con) },
    { PPP_CREATE(pppKeThRes32x8Con) },
    { PPP_CREATE(pppKeThRes32x16Con) },
    { PPP_CREATE(pppKeThRes32x24Con) },
    { PPP_CREATE(pppKeThRes40x8Con) },
    { PPP_CREATE(pppKeThRes40x16Con) },
    { PPP_CREATE(pppKeThRes48x8Con) },
    { PPP_CREATE(pppKeThRes48x16Con) },
    { PPP_CREATE(pppKeThRes64x8Con) },

    /* 39..66. Forces, keyframes, motion and scale. */
    { PPP_FRAME(pppKeHitBall), PPP_CREATE(pppKeHitBallCon) },
    { PPP_FRAME(pppKeGrvTgt), PPP_CREATE(pppKeGrvTgtCon) },
    { PPP_FRAME(pppFloat4KeyIntegrateB), PPP_CREATE(pppFloat4KeyClearRateB), PPP_LOOP(pppFloat4KeyClearRateB) },
    { PPP_FRAME(pppInt4KeyIntegrateB), PPP_CREATE(pppInt4KeyClearRateB), PPP_LOOP(pppInt4KeyClearRateB) },
    { PPP_FRAME(pppFloat4Key2IntegrateB), PPP_CREATE(pppFloat4Key2ClearRateB), PPP_LOOP(pppFloat4Key2ClearRateB) },
    { PPP_FRAME(pppShort4KeyIntegrateB), PPP_CREATE(pppShort4KeyClearRateB), PPP_LOOP(pppShort4KeyClearRateB) },
    { PPP_FRAME(pppEiWfacc) },
    { PPP_FRAME(pppKeHmgEff), PPP_CREATE(pppKeHmgEffCon) },
    { PPP_FRAME(pppKeGrvEff), PPP_CREATE(pppKeGrvEffCon) },
    { PPP_FRAME(pppKeHitChkPxB), PPP_CREATE(pppKeHitChkPxBCon) },
    { PPP_FRAME(pppFloat4KeyIntegrate), PPP_CREATE(pppFloat4KeyClearRate), PPP_LOOP(pppFloat4KeyClearRate) },
    { PPP_FRAME(pppInt4KeyIntegrate), PPP_CREATE(pppInt4KeyClearRate), PPP_LOOP(pppInt4KeyClearRate) },
    { PPP_FRAME(pppFloat4Key2Integrate), PPP_CREATE(pppFloat4Key2ClearRate), PPP_LOOP(pppFloat4Key2ClearRate) },
    { PPP_FRAME(pppMoveLoop), PPP_CREATE(pppMoveLoopCon), PPP_LOOP(pppMoveLoopCon2) },
    { PPP_FRAME(pppAngMoveLoop), PPP_CREATE(pppAngMoveLoopCon), PPP_LOOP(pppAngMoveLoopCon2) },
    { PPP_FRAME(pppSclMoveLoop), PPP_CREATE(pppSclMoveLoopCon), PPP_LOOP(pppSclMoveLoopCon2) },
    { PPP_FRAME(pppShort4KeyIntegrate), PPP_CREATE(pppShort4KeyClearRate), PPP_LOOP(pppShort4KeyClearRate) },
    { PPP_FRAME(pppFloat4KeyAdd), PPP_CREATE(pppFloat4KeyClear), PPP_LOOP(pppFloat4KeyClear) },
    { PPP_FRAME(pppPointLoop), PPP_CREATE(pppPointLoopCon), PPP_LOOP(pppPointLoopCon2) },
    { PPP_FRAME(pppKeOfsPt), PPP_CREATE(pppKeOfsPtCon), PPP_LOOP(pppKeOfsPtCon) },
    { PPP_FRAME(pppInt4KeyAdd), PPP_CREATE(pppInt4KeyClear), PPP_LOOP(pppInt4KeyClear) },
    { PPP_FRAME(pppAngleLoop), PPP_CREATE(pppAngleLoopCon), PPP_LOOP(pppAngleLoopCon2) },
    { PPP_FRAME(pppFloat4Key2Add), PPP_CREATE(pppFloat4Key2Clear), PPP_LOOP(pppFloat4Key2Clear) },
    { PPP_FRAME(pppScaleLoop), PPP_CREATE(pppScaleLoopCon), PPP_LOOP(pppScaleLoopCon2) },
    { PPP_FRAME(pppShort4KeyAdd), PPP_CREATE(pppShort4KeyClear), PPP_LOOP(pppShort4KeyClear) },
    { PPP_FRAME(pppCopyVecFromRef) },
    { PPP_FRAME(pppPointGroupPickWorld) },
    { PPP_FRAME(pppEiWindFun), PPP_CREATE(pppEiWindFunCon) },

    /* 67..77. Light sources, orientation, morph and fade. */
    { PPP_FRAME(pppNeiLightEikyo), PPP_CREATE(pppNeiLightEikyoCon), PPP_LOOP(pppNeiLightEikyoCon) },
    { PPP_FRAME(pppNeiPointLight), PPP_CREATE(pppNeiPointLightCon), PPP_LOOP(pppNeiPointLightCon) },
    { PPP_FRAME(pppFpPointLight), PPP_CREATE(pppFpPointLightCon), PPP_LOOP(pppFpPointLightCon2) },
    { PPP_FRAME(pppFpPointLightModel), PPP_CREATE(pppFpPointLightModelCon), PPP_LOOP(pppFpPointLightModelCon2) },
    { PPP_FRAME(pppFpPointLightVsf), PPP_CREATE(pppFpPointLightVsfCon), PPP_LOOP(pppFpPointLightVsfCon2) },
    { PPP_FRAME(pppFpPointLightModelScl), PPP_CREATE(pppFpPointLightModelSclCon), PPP_LOOP(pppFpPointLightModelSclCon2) },
    { PPP_FRAME(pppFpPointLightVsfScl), PPP_CREATE(pppFpPointLightVsfSclCon), PPP_LOOP(pppFpPointLightVsfSclCon2) },
    { PPP_FRAME(KeDirAngle_Step) },
    { PPP_FRAME(pppKeDrct), PPP_CREATE(pppKeDrctCon) },
    { PPP_AFTER_FRAME(pppPointMorphStep), PPP_CREATE(pppPointMorphInit), PPP_LOOP(pppPointMorphReset), PPP_DELETE(pppPointMorphFree) },
    { PPP_AFTER_FRAME(pppKeTkFadeDraw), PPP_CREATE(pppKeTkFadeCon), PPP_LOOP(pppKeTkFadeCon) },

    /* 78..111. Random offsets. */
    { PPP_FRAME(pppRandFloat) },
    { PPP_FRAME(pppRandUpFloat) },
    { PPP_FRAME(pppRandDownFloat) },
    { PPP_FRAME(pppRandChar) },
    { PPP_FRAME(pppRandUpChar) },
    { PPP_FRAME(pppRandDownChar) },
    { PPP_FRAME(pppRandShort) },
    { PPP_FRAME(pppRandUpShort) },
    { PPP_FRAME(pppRandDownShort) },
    { PPP_FRAME(pppRandInt) },
    { PPP_FRAME(pppRandUpInt) },
    { PPP_FRAME(pppRandDownInt) },
    { PPP_FRAME(pppRandFV) },
    { PPP_FRAME(pppRandUpFV) },
    { PPP_FRAME(pppRandDownFV) },
    { PPP_FRAME(pppRandIV) },
    { PPP_FRAME(pppRandUpIV) },
    { PPP_FRAME(pppRandDownIV) },
    { PPP_FRAME(pppRandCV) },
    { PPP_FRAME(pppRandUpCV) },
    { PPP_FRAME(pppRandDownCV) },
    { PPP_FRAME(pppRandHCV) },
    { PPP_FRAME(pppRandUpHCV) },
    { PPP_FRAME(pppRandDownHCV) },
    { PPP_FRAME(pppSRandFV) },
    { PPP_FRAME(pppSRandUpFV) },
    { PPP_FRAME(pppSRandDownFV) },
    { PPP_FRAME(pppSRandCV) },
    { PPP_FRAME(pppSRandUpCV) },
    { PPP_FRAME(pppSRandDownCV) },
    { PPP_FRAME(pppSRandHCV) },
    { PPP_FRAME(pppSRandUpHCV) },
    { PPP_FRAME(pppSRandDownHCV) },
    { { 0 } },

    /* 112..144. Transform and draw matrices. */
    { PPP_FRAME(pppKeMatSN), PPP_CREATE(pppKeMatSNCon) },
    { PPP_FRAME(pppMatrixXYZ) },
    { PPP_FRAME(pppMatrixLoop) },
    { PPP_FRAME(pppMatrixXYZ) },
    { PPP_FRAME(pppMatrixXZY) },
    { PPP_FRAME(pppMatrixYZX) },
    { PPP_FRAME(pppMatrixYXZ) },
    { PPP_FRAME(pppMatrixZXY) },
    { PPP_FRAME(pppMatrixZYX) },
    { PPP_FRAME(pppMatrixLoc) },
    { PPP_FRAME(pppMatrixScl) },
    { { 0 } },
    { PPP_FRAME(pppKeMatPht) },
    { PPP_FRAME(pppKeOfsMatXYZ) },
    { PPP_FRAME(pppMatrixParentLoc) },
    { PPP_FRAME(pppKeParMatR) },
    { PPP_FRAME(pppChrSclXYZMatrix) },
    { PPP_FRAME(pppChrSclXZMatrix) },
    { PPP_FRAME(pppChrSclYMatrix) },
    { PPP_FRAME(pppChrYSclXYZMatrix) },
    { PPP_FRAME(pppChrXSclXYZMatrix) },
    { PPP_AFTER_FRAME(pppDrawMatrix) },
    { PPP_AFTER_FRAME(pppDrawMatrixLoop) },
    { PPP_AFTER_FRAME(pppDrawMatrixFront) },
    { PPP_AFTER_FRAME(pppDrawMatrixNoRot) },
    { PPP_AFTER_FRAME(pppDrawMatrixWood), PPP_BEFORE_STEP(pppDrawMatrixWoodSta) },
    { PPP_AFTER_FRAME(pppKeDMatDraw) },
    { PPP_AFTER_FRAME(pppKeDMatFrDraw) },
    { PPP_AFTER_FRAME(pppKeDMatPhtDraw) },
    { PPP_AFTER_FRAME(pppKeDMatPhtFrDraw) },
    { PPP_AFTER_FRAME(pppKeZCrctDraw) },
    { PPP_AFTER_FRAME(pppKeZCrctShpDraw) },
    { PPP_AFTER_FRAME(pppDrawMatrixSclLoc) },

    /* 145..168. Paths, trails and models. */
    { PPP_FRAME(pppKeThPath), PPP_CREATE(pppKeThPathCon) },
    { PPP_FRAME(pppKeThPath), PPP_CREATE(pppKeThPathLeaveRadiusCon) },
    { PPP_FRAME(KeThAttr_Step), PPP_CREATE(KeThAttr_Con), PPP_LOOP(KeThAttr_Con) },
    { PPP_FRAME(pppKeTh), PPP_AFTER_FRAME(pppKeThDraw), PPP_CREATE(pppKeThCon), PPP_LOOP(pppKeThCon2), PPP_DELETE(pppKeThDes) },
    { PPP_AFTER_FRAME(pppNeiChrPointLightDraw), PPP_CREATE(pppNeiChrPointLightCon), PPP_DELETE(pppNeiChrPointLightDes) },
    { PPP_AFTER_FRAME(pppDrawMdlDraw) },
    { PPP_AFTER_FRAME(pppDrawMdlDraw) },
    { PPP_AFTER_FRAME(pppDrawMdlSemiDraw) },
    { PPP_AFTER_FRAME(pppDrawMdlTsDraw), PPP_CREATE(pppDrawMdlTsCon), PPP_LOOP(pppDrawMdlTsCon) },
    { PPP_AFTER_FRAME(pppDrawMdl2Draw) },
    { PPP_AFTER_FRAME(pppDrawMdlSemi2Draw) },
    { PPP_AFTER_FRAME(pppDrawMdlTs2Draw), PPP_CREATE(pppDrawMdlTs2Con), PPP_LOOP(pppDrawMdlTs2Con) },
    { PPP_AFTER_FRAME(pppDrawMdl3Draw) },
    { PPP_AFTER_FRAME(pppDrawMdlSemi3Draw) },
    { PPP_AFTER_FRAME(pppDrawMdlTs3Draw), PPP_CREATE(pppDrawMdlTs3Con), PPP_LOOP(pppDrawMdlTs3Con) },
    { PPP_AFTER_FRAME(pppDrawMdlSeaDraw), PPP_CREATE(pppDrawMdlSeaCon), PPP_LOOP(pppDrawMdlSeaCon2), PPP_DELETE(pppDrawMdlSeaDes) },
    { PPP_AFTER_FRAME(pppDrawMdlInfDraw), PPP_CREATE(pppDrawMdlInfCon), PPP_LOOP(pppDrawMdlInfCon2), PPP_DELETE(pppDrawMdlInfDes) },
    { PPP_AFTER_FRAME(pppDrawMdlPSimDraw), PPP_CREATE(pppDrawMdlPSimCon), PPP_LOOP(pppDrawMdlPSimCon2), PPP_DELETE(pppDrawMdlPSimDes) },
    { PPP_AFTER_FRAME(pppDrawMdlCameraDraw), PPP_CREATE(pppDrawMdlCameraCon), PPP_LOOP(pppDrawMdlCameraCon2), PPP_DELETE(pppDrawMdlCameraDes) },
    { PPP_AFTER_FRAME(pppDrawMdlLoopDraw), PPP_CREATE(pppDrawMdlLoopCon), PPP_LOOP(pppDrawMdlLoopCon2), PPP_DELETE(pppDrawMdlLoopDes) },
    { PPP_AFTER_FRAME(pppDrawMdlLoopZDraw), PPP_CREATE(pppDrawMdlLoopZCon), PPP_LOOP(pppDrawMdlLoopZCon2), PPP_DELETE(pppDrawMdlLoopZDes) },
    { PPP_AFTER_FRAME(pppDrawMdlLoopDisPosDraw), PPP_CREATE(pppDrawMdlLoopDisPosCon), PPP_LOOP(pppDrawMdlLoopDisPosCon2), PPP_DELETE(pppDrawMdlLoopDisPosDes) },
    { PPP_AFTER_FRAME(pppDrawMdlCameraLoopDraw), PPP_CREATE(pppDrawMdlCameraLoopCon), PPP_LOOP(pppDrawMdlCameraLoopCon2), PPP_DELETE(pppDrawMdlCameraLoopDes) },
    { PPP_AFTER_FRAME(pppDrawMdlRevDraw), PPP_CREATE(pppDrawMdlRevCon) },

    /* 169..189. Shapes, textures and point lighting. */
    { PPP_CLASS(pppDrawShape), PPP_CREATE(pppDrawShapeCon), PPP_LOOP(pppDrawShapeCon) },
    { PPP_CLASS(pppDrawShapeX), PPP_CREATE(pppDrawShapeXCon), PPP_LOOP(pppDrawShapeXCon) },
    { PPP_AFTER_FRAME(pppDrawShapeRevDraw), PPP_CREATE(pppDrawShapeRevCon), PPP_LOOP(pppDrawShapeRevCon) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldDraw), PPP_CREATE(pppDrawShapeFieldCon), PPP_DELETE(pppDrawShapeFieldDes) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldRevDraw), PPP_CREATE(pppDrawShapeFieldRevCon), PPP_DELETE(pppDrawShapeFieldRevDes) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldSpdDraw), PPP_CREATE(pppDrawShapeFieldSpdCon), PPP_DELETE(pppDrawShapeFieldSpdDes) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldGlobalDraw), PPP_CREATE(pppDrawShapeFieldGlobalCon), PPP_DELETE(pppDrawShapeFieldGlobalDes) },
    { PPP_AFTER_FRAME(pppDrawShapeFieldCameraDraw), PPP_CREATE(pppDrawShapeFieldCameraCon), PPP_DELETE(pppDrawShapeFieldCameraDes) },
    { PPP_AFTER_FRAME(pppDrawShapeCameraDisPosDraw), PPP_CREATE(pppDrawShapeCameraDisPosCon), PPP_DELETE(pppDrawShapeCameraDisPosDes) },
    { PPP_AFTER_FRAME(pppKeMdlBmpBuild), PPP_CREATE(pppKeMdlBmpCon), PPP_LOOP(pppKeMdlBmpCon2) },
    { PPP_AFTER_FRAME(pppRefract_Step), PPP_CREATE(pppRefract_Con), PPP_LOOP(pppRefract_Con2) },
    { PPP_AFTER_FRAME(pppTexFade_Step), PPP_CREATE(pppTexFade_Con), PPP_LOOP(pppTexFade_Con) },
    { PPP_AFTER_FRAME(pppTexFadeUv_Step), PPP_CREATE(pppTexFadeUv_Con), PPP_LOOP(pppTexFadeUv_Con) },
    { PPP_AFTER_FRAME(pppTexFadeFlag_Step), PPP_CREATE(pppTexFadeFlag_Con), PPP_LOOP(pppTexFadeFlag_Con) },
    { PPP_AFTER_FRAME(pppTexFadeFlagUv_Step), PPP_CREATE(pppTexFadeFlagUv_Con), PPP_LOOP(pppTexFadeFlagUv_Con) },
    { PPP_AFTER_FRAME(pppKeMdlTfd3Draw), PPP_CREATE(pppKeMdlTfd3Con), PPP_LOOP(pppKeMdlTfd3Con) },
    { PPP_AFTER_FRAME(pppKeMdlTfdUv3Draw), PPP_CREATE(pppKeMdlTfdUv3Con), PPP_LOOP(pppKeMdlTfdUv3Con) },
    { PPP_AFTER_FRAME(pppNeiDrawMdlPointLightDraw) },
    { PPP_AFTER_FRAME(pppNeiDrawMdlSemiPointLightDraw) },
    { PPP_AFTER_FRAME(pppNeiDrawMdlTsPointLightDraw), PPP_CREATE(pppNeiDrawMdlTsPointLightCon), PPP_LOOP(pppNeiDrawMdlTsPointLightCon) },
    { PPP_AFTER_FRAME(pppNeiDrawShapePointLightDraw), PPP_CREATE(pppNeiDrawShapePointLightCon), PPP_LOOP(pppNeiDrawShapePointLightCon) },

    /* 190..202. Trails, ribbons, sprites and filters. */
    { PPP_FRAME(KeShpTrail_Record), PPP_AFTER_FRAME(KeShpTrail_Draw), PPP_CREATE(KeShpTrail_Con) },
    { PPP_FRAME(pppKeShpTailX), PPP_AFTER_FRAME(pppKeShpTailXDraw), PPP_CREATE(pppKeShpTailXCon) },
    { PPP_FRAME(KeShpTrailGrad_Record), PPP_AFTER_FRAME(KeShpTrailGrad_Draw), PPP_CREATE(KeShpTrailGrad_Con) },
    { PPP_FRAME(pppKeShpTail2X), PPP_AFTER_FRAME(pppKeShpTail2XDraw), PPP_CREATE(pppKeShpTail2XCon) },
    { PPP_FRAME(KeShpRibbon_Step), PPP_AFTER_FRAME(KeShpRibbon_Draw), PPP_CREATE(KeShpRibbon_Con), PPP_LOOP(KeShpRibbon_Con2) },
    { PPP_FRAME(pppKeShpTail3X), PPP_AFTER_FRAME(pppKeShpTail3XDraw), PPP_CREATE(pppKeShpTail3XCon), PPP_LOOP(pppKeShpTail3XCon2) },
    { PPP_FRAME(pppKeShpTailPht), PPP_AFTER_FRAME(pppKeShpTailPhtDraw), PPP_CREATE(pppKeShpTailPhtCon), PPP_LOOP(pppKeShpTailPhtCon2) },
    { PPP_FRAME(KeStubProg_Step), PPP_AFTER_FRAME(KeStubProg_Draw), PPP_CREATE(KeStubProg_Con) },
    { PPP_FRAME(KeHaze_Step), PPP_AFTER_FRAME(KeHaze_Draw), PPP_CREATE(KeHaze_Con), PPP_LOOP(KeHaze_Con) },
    { PPP_AFTER_FRAME(pppDrawRainDraw), PPP_CREATE(pppDrawRainCon), PPP_DELETE(pppDrawRainDes) },
    { PPP_AFTER_FRAME(pppDrawSprite), PPP_CREATE(pppDrawSpriteCon), PPP_DELETE(pppDrawSpriteDes) },
    { PPP_AFTER_FRAME(pppDrawFilterDraw), PPP_CREATE(pppDrawFilterCon), PPP_LOOP(pppDrawFilterCon2), PPP_DELETE(pppDrawFilterDes) },
    { PPP_AFTER_FRAME(pppCallSlotCallback) },

    /* 203..211. Unused property numbers. */
    { { 0 } }, { { 0 } }, { { 0 } },
    { { 0 } }, { { 0 } }, { { 0 } },
    { { 0 } }, { { 0 } }, { { 0 } },

    /* 212..228. Child and point emitters. */
    { PPP_FRAME(pppSpawnChildAtOrigin), PPP_CREATE(pppSpawnChildAtOriginCon) },
    { PPP_FRAME(pppSpawnChildRadial), PPP_CREATE(pppSpawnChildRadialCon) },
    { PPP_FRAME(pppPointSpawnWorldStep), PPP_CREATE(pppPointSpawnWorldInit) },
    { PPP_FRAME(pppVertexApDisPos), PPP_CREATE(pppVertexApDisPosCon) },
    { PPP_FRAME(pppEmptyStep1) },
    { PPP_FRAME(pppEmptyStep2) },
    { PPP_FRAME(pppPointSpawnLocalStep), PPP_CREATE(pppPointSpawnLocalInit), PPP_LOOP(pppPointSpawnLocalInit) },
    { PPP_FRAME(pppPointSpawnIndexStep), PPP_CREATE(pppPointSpawnIndexInit), PPP_LOOP(pppPointSpawnIndexInit) },
    { PPP_FRAME(KeBornPtPaired_Step), PPP_CREATE(KeBornPtPaired_Con) },
    { PPP_FRAME(KeBornPtDir_Step), PPP_CREATE(KeBornPtDir_Con) },
    { PPP_FRAME(KeBornPtOri_Step), PPP_CREATE(KeBornPtOri_Con) },
    { PPP_FRAME(KeBornPtNrm_Step), PPP_CREATE(KeBornPtNrm_Con) },
    { PPP_FRAME(KeBornPtDirTimed_Step), PPP_CREATE(KeBornPtDirTimed_Con) },
    { PPP_FRAME(KeBornPtOriTimed_Step), PPP_CREATE(KeBornPtOriTimed_Con) },
    { PPP_FRAME(pppKeBornPtCmpl), PPP_CREATE(pppKeBornPtCmplCon) },
    { PPP_FRAME(pppKeHitBornStep), PPP_CREATE(pppKeHitBornCon) },
    { PPP_FRAME(KeThBPTail_Step), PPP_CREATE(KeThBPTail_Con) },

    /* 229..246. Lens and frame effects, then empty programs. */
    { PPP_FRAME(KeLnsLens_DeltaStep), PPP_CREATE(KeLnsLens_DeltaCon), PPP_LOOP(KeLnsLens_DeltaCon) },
    { PPP_AFTER_FRAME(pppKeLnsLpDraw), PPP_CREATE(pppKeLnsLpCon), PPP_LOOP(pppKeLnsLpCon2) },
    { PPP_AFTER_FRAME(pppKeLnsLpTDraw), PPP_CREATE(pppKeLnsLpTCon), PPP_LOOP(pppKeLnsLpTCon2), PPP_DELETE(pppKeLnsLpTDes) },
    { PPP_AFTER_FRAME(KeLnsAttach_Step), PPP_CREATE(KeLnsAttach_Con) },
    { PPP_AFTER_FRAME(KeLnsLine_Step), PPP_CREATE(KeLnsLine_Con) },
    { PPP_AFTER_FRAME(KeLnsStretch_Step), PPP_CREATE(KeLnsStretch_Con) },
    { PPP_AFTER_FRAME(KeLnsScale_Step), PPP_CREATE(KeLnsScale_Con) },
    { PPP_AFTER_FRAME(KeLnsAttachOt_Update), PPP_CREATE(KeLnsAttachOt_Con), PPP_DELETE(KeLnsAttachOt_Des) },
    { PPP_AFTER_FRAME(KeLnsLineOt_Update), PPP_CREATE(KeLnsLineOt_Con), PPP_DELETE(KeLnsLineOt_Des) },
    { PPP_AFTER_FRAME(KeLnsStretchOt_Update), PPP_CREATE(KeLnsStretchOt_Con), PPP_DELETE(KeLnsStretchOt_Des) },
    { PPP_AFTER_FRAME(KeLnsScaleOt_Update), PPP_CREATE(KeLnsScaleOt_Con), PPP_DELETE(KeLnsScaleOt_Des) },
    { PPP_AFTER_STEP(pppFrameSpriteQueue) },
    { PPP_FRAME(pppFrameSpriteSend) },
    { { 0 } },
    { PPP_FRAME(pppEmptyProg1_Step), PPP_CREATE(pppEmptyProg1_Con), PPP_DELETE(pppEmptyProg1_Des) },
    { PPP_FRAME(pppEmptyProg2_Step), PPP_CREATE(pppEmptyProg2_Con), PPP_DELETE(pppEmptyProg2_Des) },
    { PPP_FRAME(pppEmptyProg3_Step) },
    { PPP_FRAME(pppEmptyProg4_Step), PPP_CREATE(pppEmptyProg4_Con) },
};
#endif

#ifndef FFX_PARTIAL_EE
/* pppOtListInit sets up the list head, including the frame counter at +0xe. */
ObjTable g_pppOtList PAL_DATA("ppp_ot_head") = { 0 };
#endif
