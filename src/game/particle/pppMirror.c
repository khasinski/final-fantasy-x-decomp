/* tu_302 0x279f40-0x27bc40: medium; unk_279F40 (config/tu_map.tsv) */
/* Particle callbacks that draw with random mirroring, so that copies of the same model or shape look different. Each
 * object, or each particle of the emitter, is flipped at random on the axes that the key allows. There are three
 * kinds: a model, an animated 2D shape, and an emitter that starts bursts of shapes, moves them with acceleration and
 * draws them facing the camera. */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

typedef struct ParticleModelFlip {
    u8 initialized;
    u8 x, y, z;
} ParticleModelFlip;

void ppp_mdl_rev_matrix(ScriptWork *base, ParticleModelKey *key, T6_PrEnt *ctx)
{
    float s[4];
    Vec4 *mat = base->matrix;
    ParticleModelFlip *fl = SLOT_WORK(ParticleModelFlip, base, ctx, 5);
    Vec4 *pos = SLOT_WORK(Vec4, base, ctx, 0);
    s32 *rot = SLOT_WORK(s32, base, ctx, 1);
    Vec4 *sc = SLOT_WORK(Vec4, base, ctx, 2);
    Vec4 *row1;
    Vec4 *row2;

    pppGetRotMatrixXYZ(mat, rot);
    {
        float t0;
        u32 f2;
        float t1;
        u32 f3;
        float t2;
        s32 flipOffset = fl->x;
        t0 = sc->x;
        if (flipOffset != 0) t0 = -t0;
        f2 = fl->y;
        s[0] = t0;
        t1 = sc->y;
        if (f2 != 0) t1 = -t1;
        f3 = fl->z;
        s[1] = t1;
        t2 = sc->z;
        if (f3 != 0) t2 = -t2;
        s[2] = t2;
    }

    VU0_SCALE_XYZ_BITS_INPLACE(mat, s[0]);

    row1 = &base->matrix[1];
    VU0_SCALE_XYZ_BITS_INPLACE(row1, s[1]);

    row2 = &base->matrix[2];
    VU0_SCALE_XYZ_BITS_INPLACE(row2, s[2]);

    {
        base->position.vector.x = pos->x;
    }
    base->position.vector.y = pos->y;
    base->position.vector.z = pos->z;
    sceVu0MulMatrix(base->screenMatrix, g_pppWorldScreenMatrix, mat);
}

void ppp_mdl_rev_random_flags(ParticleModelKey *k, ParticleModelFlip *w)
{
    w->initialized = 1;
    if (k->randomize[0] != 0 && op_random(1.0f) > 0.0f) {
        w->x = 1;
    }
    if (k->randomize[1] != 0 && op_random(1.0f) > 0.0f) {
        w->y = 1;
    }
    if (k->randomize[2] != 0 && op_random(1.0f) > 0.0f) {
        w->z = 1;
    }
}

void pppDrawMdlRevCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleModelFlip *w = SLOT_WORK(ParticleModelFlip, base, ctx, 5);

    w->initialized = 0;
    w->z = 0;
    w->y = 0;
    w->x = 0;
}



void pppDrawMdlRevDraw(ScriptWork *base, ParticleModelKey *k, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16] __attribute__((aligned(16)));
    ParticleModelFlip *w;
    OmdH *mdl;

    w = SLOT_WORK(ParticleModelFlip, base, ctx, 5);
    if (k->resIdx == 0xFFFF) {
        return;
    }
    if (w->initialized == 0) {
        ppp_mdl_rev_random_flags(k, w);
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 3), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = DISC_PTR(OmdH, PARTICLE_RESOURCE(k->resIdx)->shape);
    ppp_mdl_rev_matrix(base, k, ctx);
    draw.flags = 0;
    if (k->options.flags & 2) {
        draw.flags = 4;
        if (!(mdl->flag & 1)) {
            draw.flags |= 8;
        }
    } else {
        if (k->options.flags & 1) {
            draw.flags = 0x80;
        }
        if (!(mdl->flag & 1)) {
            draw.flags |= 8;
        }
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    if (k->options.enable200 != 0) {
        draw.flags |= 0x200;
    }
    if (k->options.enable100 != 0) {
        draw.flags |= 0x100;
    }
    if (k->options.useMatrix != 0) {
        draw.flags |= 0x2000;
        draw.viewMatrix = mat;
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->matrix);
    }
    if (k->options.useExtraWork != 0) {
        draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 4);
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
    draw.uv.packed = 0;
    draw.drawParams = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

