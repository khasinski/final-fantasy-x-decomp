/* tu_303 0x27bc40-0x27ed88: low; unk_27BC40 (config/tu_map.tsv) */
/* Three groups of particle callbacks. Two draw a model with a scrolling texture; when the object loops, the texture
 * keeps its position and only its speed is cleared. One builds a scaled and shifted screen matrix. Two are emitters
 * of animated 2D shapes: FieldSpd moves all particles of the same age with the speed recorded from the key, while
 * FieldGlobal gives its particles a world position and direction at birth: they no longer follow the effect. */
#include "common.h"
#include "vu0.h"
#include "ffx/model_draw.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_scroll.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"

void pppDrawMdlLoopZInit(const ParticleScrollKey *s, ParticleScrollWork *d) {
    PARTICLE_START_SCROLL(d, s);
}

void pppDrawMdlLoopZCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleScrollWork *w = SLOT_WORK(ParticleScrollWork, base, ctx, 2);

    w->src = 0;
}

void pppDrawMdlLoopZCon2(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleScrollWork *w = SLOT_WORK(ParticleScrollWork, base, ctx, 2);

    PARTICLE_STOP_SCROLL(w);
}

void pppDrawMdlLoopZDes(void) {
}



void pppDrawMdlLoopZDraw(ScriptWork *base, const ParticleScrollKey *k, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16] __attribute__((aligned(16)));
    ParticleScrollWork *w;
    OmdH *mdl;

    w = SLOT_WORK(ParticleScrollWork, base, ctx, 2);
    if (k->motion.resIdx == 0xFFFF) {
        return;
    }
    mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->motion.resIdx].shape);
    if (w->src == 0) {
        pppDrawMdlLoopZInit(k, w);
    }
    if (g_pppUpdatePaused == 0) {
        ADVANCE_PARTICLE_UV(w, &k->motion, base);
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    draw.flags = 0;
    if (k->flags & 2) {
        draw.flags = 4;
    } else if (k->flags & 1) {
        draw.flags = 0x80;
    }
    if (!(mdl->flag & 1)) {
        draw.flags |= 8;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    if (k->enable200 != 0) {
        draw.flags |= 0x200;
    }
    if (k->enable100 != 0) {
        draw.flags |= 0x100;
    }
    if (k->useMatrix != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
        draw.viewMatrix = mat;
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->matrix);
    } else {
        draw.viewMatrix = 0;
    }
    draw.workBuffer = g_SgPacketPtr;
    if (k->alphaBlend.low == 0xFF) {
        draw.alphaBlend = omdAlphaBlend(mdl);
    } else {
        draw.alphaBlend = k->alphaBlend.value;
    }
    draw.unused0A = 0;
    draw.textureOffsets.packed = 0;
    draw.uv.offset.u = (s32)(w->uv.u * 65536.0f);
    draw.uv.offset.v = (s32)(w->uv.v * 65536.0f);
    if (k->useExtraWork != 0) {
        draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 3);
    } else {
        draw.secondMatrix = 0;
    }
    draw.matrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = base->matrix;
    draw.packet = g_pppPacketPtr;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.specular = 0;
    draw.drawParams = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppDrawMdlLoopDisPosInit(const ParticleScrollKey *s, ParticleScrollWork *d) {
    PARTICLE_START_SCROLL(d, s);
}

void pppDrawMdlLoopDisPosCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleScrollWork *w = SLOT_WORK(ParticleScrollWork, base, ctx, 2);

    w->src = 0;
}

void pppDrawMdlLoopDisPosCon2(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleScrollWork *w = SLOT_WORK(ParticleScrollWork, base, ctx, 2);

    PARTICLE_STOP_SCROLL(w);
}

void pppDrawMdlLoopDisPosDes(void) {
}

extern u8 g_pppWorldTranslation[];

