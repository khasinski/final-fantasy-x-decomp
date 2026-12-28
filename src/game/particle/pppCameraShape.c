/* tu_299 0x276e00-0x2781c8: medium; unk_276E00 (config/tu_map.tsv) */
/* Particle emitter whose particles are born around the camera. At each interval it starts a burst of particles near
 * the camera position with random speed, size and roll, moves them with acceleration and draws them as animated 2D
 * shapes that face the camera. The color of the emitter is recorded for each frame of its life and used again by
 * particle age, and the emitter stays alive until its last particle is gone. */
#include "common.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_work_ext.h"

int pppDrawShapeCameraDisPosAlloc(ScriptWork *o, PtEmitterB *k, T6_PrEnt *ctx)
{
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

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

void pppDrawShapeCameraDisPosCon(ScriptWork *o, T6_PrEnt *ctx)
{
    T6_PrDef *def = o->cls->def;
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

    sceVu0UnitMatrix(s->matrix);
    s->delay = 0;
    s->next = 0;
    s->parts = 0;
    s->colors = 0;
    s->nrec = (def->endTime - def->startTime) / 4096 + 1;
    s->done = 0;
}

void pppDrawShapeCameraDisPosDes(ScriptWork *base, T6_PrEnt *ctx)
{
    T6_PSysB *w = SLOT_WORK(T6_PSysB, base, ctx, 0);

    if (w->parts != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->parts);
        w->parts = 0;
    }
    if (w->colors != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->colors);
        w->colors = 0;
    }
}

void pppDrawShapeCameraDisPosDraw(ScriptWork *o, PtEmitterB *k, T6_PrEnt *ctx)
{
    T6_PrDef *def = o->cls->def;
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);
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
    if (s->parts == 0 && !pppDrawShapeCameraDisPosAlloc(o, k, ctx)) {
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
    if (g_pppUpdatePaused == 0) {
        if (ppvMng->stopMode == PPP_STOP_NONE) {
            pppShapeCameraDisPosEmit(o, k, ctx);
        }
        pppDrawShapeCameraDisPosRender(o, k, ctx, s);
        pppShapeCameraDisPosStep(k, s);
    }
}

#include "vu0.h"
extern void op_rot_m_z(void *, void *, float);

void pppShapeCameraDisPosInitParticle(Particle *p, PtEmitterB *k, T6_PSysB *s)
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


void pppShapeCameraDisPosEmit(ScriptWork *o, struct PtEmitterB *k, T6_PrEnt *ctx)
{
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);
    float mat[4][4];
    int i;

    if (s->delay != 0) {
        s->delay--;
        return;
    }
    sceVu0InversMatrix(mat, g_pppCameraMatrix);
    for (i = 0; i < k->draw.burst; i++) {
        Particle *p = &s->parts[s->next];
        pppShapeCameraDisPosInitParticle(p, k, s);
        VU0_COPY_VEC_VF31(&p->position.x, &mat[3][0]);
        KeVecAddRandom(&p->position.x, k->spread, k->spreadMode);
        s->next++;
        if ((u32)s->next >= (u32)k->count) {
            s->next = 0;
        }
    }
    s->delay = k->draw.interval - 1;
}


void pppDrawShapeCameraDisPosRender(ScriptWork *o, PtEmitterB *k, T6_PrEnt *ctx, T6_PSysB *s)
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
    float pos[4];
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
    pos[0] = w[0] - ((float *)g_pppWorldMatrix)[12];
    pos[1] = w[1] - ((float *)g_pppWorldMatrix)[13];
    pos[2] = w[2] - ((float *)g_pppWorldMatrix)[14];
    pos[3] = 0.0f;
    for (i = 0; i < n; i++, part++) {
        if (part->flags & 1) {
            shape = shapePacketAt(data, (part->frame + data->frames)->offset);
            MMI_MUL_COLOR(SHAPE_RGBA(shapeWork.draw), &s->colors[part->age], ppvMng->scale);
            sceVu0UnitMatrix(mB0);
            mB0[0][0] = part->scale.x;
            mB0[1][1] = part->scale.y;
            mB0[2][2] = part->scale.z;
            VU0_MUL_MATRIX(mB0, part->transform, mB0);
            m130[3][0] = part->position.x + pos[0];
            m130[3][1] = part->position.y + pos[1];
            m130[3][2] = part->position.z + pos[2];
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


void pppShapeCameraDisPosStep(PtEmitterB *e, PtOwnerB *o)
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