typedef struct ParticleShapeWork {
    u8 initialized;
    u8 flip;
    u16 elapsed;
    u16 frame;
} ParticleShapeWork;

enum { SHAPE_FLIP_Y = 1, SHAPE_FLIP_X = 2 };

void pppShapeRevMatrix(ScriptWork *frame, ParticleShapeKey *key, T6_PrEnt *ctx)
{
    T6_ColMgr *manager;
    float scaleX;
    float scaleY;
    Vec4 *matrix = frame->matrix;
    ParticleShapeWork *w = SLOT_WORK(ParticleShapeWork, frame, ctx, 0);
    Vec4 *position = SLOT_WORK(Vec4, frame, ctx, 1);
    Vec4 *scale = SLOT_WORK(Vec4, frame, ctx, 2);

    manager = ppvMng;
    sceVu0UnitMatrix(matrix);
    scaleX = scale->x;
    if (w->flip & SHAPE_FLIP_X) {
        scaleX = -scaleX;
    }
    frame->matrix[0].x = scaleX;
    scaleY = scale->y;
    if (w->flip & SHAPE_FLIP_Y) {
        scaleY = -scaleY;
    }
    frame->matrix[1].y = scaleY;
    frame->matrix[2].z = scale->z;
    frame->position.vector.x = position->x;
    frame->position.vector.y = position->y;
    frame->position.vector.z = position->z;
    sceVu0ScaleVector(frame->screenMatrix[0], matrix, manager->pose.scale[0]);
    sceVu0ScaleVector(frame->screenMatrix[1], &frame->matrix[1], manager->pose.scale[1]);
    sceVu0ScaleVector(frame->screenMatrix[2], &frame->matrix[2], manager->pose.scale[2]);
    sceVu0ApplyMatrix(frame->screenMatrix[3], g_pppWorldViewMatrix, &frame->position.vector);
    sceVu0MulMatrix(frame->screenMatrix, g_pppScreenMatrix, frame->screenMatrix);
}

void pppShapeRandFlip(ParticleShapeKey *k, ParticleShapeWork *w)
{
    w->initialized = 1;
    w->flip = 0;
    if ((k->randomMask & SHAPE_FLIP_Y) && op_random(1.0f) > 0.0f) {
        w->flip |= SHAPE_FLIP_Y;
    }
    if ((k->randomMask & SHAPE_FLIP_X) && op_random(1.0f) > 0.0f) {
        w->flip |= SHAPE_FLIP_X;
    }
}

void pppDrawShapeRevCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleShapeWork *w = SLOT_WORK(ParticleShapeWork, base, ctx, 0);

    w->initialized = 0;
    w->flip = 0;
    w->frame = 0;
    w->elapsed = 0;
}



void pppDrawShapeRevDraw(ScriptWork *base, ParticleShapeKey *k, T6_PrEnt *ctx)
{
    ShapeDrawWork shapeWork;
    ParticleColor16 *col_src;
    ParticleShapeWork *w;
    DISC_WORD(ShapeAnimation) *entry;
    ShapeAnimation *data;
    ShapeFrame *frame;
    s32 ofs;

    w = SLOT_WORK(ParticleShapeWork, base, ctx, 0);
    col_src = SLOT_WORK(ParticleColor16, base, ctx, 3);
    if (k->animation == 0xFFFF) {
        return;
    }
    if (w->initialized == 0) {
        pppShapeRandFlip(k, w);
    }
    pppShapeRevMatrix(base, k, ctx);
    entry = g_PppCurrentHeapMgr->tbl + k->animation;
    shapeWork.draw.flags = 0x80;
    if (k->enable800 != 0) {
        shapeWork.draw.flags = 0x880;
    }
    if (k->enable400 != 0) {
        shapeWork.draw.flags |= 0x400;
    }
    if (k->useSlot4 != 0) {
        shapeWork.draw.secondMatrix = SLOT_WORK(ParticleModelMatrix, base, ctx, 4);
    } else {
        shapeWork.draw.secondMatrix = 0;
    }
    shapeWork.draw.matrix = base->screenMatrix;
    __builtin_memset(&shapeWork.draw.params, 0, sizeof(ShapeParams));
    shapeWork.draw.field18 = 0;
    MMI_MUL_COLOR(SHAPE_RGBA(shapeWork.draw), col_src, ppvMng->scale);
    data = DISC_PTR(ShapeAnimation, *entry);
    frame = &data->frames[w->frame];
    ofs = frame->offset;
    shapeWork.draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op_shape_draw(shapePacketAt(data, ofs), &shapeWork.draw);
    if (0 == g_pppUpdatePaused) {
        w->elapsed += k->frameStep;
        if (w->elapsed >= frame->duration) {
            u16 oldFrame = w->frame;
            w->elapsed -= (u16)frame->duration;
            w->frame = oldFrame + 1;
            if (w->frame >= data->packetCount) {
                if (frame->flags & 0x80) {
                    w->frame = 0;
                    w->elapsed = 0;
                } else {
                    w->frame = oldFrame;
                    w->elapsed = 0;
                }
            }
        }
    }
}