void pppDrawMdlLoopDisPosDraw(ScriptWork *base, const ParticleScrollKey *k, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat0[16] __attribute__((aligned(16)));
    float mat1[16] __attribute__((aligned(16)));
    float mat2[16] __attribute__((aligned(16)));
    float mat3[16] __attribute__((aligned(16)));
    ParticleScrollWork *w;
    OmdH *mdl;

    w = SLOT_WORK(ParticleScrollWork, base, ctx, 2);
    if (k->motion.resIdx == 0xFFFF) {
        return;
    }
    mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->motion.resIdx].shape);
    if (w->src == 0) {
        pppDrawMdlLoopDisPosInit(k, w);
    }
    if (g_pppUpdatePaused == 0) {
        ADVANCE_PARTICLE_UV(w, &k->motion, base);
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    sceVu0UnitMatrix(mat2);
    sceVu0CopyVector(&mat2[12], g_pppWorldTranslation);
    mat2[12] = -mat2[12];
    mat2[13] = -mat2[13];
    mat2[14] = -mat2[14];
    sceVu0MulMatrix(mat0, mat2, base->matrix);
    sceVu0MulMatrix(mat1, g_pppWorldScreenMatrix, mat0);
    draw.flags = 0;
    if (k->flags & 2) {
        draw.flags = 4;
    } else if (k->flags & 1) {
        draw.flags = 0x80;
    }
    if (!(mdl->flag & 1)) {
        draw.flags |= 8;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    if (k->enable200 != 0) {
        draw.flags |= 0x200;
    }
    if (k->enable100 != 0) {
        draw.flags |= 0x100;
    }
    if (k->useMatrix != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
        draw.viewMatrix = mat3;
        sceVu0MulMatrix(mat3, g_pppWorldViewMatrix, mat0);
    } else {
        draw.viewMatrix = 0;
    }
    draw.workBuffer = g_SgPacketPtr;
    if (k->alphaBlend.low == 0xFF) {
        draw.alphaBlend = omdAlphaBlend(mdl);
    } else {
        draw.alphaBlend = k->alphaBlend.value;
    }
    draw.unused0A = 0;
    draw.textureOffsets.packed = 0;
    draw.uv.offset.u = (s32)(w->uv.u * 65536.0f);
    draw.uv.offset.v = (s32)(w->uv.v * 65536.0f);
    if (k->useExtraWork != 0) {
        draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 3);
    } else {
        draw.secondMatrix = 0;
    }
    draw.matrix = mat1;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = mat0;
    draw.packet = g_pppPacketPtr;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.specular = 0;
    draw.drawParams = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

/* One emitter samples velocity by age. The extended form integrates
 * acceleration in each particle and shifts the draw parameters by 0x10. */
typedef struct ParticleTrackKey {
    u32 frame, id;
    int count;
    ParticleSpeed speed;
    float spread[4];
    u8 spreadMode;
    u8 pad21[0x1F];
    Vec4 velocity;
    float velocityRange[4];
    Vec4 scale;
    float scaleRange[4];
    Vec4 scaleStep, scaleAccel;
    float rotationRange[4];
    ParticleDrawKey draw;
} ParticleTrackKey;

typedef struct ParticleAccelKey {
    u32 frame, id;
    int count;
    ParticleSpeed speed;
    float spread[4];
    u8 spreadMode;
    u8 pad21[0x1F];
    Vec4 velocity;
    float velocityRange[4];
    Vec4 acceleration;
    Vec4 scale;
    float scaleRange[4];
    Vec4 scaleStep, scaleAccel;
    float rotationRange[4];
    ParticleDrawKey draw;
} ParticleAccelKey;

typedef struct ParticleTrackWork {
    float matrix[4][4];
    Particle *parts;
    void *aux;
    int delay;
    u32 next;
    ParticleColor16 *colors;
    Vec4 *velocities;
    u32 nrec;
    int done;
} ParticleTrackWork;

typedef struct ParticleAccelWork {
    float matrix[4][4];
    ParticleExt *parts;
    int delay;
    u32 next;
    ParticleColor16 *colors;
    u32 nrec;
    int done;
} ParticleAccelWork;

int pppDrawShapeFieldSpdAlloc(ScriptWork *o, ParticleTrackKey *k, T6_PrEnt *ctx)
{
    ParticleTrackWork *s = SLOT_WORK(ParticleTrackWork, o, ctx, 0);

    s->parts = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, k->count * sizeof(*s->parts));
    if (s->parts == 0) {
        return 0;
    }
    memset(s->parts, 0, k->count * sizeof(*s->parts));
    s->aux = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, 0xC);
    if (s->aux == 0) {
        return 0;
    }
    s->colors = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->nrec * sizeof(*s->colors));
    if (s->colors == 0) {
        return 0;
    }
    memset(s->colors, 0, s->nrec * sizeof(*s->colors));
    s->velocities = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->nrec * sizeof(*s->velocities));
    if (s->velocities == 0) {
        return 0;
    }
    memset(s->velocities, 0, s->nrec * sizeof(*s->velocities));
    return 1;
}

