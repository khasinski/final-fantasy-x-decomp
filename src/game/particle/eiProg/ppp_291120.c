/* tu_313 0x291120-0x2931b0: medium; ~ppp (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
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
    Vec4 *matrix = base->m10;
    s32 *slots = PROPERTY_SLOTS(ctx);
    s32 scaleOffset = slots[2] + sizeof(ScriptWork);
    s32 workOffset = slots[0] + sizeof(ScriptWork);
    s32 angleOffset = slots[1] + sizeof(ScriptWork);
    Vec4 *scale;
    KeOfsPtWork *work;
    Vec4 *row;
    float zero;
    float one;
    Vec4 *offset;
    Vec4 *sum;
    Vec4 *center;

    scale = (Vec4 *)((char *)base + scaleOffset);
    work = (KeOfsPtWork *)((char *)base + workOffset);
    __asm__("" : "+r"(angleOffset) : "r"(scale), "r"(work)); /* DEBT(ORDER): finish resolving the pivot first. */
    pppGetRotMatrixXYZ(matrix, (s32 *)((char *)base + angleOffset));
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
    u16 drawId;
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
        color->vec.x = func_002EC440(func_002EBC70(func_002ED038(channels->channel[0]), 1.0 / PARTICLE_LIGHT_ONE)); \
        color->vec.y = func_002EC440(func_002EBC70(func_002ED038(channels->channel[1]), 1.0 / PARTICLE_LIGHT_ONE)); \
        color->vec.z = func_002EC440(func_002EBC70(func_002ED038(channels->channel[2]), 1.0 / PARTICLE_LIGHT_ONE)); \
        color->vec.w = func_002EC440(func_002EBC70(func_002ED038(channels->channel[3]), 1.0 / PARTICLE_LIGHT_ONE)); \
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
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    idx = param->lights.levels.classIndex;
    if (idx != SCRIPT_CLASS_NONE) {
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = func_002EC338(func_002EBC70(func_002ED038(p->light.value), 128.0));
        draw.baseLevel = func_002EC338(func_002EBC70(func_002ED038(p->base.value), 128.0));
        pppNeiMdlLightSetup(&g_pppLightPositions.rows[0], &g_pppLightColors.rows[0], &param->lights.light[0]);
        pppNeiMdlLightSetup(&g_pppLightPositions.rows[1], &g_pppLightColors.rows[1], &param->lights.light[1]);
        pppNeiMdlLightSetup(&g_pppLightPositions.rows[2], &g_pppLightColors.rows[2], &param->lights.light[2]);
        pppNeiMdlLightSetup(&g_pppLightPositions.rows[3], &g_pppLightColors.rows[3], &param->lights.light[3]);
    }
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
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
    draw.x0A = 0;
    draw.drawId = param->drawId;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    idx = param->lights.levels.classIndex;
    if (idx != SCRIPT_CLASS_NONE) {
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = func_002EC338(func_002EBC70(func_002ED038(p->light.value), 128.0));
        draw.baseLevel = func_002EC338(func_002EBC70(func_002ED038(p->base.value), 128.0));
        pppNeiMdlSemiLightSetup(&g_pppLightPositions.rows[0], &g_pppLightColors.rows[0], &param->lights.light[0]);
        pppNeiMdlSemiLightSetup(&g_pppLightPositions.rows[1], &g_pppLightColors.rows[1], &param->lights.light[1]);
        pppNeiMdlSemiLightSetup(&g_pppLightPositions.rows[2], &g_pppLightColors.rows[2], &param->lights.light[2]);
        pppNeiMdlSemiLightSetup(&g_pppLightPositions.rows[3], &g_pppLightColors.rows[3], &param->lights.light[3]);
    }
    draw.textureOffsets.packed = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->m50;
    draw.secondMatrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->m10;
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
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.specular = ppvMng->specular;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    idx = param->lights.levels.classIndex;
    if (idx != SCRIPT_CLASS_NONE) {
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = func_002EC338(func_002EBC70(func_002ED038(p->light.value), 128.0));
        draw.baseLevel = func_002EC338(func_002EBC70(func_002ED038(p->base.value), 128.0));
        pppNeiMdlTsLightSetup(&g_pppLightPositions.rows[0], &g_pppLightColors.rows[0], &param->lights.light[0]);
        pppNeiMdlTsLightSetup(&g_pppLightPositions.rows[1], &g_pppLightColors.rows[1], &param->lights.light[1]);
        pppNeiMdlTsLightSetup(&g_pppLightPositions.rows[2], &g_pppLightColors.rows[2], &param->lights.light[2]);
        pppNeiMdlTsLightSetup(&g_pppLightPositions.rows[3], &g_pppLightColors.rows[3], &param->lights.light[3]);
    }
    draw.workBuffer = g_SgPacketPtr;
    draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.uv.offset.u = (s32)(work->u * 65536.0f);
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.uv.offset.v = (s32)(work->v * 65536.0f);
    draw.localMatrix = base->m10;
    draw.packet = g_pppPacketPtr;
    draw.textureOffsets.packed = 0;
    draw.x40 = 0;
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
    __asm__ volatile("lqc2     $vf9, 0(%1)\n"
                     "lqc2     $vf10, 0(%2)\n"
                     "vsub.xyz $vf10, $vf10, $vf9\n"
                     "vmul.xyz $vf10, $vf10, $vf10\n"
                     "vaddy.x  $vf10, $vf10, $vf10y\n"
                     "vaddz.x  $vf10, $vf10, $vf10z\n"
                     "vsqrt    Q, $vf10x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf10, $vf0, Q\n"
                     "qmfc2.ni %0, $vf10"
                     : "=r"(dist)
                     : "r"(&pos), "r"(objectPosition)
                     : "memory");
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
    ShapeDrawWork shapeWork;
    V2Vec4 col;
    ParticleFrameCursor *w = SLOT_WORK(ParticleFrameCursor, base, ctx, 0);
    ParticleLightColor *colSrc = SLOT_WORK(ParticleLightColor, base, ctx, 1);
    ShapeAnimation *hdr;
    ShapeFrame *key;

    if (param->shape == 0xFFFF) {
        return;
    }

    {
        u32 idx = param->lights.levels.classIndex;
        if (idx != SCRIPT_CLASS_NONE) {
            LightLevels *ref = scriptWorkRef(&param->lights.levels);
            u32 lightLevel = (u8)(u32)(ref->light.value * 128.0);
            u32 baseLevel = (u8)(u32)(ref->base.value * 128.0);
            s32 c;
            T6_ColMgr *mng;

            col.q = 0;
            pppNeiPointLightAdd(base, &param->lights.light[0], col.f);
            pppNeiPointLightAdd(base, &param->lights.light[1], col.f);
            pppNeiPointLightAdd(base, &param->lights.light[2], col.f);
            pppNeiPointLightAdd(base, &param->lights.light[3], col.f);

            mng = ppvMng;
            c = ((colSrc->channel[0] * (s32)baseLevel) >> 7) + (s32)col.f[0] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            shapeWork.draw.color.channel[0] = (c * mng->scale[0]) >> 19;
            c = ((colSrc->channel[1] * (s32)baseLevel) >> 7) + (s32)col.f[1] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            shapeWork.draw.color.channel[1] = (c * mng->scale[1]) >> 19;
            c = ((colSrc->channel[2] * (s32)baseLevel) >> 7) + (s32)col.f[2] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            shapeWork.draw.color.channel[2] = (c * mng->scale[2]) >> 19;
            c = ((colSrc->channel[3] * (s32)baseLevel) >> 7) + (s32)col.f[3] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            shapeWork.draw.color.channel[3] = (c * mng->scale[3]) >> 19;
        } else {
            MMI_MUL_COLOR(shapeWork.draw.color.channel, colSrc, ppvMng->scale);
        }
    }

    {
        DISC_WORD(ShapeAnimation) *entry = g_PppCurrentHeapMgr->tbl + param->shape;
        s32 ofs;
        shapeWork.draw.field18 = 0;
        *(u64 *)&shapeWork.draw.params = 0; /* DEBT(CAST): preserve the single doubleword clear after the matrix store. */
        shapeWork.draw.matrix = shapeWork.draw.secondMatrix = base->m50;
        shapeWork.draw.flags = 0x80;
        hdr = DISC_PTR(ShapeAnimation, *entry);
        key = &hdr->frames[w->frame.word];
        ofs = key->offset;
        shapeWork.draw.packet = g_pppPacketPtr;
        g_pppPacketPtr = op_shape_draw(shapePacketAt(hdr, ofs), &shapeWork.draw);
    }
    if (g_pppUpdatePaused == 0) {
        w->elapsed += param->step;
        if (w->elapsed >= key->duration) {
            u16 prev;
            w->elapsed -= key->duration;
            prev = w->frame.word;
            w->frame.word++;
            if (w->frame.word >= hdr->packetCount) {
                if (key->flags & 0x80) {
                    w->frame.word = 0;
                    w->elapsed = 0;
                } else {
                    w->frame.word = prev;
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
            work->lightLevel = func_002EC338(func_002EBC70(func_002ED038(levels->light.value), 128.0));
            work->baseLevel = func_002EC338(func_002EBC70(func_002ED038(levels->base.value), 128.0));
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

void func_00293158(void *unused1, void *unused2) {
}

void func_00293160(void *unused1, void *unused2) {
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

void *func_002931A0(void) {
    return D_00370918;
}