int pppDrawShapeFieldRevAlloc(ScriptWork *o, PtEmitter *k, T6_PrEnt *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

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
    return 1;
}

void pppDrawShapeFieldRevCon(ScriptWork *o, T6_PrEnt *ctx)
{
    T6_PrDef *def = o->cls->def;
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    sceVu0UnitMatrix(s->matrix);
    s->delay = 0;
    s->parts = 0;
    s->next = 0;
    s->aux = 0;
    s->nrec = (def->endTime - def->startTime) / 4096 + 1;
    s->colors = 0;
    s->done = 0;
}

void pppDrawShapeFieldRevDes(ScriptWork *o, T6_PrEnt *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    if (s->parts != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->parts);
        s->parts = 0;
    }
    pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->aux);
    if (s->colors != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->colors);
        s->colors = 0;
    }
}

void pppDrawShapeFieldRevDraw(ScriptWork *o, PtEmitter *k, T6_PrEnt *ctx)
{
    T6_PrDef *def = o->cls->def;
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);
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
    if (s->parts == 0 && !pppDrawShapeFieldRevAlloc(o, k, ctx)) {
        return;
    }
    t = o->frameTime;
    n = t / 4096;
    if (s->done == 0 && n < s->nrec) {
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
        pppDrawShapeFieldRevEmit(o, k, ctx);
    }
    pppDrawShapeFieldRevRender(o, k, ctx, s);
    if (g_pppUpdatePaused == 0) {
        pppShapeFieldRevStep(k, s);
    }
}

extern void op_rot_m_z(void *, void *, float);

void pppShapeFieldRevInitParticle(Particle *p, PtEmitter *k, T6_PSysW *s)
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
    if ((k->draw.local.flipMask & 2) && op_random(1.0f) > 0.0f) {
        p->scale.x = -p->scale.x;
        p->scaleStep.x = -p->scaleStep.x;
    }
    if ((k->draw.local.flipMask & 1) && op_random(1.0f) > 0.0f) {
        p->scale.y = -p->scale.y;
        p->scaleStep.y = -p->scaleStep.y;
    }
}

void pppDrawShapeFieldRevEmit(ScriptWork *o, struct PtEmitter *k, T6_PrEnt *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);
    int i;

    if (s->delay != 0) {
        s->delay--;
        return;
    }
    for (i = 0; i < k->draw.burst; i++) {
        Particle *p = &s->parts[s->next];
        u32 idx;
        pppShapeFieldRevInitParticle(p, k, s);
        VU0_STORE_UNIT_W(&p->position.x);
        KeVecAddRandom(&p->position.x, k->spread, k->spreadMode);
        idx = s->next + 1;
        s->next = idx;
        if (idx >= (u32)k->count) {
            s->next = 0;
        }
    }
    s->delay = k->draw.interval - 1;
}


void pppDrawShapeFieldRevRender(ScriptWork *o, PtEmitter *k, T6_PrEnt *ctx, T6_PSysW *s)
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


void pppShapeFieldRevStep(PtEmitter *e, PtOwner *o)
{
    ShapeAnimation *anim = DISC_PTR(ShapeAnimation, g_PppCurrentHeapMgr->tbl[e->id]);
    Particle *p = o->parts;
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
            p->vel.x += e->acceleration.x;
            p->vel.y += e->acceleration.y;
            p->vel.z += e->acceleration.z;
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