void pppDrawShapeFieldSpdCon(ScriptWork *o, T6_PrEnt *ctx)
{
    T6_PrDef *def = o->cls->def;
    ParticleTrackWork *s = SLOT_WORK(ParticleTrackWork, o, ctx, 0);

    sceVu0UnitMatrix(s->matrix);
    s->delay = 0;
    s->parts = 0;
    s->next = 0;
    s->nrec = (def->endTime - def->startTime) / 4096 + 1;
    s->aux = 0;
    s->colors = 0;
    s->velocities = 0;
    s->done = 0;
}

void pppDrawShapeFieldSpdDes(ScriptWork *o, T6_PrEnt *ctx)
{
    ParticleTrackWork *s = SLOT_WORK(ParticleTrackWork, o, ctx, 0);

    if (s->parts != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->parts);
        s->parts = 0;
    }
    pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->aux);
    if (s->colors != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->colors);
        s->colors = 0;
    }
    if (s->velocities != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->velocities);
        s->velocities = 0;
    }
}

void pppDrawShapeFieldSpdEmit(ScriptWork *, ParticleTrackKey *, T6_PrEnt *);
void pppDrawShapeFieldSpdRender(ScriptWork *, ParticleTrackKey *, T6_PrEnt *, ParticleTrackWork *);
void pppDrawShapeFieldSpdStep(ParticleTrackKey *, ParticleTrackWork *);

void pppDrawShapeFieldSpdDraw(ScriptWork *o, ParticleTrackKey *k, T6_PrEnt *ctx)
{
    ParticleTrackWork *s = SLOT_WORK(ParticleTrackWork, o, ctx, 0);
    T6_PrDef *def = o->cls->def;
    ParticleColor16 *src;
    Particle *p;
    int t;
    int i;
    int n;

    if (k->id == 0xFFFF) {
        return;
    }
    if (g_PppCurrentHeapMgr->tbl[k->id] == 0) {
        return;
    }
    if (s->parts == 0 && !pppDrawShapeFieldSpdAlloc(o, k, ctx)) {
        return;
    }
    t = o->frameTime;
    n = t / 4096;
    if (s->done == 0 && (u32)n < s->nrec) {
        src = SLOT_WORK(ParticleColor16, o, ctx, 1);
        s->velocities[n].x = k->velocity.x;
        s->colors[n].channel[0] = src->channel[0];
        s->velocities[n].y = k->velocity.y;
        s->colors[n].channel[1] = src->channel[1];
        s->velocities[n].z = k->velocity.z;
        s->colors[n].channel[2] = src->channel[2];
        s->velocities[n].w = 0.0f;
        s->colors[n].channel[3] = src->channel[3];
    }
    if (t >= def->endTime - 0x1000) {
        p = s->parts;
        n = k->count;
        for (i = 0; i < n; i++, p++) {
            if (p->flags & 1) {
                break;
            }
        }
        if (i < n) {
            o->frameTime = t - 0x1000;
        }
        s->done = 1;
    }
    if (g_pppUpdatePaused == 0 && ppvMng->stopMode == PPP_STOP_NONE) {
        pppDrawShapeFieldSpdEmit(o, k, ctx);
    }
    pppDrawShapeFieldSpdRender(o, k, ctx, s);
    if (g_pppUpdatePaused == 0) {
        pppDrawShapeFieldSpdStep(k, s);
    }
}

void pppDrawShapeFieldSpdPacketDraw(ParticleGifPacket *packet) {
    prcPacketDataDraw(packet);
}

extern void op_rot_m_z(void *, void *, float);

void pppShapeFieldSpdInitParticle(Particle *p, ParticleTrackKey *k, ParticleTrackWork *s)
{
    p->time = 0;
    p->frame = 0;
    p->age = 0;
    p->flags |= 1;
    VU0_STORE_UNIT_W(&p->position);
    p->vel.x = k->velocity.x;
    p->vel.y = k->velocity.y;
    p->vel.z = k->velocity.z;
    p->vel.w = 0.0f;
    KeVecAddRandom(&p->vel.x, k->velocityRange, 0);
    p->scale.x = k->scale.x;
    p->scale.y = k->scale.y;
    p->scale.z = k->scale.z;
    p->scale.w = 0.0f;
    KeVecScaleRandom(&p->scale.x, k->scaleRange, 0);
    p->scaleStep.x = k->scaleStep.x;
    p->scaleStep.y = k->scaleStep.y;
    p->scaleStep.z = k->scaleStep.z;
    p->scaleStep.w = 0.0f;
    VU0_STORE_UNIT_W(&p->rotation);
    KeVecAddRandom(&p->rotation.x, k->rotationRange, 0);
    sceVu0UnitMatrix(p->transform);
    op_rot_m_z(p->transform, p->transform, p->rotation.z * 4096.0f / 360.0f);
}

void pppDrawShapeFieldSpdEmit(ScriptWork *o, ParticleTrackKey *k, T6_PrEnt *ctx)
{
    ParticleTrackWork *s = SLOT_WORK(ParticleTrackWork, o, ctx, 0);
    int i;

    if (s->delay != 0) {
        s->delay--;
        return;
    }
    for (i = 0; i < k->draw.burst; i++) {
        Particle *p = &s->parts[s->next];
        u32 idx;
        pppShapeFieldSpdInitParticle(p, k, s);
        VU0_STORE_UNIT_W(&p->position);
        KeVecAddRandom(&p->position.x, k->spread, k->spreadMode);
        idx = s->next + 1;
        s->next = idx;
        if (idx >= (u32)k->count) {
            s->next = 0;
        }
    }
    s->delay = k->draw.interval - 1;
}


void pppDrawShapeFieldSpdRender(ScriptWork *o, ParticleTrackKey *k, T6_PrEnt *ctx, ParticleTrackWork *s)
{
    ShapeDrawWork shapeWork;
    float m30[4][4] __attribute__((aligned(16)));
    float m70[4][4] __attribute__((aligned(16)));
    float mB0[4][4] __attribute__((aligned(16)));
    float mF0[4][4] __attribute__((aligned(16)));
    float m130[4][4] __attribute__((aligned(16)));
    float m170[4][4] __attribute__((aligned(16)));
    float m1B0[4][4] __attribute__((aligned(16)));
    float m1F0[4][4] __attribute__((aligned(16)));
    DISC_WORD(ShapeAnimation) *entry;
    OpShapePacket *shape;
    ShapeAnimation *data;
    Particle *part;
    float *w;
    s32 n;
    s32 i;
    float zero;

    if (k->id == 0xFFFF) {
        return;
    }
    entry = g_PppCurrentHeapMgr->tbl + k->id;
    shapeWork.draw.flags = 0;
    if (k->draw.flag800 != 0) {
        shapeWork.draw.flags = 0x800;
    }
    if (k->draw.flag400 != 0) {
        shapeWork.draw.flags |= 0x400;
    }
    if (k->draw.secondMatrix != 0) {
        shapeWork.draw.secondMatrix = m70;
    } else {
        shapeWork.draw.secondMatrix = 0;
    }
    shapeWork.draw.field18 = 0;
    data = DISC_PTR(ShapeAnimation, *entry);
    zero = 0.0f;
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
    shapeWork.draw.matrix = m30;
    sceVu0CopyMatrix(mF0, g_pppCameraMatrix);
    mF0[3][2] = zero;
    mF0[3][1] = zero;
    mF0[3][0] = zero;
    sceVu0InversMatrix(mF0, mF0);
    sceVu0CopyMatrix(m170, g_pppWorldMatrix);
    sceVu0Normalize(m170[0], m170[0]);
    sceVu0Normalize(m170[1], m170[1]);
    sceVu0Normalize(m170[2], m170[2]);
    m170[3][2] = zero;
    m170[3][1] = zero;
    m170[3][0] = zero;
    sceVu0InversMatrix(m170, m170);
    sceVu0MulMatrix(mF0, m170, mF0);
    sceVu0UnitMatrix(m170);
    if (k->draw.local.scale.x != zero || k->draw.local.scale.y != zero || k->draw.local.scale.z != zero) {
        m170[0][0] = k->draw.local.scale.x;
        m170[1][1] = k->draw.local.scale.y;
        m170[2][2] = k->draw.local.scale.z;
    } else {
        m170[2][2] = 1.0f;
        m170[1][1] = 1.0f;
        m170[0][0] = 1.0f;
    }
    m170[3][0] = k->draw.local.translation.x;
    m170[3][1] = k->draw.local.translation.y;
    m170[3][2] = k->draw.local.translation.z;
    sceVu0UnitMatrix(m130);
    VU0_MUL_MATRIX(m1B0, g_pppScreenMatrix, g_pppCameraMatrix);
    VU0_MUL_MATRIX(m1F0, m1B0, g_pppWorldMatrix);
    part = s->parts;
    w = SLOT_WORK(float, o, ctx, 2);
    n = k->count;
    for (i = 0; i < n; i++, part++) {
        if (part->flags & 1) {
            shape = shapePacketAt(data, (part->frame + data->frames)->offset);
            MMI_MUL_COLOR(SHAPE_RGBA(shapeWork.draw), &s->colors[part->age], ppvMng->scale);
            sceVu0UnitMatrix(mB0);
            mB0[0][0] = part->scale.x;
            mB0[1][1] = part->scale.y;
            mB0[2][2] = part->scale.z;
            VU0_MUL_MATRIX(mB0, part->transform, mB0);
            m130[3][0] = part->position.x + w[0];
            m130[3][1] = part->position.y + w[1];
            m130[3][2] = part->position.z + w[2];
            VU0_MUL_MATRIX(m30, mF0, mB0);
            VU0_MUL_MATRIX(m30, m130, m30);
            VU0_MUL_MATRIX(m30, m1F0, m30);
            if (k->draw.secondMatrix != 0) {
                VU0_MUL_MATRIX(m70, mF0, mB0);
                switch (k->draw.local.mode) {
                case 0:
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, m1F0, m70);
                    break;
                case 1:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, g_pppWorldMatrix, m70);
                    VU0_MUL_MATRIX(m70, g_pppCameraMatrix, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, g_pppScreenMatrix, m70);
                    break;
                case 2:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, g_pppWorldMatrix, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m1B0, m70);
                    break;
                }
            }
            shapeWork.draw.packet = g_pppPacketPtr;
            g_pppPacketPtr = op_shape_draw(shape, &shapeWork.draw);
        }
    }
}


void pppDrawShapeFieldSpdStep(ParticleTrackKey *e, ParticleTrackWork *o)
{
    ShapeAnimation *anim = DISC_PTR(ShapeAnimation, g_PppCurrentHeapMgr->tbl[e->id]);
    Particle *p = o->parts;
    ShapeFrame *k;
    int i;
    u16 f;
    int n = e->count;

    for (i = 0; i < n; i++, p++) {
        if (p->flags & 1) {
            k = &anim->frames[p->frame];
            sceVu0AddVector(&p->position, &p->position, &o->velocities[p->age]);
            p->scaleStep.x += e->scaleAccel.x;
            p->scaleStep.y += e->scaleAccel.y;
            p->scaleStep.z += e->scaleAccel.z;
            p->scale.x += p->scaleStep.x;
            p->scale.y += p->scaleStep.y;
            p->scale.z += p->scaleStep.z;
            p->time += e->speed.h;
            if (p->time >= k->duration) {
                p->time -= k->duration;
                f = p->frame;
                if (++p->frame >= anim->packetCount) {
                    if (k->flags & 0x80) {
                        p->frame = 0;
                    } else {
                        p->frame = f;
                    }
                    p->time = 0;
                }
            }
            p->age++;
            if (p->age >= o->nrec) {
                p->flags &= ~1;
            }
        }
    }
}

typedef struct ParticleTransformKey {
    u8 pad0[0x10];
    ParticleTransform local;
} ParticleTransformKey;

void pppDrawMatrixSclLoc(ScriptWork *o, ParticleTransformKey *k, T6_PrEnt *ctx)
{
    float m[4][4];
    T6_ColMgr *mng = ppvMng;
    void *dst = SLOT_WORK(void, o, ctx, 0);
    float *cam;

    sceVu0ScaleVector(m[0], &o->matrix[0], k->local.scale.x);
    sceVu0ScaleVector(m[1], &o->matrix[1], k->local.scale.y);
    sceVu0ScaleVector(m[2], &o->matrix[2], k->local.scale.z);
    cam = (float *)g_pppWorldMatrix;
    m[3][0] = o->position.vector.x - cam[12];
    m[3][1] = o->position.vector.y - cam[13];
    m[3][2] = o->position.vector.z - cam[14];
    m[3][3] = 1.0f;
    switch (k->local.mode) {
    case 0:
        m[3][0] += k->local.translation.x;
        m[3][1] += k->local.translation.y;
        m[3][2] += k->local.translation.z;
        sceVu0MulMatrix(m, g_pppWorldViewMatrix, m);
        break;
    case 1:
        sceVu0MulMatrix(m, g_pppWorldViewMatrix, m);
        m[3][0] += k->local.translation.x;
        m[3][1] += k->local.translation.y;
        m[3][2] += k->local.translation.z;
        break;
    case 2:
        sceVu0MulMatrix(m, cam, m);
        m[3][0] += k->local.translation.x * mng->pose.scale[0];
        m[3][1] += k->local.translation.y * mng->pose.scale[1];
        m[3][2] += k->local.translation.z * mng->pose.scale[2];
        sceVu0MulMatrix(m, g_pppCameraMatrix, m);
        break;
    }
    sceVu0MulMatrix(dst, g_pppScreenMatrix, m);
}

int pppDrawShapeFieldGlobalAlloc(ScriptWork *o, ParticleAccelKey *k, T6_PrEnt *ctx)
{
    ParticleAccelWork *s = SLOT_WORK(ParticleAccelWork, o, ctx, 0);

    s->parts = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, k->count * sizeof(*s->parts));
    if (s->parts == 0) {
        return 0;
    }
    memset(s->parts, 0, k->count * sizeof(*s->parts));
    s->colors = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->nrec * sizeof(*s->colors));
    if (s->colors == 0) {
        return 0;
    }
    memset(s->colors, 0, s->nrec * sizeof(*s->colors));
    return 1;
}

void pppDrawShapeFieldGlobalCon(ScriptWork *o, T6_PrEnt *ctx)
{
    T6_PrDef *def = o->cls->def;
    ParticleAccelWork *s = SLOT_WORK(ParticleAccelWork, o, ctx, 0);

    sceVu0UnitMatrix(s->matrix);
    s->delay = 0;
    s->next = 0;
    s->parts = 0;
    s->colors = 0;
    s->nrec = (def->loopEnd - def->loopStart) / 4096 + 1;
    s->done = 0;
}

void pppDrawShapeFieldGlobalDes(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleAccelWork *w = SLOT_WORK(ParticleAccelWork, base, ctx, 0);

    if (w->parts != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->parts);
        w->parts = 0;
    }
    if (w->colors != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->colors);
        w->colors = 0;
    }
}

void pppDrawShapeFieldGlobalEmit(ScriptWork *, ParticleAccelKey *, T6_PrEnt *);
void pppDrawShapeFieldGlobalRender(ScriptWork *, ParticleAccelKey *, T6_PrEnt *, ParticleAccelWork *);
void pppDrawShapeFieldGlobalStep(ParticleAccelKey *, ParticleAccelWork *);

void pppDrawShapeFieldGlobalDraw(ScriptWork *o, ParticleAccelKey *k, T6_PrEnt *ctx)
{
    ParticleAccelWork *s = SLOT_WORK(ParticleAccelWork, o, ctx, 0);
    T6_PrDef *def = o->cls->def;
    ParticleColor16 *src;
    ParticleExt *p;
    int t;
    int i;
    int n;

    if (k->id == 0xFFFF) {
        return;
    }
    if (g_PppCurrentHeapMgr->tbl[k->id] == 0) {
        return;
    }
    if (s->parts == 0 && !pppDrawShapeFieldGlobalAlloc(o, k, ctx)) {
        return;
    }
    t = o->frameTime;
    n = t / 4096;
    if (s->done == 0 && (u32)n < s->nrec) {
        src = SLOT_WORK(ParticleColor16, o, ctx, 1);
        s->colors[n].channel[0] = src->channel[0];
        s->colors[n].channel[1] = src->channel[1];
        s->colors[n].channel[2] = src->channel[2];
        s->colors[n].channel[3] = src->channel[3];
    }
    if (t >= def->endTime - 0x1000) {
        p = s->parts;
        n = k->count;
        for (i = 0; i < n; i++, p++) {
            if (p->flags & 1) {
                break;
            }
        }
        if (i < n) {
            o->frameTime = t - 0x1000;
        }
        s->done = 1;
    }
    if (g_pppUpdatePaused == 0 && ppvMng->stopMode == PPP_STOP_NONE) {
        pppDrawShapeFieldGlobalEmit(o, k, ctx);
    }
    pppDrawShapeFieldGlobalRender(o, k, ctx, s);
    if (g_pppUpdatePaused == 0) {
        pppDrawShapeFieldGlobalStep(k, s);
    }
}

void pppDrawShapeFieldSpdInit(ParticleExt *p, ParticleAccelKey *k, ParticleAccelWork *s)
{
    p->time = 0;
    p->frame = 0;
    p->age = 0;
    p->flags |= 1;
    VU0_STORE_UNIT_W(&p->position);
    p->vel.x = k->velocity.x;
    p->vel.y = k->velocity.y;
    p->vel.z = k->velocity.z;
    p->vel.w = 0.0f;
    KeVecAddRandom(&p->vel.x, k->velocityRange, 0);
    p->acceleration.x = k->acceleration.x;
    p->acceleration.y = k->acceleration.y;
    p->acceleration.z = k->acceleration.z;
    p->acceleration.w = 0.0f;
    p->scale.x = k->scale.x;
    p->scale.y = k->scale.y;
    p->scale.z = k->scale.z;
    p->scale.w = 0.0f;
    KeVecScaleRandom(&p->scale.x, k->scaleRange, 0);
    p->scaleStep.x = k->scaleStep.x;
    p->scaleStep.y = k->scaleStep.y;
    p->scaleStep.z = k->scaleStep.z;
    p->scaleStep.w = 0.0f;
    VU0_STORE_UNIT_W(&p->rotation);
    KeVecAddRandom(&p->rotation.x, k->rotationRange, 0);
    sceVu0UnitMatrix(p->transform);
    op_rot_m_z(p->transform, p->transform, p->rotation.z * 4096.0f / 360.0f);
}


void pppDrawShapeFieldGlobalEmit(ScriptWork *o, ParticleAccelKey *k, T6_PrEnt *ctx)
{
    ParticleAccelWork *s = SLOT_WORK(ParticleAccelWork, o, ctx, 0);
    float mat[4][4];
    int i;

    if (s->delay != 0) {
        s->delay--;
        return;
    }
    sceVu0CopyMatrix(mat, &g_pppWorldMatrix);
    mat[3][0] = mat[3][1] = mat[3][2] = 0.0f;
    for (i = 0; i < k->draw.burst; i++) {
        ParticleExt *p = &s->parts[s->next];
        Vec4 *q;
        pppDrawShapeFieldSpdInit(p, k, s);
        q = &p->position;
        VU0_COPY_VEC_VF31(q, g_pppWorldTranslation);
        KeVecAddRandom(&q->x, k->spread, k->spreadMode);
        sceVu0ApplyMatrix(&p->vel, mat, &p->vel);
        sceVu0ApplyMatrix(&p->acceleration, mat, &p->acceleration);
        if (++s->next >= (u32)k->count) {
            s->next = 0;
        }
    }
    s->delay = k->draw.interval - 1;
}


void pppDrawShapeFieldGlobalRender(ScriptWork *o, ParticleAccelKey *k, T6_PrEnt *ctx, ParticleAccelWork *s)
{
    ShapeDrawWork shapeWork;
    float m30[4][4] __attribute__((aligned(16)));
    float m70[4][4] __attribute__((aligned(16)));
    float mB0[4][4] __attribute__((aligned(16)));
    float mF0[4][4] __attribute__((aligned(16)));
    float m130[4][4] __attribute__((aligned(16)));
    float m170[4][4] __attribute__((aligned(16)));
    float m1B0[4][4] __attribute__((aligned(16)));
    float m1F0[4][4] __attribute__((aligned(16)));
    DISC_WORD(ShapeAnimation) *entry;
    OpShapePacket *shape;
    ShapeAnimation *data;
    ParticleExt *part;
    float *w;
    s32 n;
    s32 i;
    float zero;

    if (k->id == 0xFFFF) {
        return;
    }
    entry = g_PppCurrentHeapMgr->tbl + k->id;
    shapeWork.draw.flags = 0;
    if (k->draw.flag800 != 0) {
        shapeWork.draw.flags = 0x800;
    }
    if (k->draw.flag400 != 0) {
        shapeWork.draw.flags |= 0x400;
    }
    if (k->draw.secondMatrix != 0) {
        shapeWork.draw.secondMatrix = m70;
    } else {
        shapeWork.draw.secondMatrix = 0;
    }
    shapeWork.draw.field18 = 0;
    data = DISC_PTR(ShapeAnimation, *entry);
    zero = 0.0f;
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
    shapeWork.draw.matrix = m30;
    sceVu0CopyMatrix(mF0, g_pppCameraMatrix);
    mF0[3][2] = zero;
    mF0[3][1] = zero;
    mF0[3][0] = zero;
    sceVu0InversMatrix(mF0, mF0);
    sceVu0UnitMatrix(m170);
    if (k->draw.local.scale.x != zero || k->draw.local.scale.y != zero || k->draw.local.scale.z != zero) {
        m170[0][0] = k->draw.local.scale.x;
        m170[1][1] = k->draw.local.scale.y;
        m170[2][2] = k->draw.local.scale.z;
    } else {
        m170[2][2] = 1.0f;
        m170[1][1] = 1.0f;
        m170[0][0] = 1.0f;
    }
    m170[3][0] = k->draw.local.translation.x;
    m170[3][1] = k->draw.local.translation.y;
    m170[3][2] = k->draw.local.translation.z;
    sceVu0UnitMatrix(m130);
    VU0_MUL_MATRIX(m1B0, g_pppScreenMatrix, g_pppCameraMatrix);
    part = s->parts;
    w = SLOT_WORK(float, o, ctx, 2);
    n = k->count;
    for (i = 0; i < n; i++, part++) {
        if (part->flags & 1) {
            shape = shapePacketAt(data, (part->frame + data->frames)->offset);
            MMI_MUL_COLOR(SHAPE_RGBA(shapeWork.draw), &s->colors[part->age], ppvMng->scale);
            sceVu0UnitMatrix(mB0);
            mB0[0][0] = part->scale.x;
            mB0[1][1] = part->scale.y;
            mB0[2][2] = part->scale.z;
            VU0_MUL_MATRIX(mB0, part->transform, mB0);
            m130[3][0] = part->position.x + w[0];
            m130[3][1] = part->position.y + w[1];
            m130[3][2] = part->position.z + w[2];
            VU0_MUL_MATRIX(m30, mF0, mB0);
            VU0_MUL_MATRIX(m30, m130, m30);
            VU0_MUL_MATRIX(m30, m1B0, m30);
            if (k->draw.secondMatrix != 0) {
                VU0_MUL_MATRIX(m70, mF0, mB0);
                switch (k->draw.local.mode) {
                case 0:
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, m1B0, m70);
                    break;
                case 1:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, g_pppWorldMatrix, m70);
                    VU0_MUL_MATRIX(m70, g_pppCameraMatrix, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, g_pppScreenMatrix, m70);
                    break;
                case 2:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, g_pppWorldMatrix, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m1B0, m70);
                    break;
                }
            }
            shapeWork.draw.packet = g_pppPacketPtr;
            g_pppPacketPtr = op_shape_draw(shape, &shapeWork.draw);
        }
    }
}


void pppDrawShapeFieldGlobalStep(ParticleAccelKey *e, ParticleAccelWork *o)
{
    ShapeAnimation *anim = DISC_PTR(ShapeAnimation, g_PppCurrentHeapMgr->tbl[e->id]);
    ParticleExt *p = o->parts;
    ShapeFrame *k;
    int i;
    u16 f;
    int n = e->count;

    for (i = 0; i < n; i++, p++) {
        if (p->flags & 1) {
            p->age++;
            k = &anim->frames[p->frame];
            if (p->age >= o->nrec) {
                p->flags &= ~1;
            }
            sceVu0AddVector(&p->vel, &p->vel, &p->acceleration);
            sceVu0AddVector(&p->position, &p->position, &p->vel);
            p->scaleStep.x += e->scaleAccel.x;
            p->scaleStep.y += e->scaleAccel.y;
            p->scaleStep.z += e->scaleAccel.z;
            p->scale.x += p->scaleStep.x;
            p->scale.y += p->scaleStep.y;
            p->scale.z += p->scaleStep.z;
            p->time += e->speed.h;
            if (p->time >= k->duration) {
                p->time -= k->duration;
                f = p->frame;
                if (++p->frame >= anim->packetCount) {
                    if (k->flags & 0x80) {
                        p->frame = 0;
                    } else {
                        p->frame = f;
                    }
                    p->time = 0;
                }
            }
        }
    }
}
