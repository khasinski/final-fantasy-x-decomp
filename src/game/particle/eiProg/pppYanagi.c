/* tu_298 0x270bb8-0x276e00: medium; pppYanagi (config/tu_map.tsv) */
#include "ffx/model_draw.h"
#include "ffx/dma_channel.h"
#include "common.h"
#include "ffx/particle_sim.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

extern void sceVu0InversMatrix(void *dst, void *src);

extern u8 g_PrcAssertFailedFmt[];
extern u8 g_PrcAssertPacketSizeInRange[];
extern u8 g_PrcSrcFileName[];

void prcPacketDataClose(ParticleGifPacket *packet) {
    s32 diff;

    packet->cursor->ul64[0] = 0x1000000000008000ULL;
    packet->cursor->ul64[1] = 0;
    (++packet->cursor)->ul128 = 0x70000000;
    packet->cursor++;
    diff = (sptr)packet->cursor - (sptr)packet->base;
    if (packet->capacityBytes < diff) {
        func_002EF240(g_PrcAssertFailedFmt, g_PrcAssertPacketSizeInRange, g_PrcSrcFileName, 0x34);
    }
    packet->base->ul128 = 0;
    packet->base->ui32[0] = (((u32)diff >> 4) - 2) | 0x10000000;
}

void prcPacketDataDraw(ParticleGifPacket *packet)
{
    prcPacketDataDrawPtr(packet->base);
}

void prcPacketDataDrawPtr(const void *chain)
{
    DmaChannel *h = sceDmaGetChan(2);

    FlushCache(0);
    sceDmaSend(h, chain);
    sceDmaSync(h, 0, 0);
}

void ScreenProjection(struct W3Whole *arg0) {
    float temp_f20;
    float temp_f20_2;
    float temp_f21;
    float temp_f22;
    float temp_f23;
    float temp_f24;
    float temp_f2;

    temp_f20 = ms_screen->f1C;
    temp_f24 = 512.0f / ms_screen->f10;
    temp_f23 = 416.0f / ms_screen->f14;
    temp_f22 = ms_screen->f08;
    temp_f21 = ms_screen->f0C;
    sceVu0UnitMatrix(arg0);
    temp_f2 = temp_f21 - temp_f22;
    temp_f20_2 = 2.0f * temp_f20;
    arg0->m[3][3] = 0.0f;
    arg0->m[2][3] = 1.0f;
    arg0->m[0][0] = (float) (temp_f20_2 / temp_f24);
    arg0->m[1][1] = (float) (temp_f20_2 / temp_f23);
    arg0->m[2][2] = (float) ((temp_f21 + temp_f22) / temp_f2);
    arg0->m[3][2] = (float) ((temp_f21 * -2.0f * temp_f22) / temp_f2);
}

int prcClipVertex(char *m, char *v, int n) {
    int f;

    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)"
                     :
                     : "r"(m)
                     : "memory");
    f = 0x3F;
loop:
    __asm__ volatile("lqc2     $vf8, 0(%0)\n"
                     "addi     %0, %0, 0x10\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                     "vclipw.xyz $vf9, $vf9w\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "cfc2.ni  $3, $vi18\n"
                     "and      %1, %1, $3"
                     : "+r"(v), "+r"(f)
                     :
                     : "$3", "memory");
    if (f != 0) {
        __asm__ volatile("addi %0, %0, -1" : "+r"(n));
        if (n > 0) {
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    return f;
}

void KeVecAddRandom(float *v, float *d, int mode)
{
    int i;

    for (i = 0; i < 3; i++) {
        if (mode == 0) {
            v[i] += op_random(d[i]);
        } else {
            v[i] += op_random(d[i]) * op_random_p(1.0f);
        }
    }
}

void KeVecScaleRandom(float *v, float *d, int mode)
{
    float r = op_random(1.0f);

    if (mode == 0) {
        r = 2.0f * r;
    } else {
        r = r + op_random(1.0f);
    }
    v[0] += d[0] * r - d[0];
    v[1] += d[1] * r - d[1];
    v[2] += d[2] * r - d[2];
}

void prcPrintTex0(u64 tex0)
{
    func_002EF240(g_PrcTex0TextureFmt, (int)(tex0 & 0x3FFF), (int)((tex0 >> 14) & 0x3F), (int)((tex0 >> 20) & 0x3F),
                  (int)((tex0 >> 26) & 0xF), (int)((tex0 >> 30) & 0xF), (int)((tex0 >> 34) & 1), (int)((tex0 >> 35) & 3));
    func_002EF240(g_PrcTex0ClutFmt, (int)((tex0 >> 37) & 0x3FFF), (int)((tex0 >> 51) & 0xF), (int)((tex0 >> 55) & 1),
                  (int)((tex0 >> 56) & 0x1F), (int)(tex0 >> 61));
}

extern char g_PrcPrintMatrixHeaderMsg[];
extern char g_PrcPrintMatrixRowFmt[];

void prcPrintMatrix(float (*m)[4])
{
    func_002EF240(g_PrcPrintMatrixHeaderMsg);
    func_002EF240(g_PrcPrintMatrixRowFmt, func_002ED038(m[0][0]), func_002ED038(m[0][1]), func_002ED038(m[0][2]), func_002ED038(m[0][3]));
    func_002EF240(g_PrcPrintMatrixRowFmt, func_002ED038(m[1][0]), func_002ED038(m[1][1]), func_002ED038(m[1][2]), func_002ED038(m[1][3]));
    func_002EF240(g_PrcPrintMatrixRowFmt, func_002ED038(m[2][0]), func_002ED038(m[2][1]), func_002ED038(m[2][2]), func_002ED038(m[2][3]));
    func_002EF240(g_PrcPrintMatrixRowFmt, func_002ED038(m[3][0]), func_002ED038(m[3][1]), func_002ED038(m[3][2]), func_002ED038(m[3][3]));
}

void prcPrintPacket(u64 *p, u64 *end)
{
    u64 tag;
    u64 regs;
    int nloop;
    int nreg;
    int i;
    int j;

    while (p < end) {
        tag = p[0];
        regs = p[1];
        nreg = tag >> 60;
        nloop = tag & 0x7FFF;
        func_002EF240(g_PrcPrintPacketGifTagFmt, nloop, nreg, regs, p, tag, regs);
        p += 2;
        for (i = 0; i < nloop; i++) {
            for (j = 0; j < nreg; j++) {
                switch (regs & 0xF) {
                case 3:
                    func_002EF240(g_PrcPrintPacketUvHeaderMsg);
                    func_002EF240(g_PrcPrintPacketUvFmt, func_002ED038(((float *)p)[0]), func_002ED038(((float *)p)[1]));
                    break;
                case 5:
                    func_002EF240(g_PrcPrintPacketXyz2HeaderMsg);
                    func_002EF240(g_PrcPrintPacketXyz2Fmt, ((u32 *)p)[0] >> 4, ((u32 *)p)[1] >> 4, ((u32 *)p)[2]);
                    break;
                case 14:
                    func_002EF240(g_PrcPrintPacketAdHeaderMsg);
                    func_002EF240(g_PrcPrintPacketAdDataFmt, p[0]);
                    func_002EF240(g_PrcPrintPacketAdAddrFmt, p[1]);
                    break;
                case 0:
                case 1:
                case 2:
                case 4:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 15:
                    break;
                }
                p += 2;
                regs >>= 4;
            }
        }
    }
}

int pppDrawShapeFieldAlloc(T6_PObj *o, PtEmitter *k, T6_PrEnt *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    s->parts = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, k->count * sizeof(*s->parts));
    if (s->parts == 0) {
        return 0;
    }
    func_002EF0D0(s->parts, 0, k->count * sizeof(*s->parts));
    s->aux = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, 0xC);
    if (s->aux == 0) {
        return 0;
    }
    s->colors = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->nrec * sizeof(*s->colors));
    if (s->colors == 0) {
        return 0;
    }
    func_002EF0D0(s->colors, 0, s->nrec * sizeof(*s->colors));
    return 1;
}

void pppDrawShapeFieldCon(T6_PObj *o, T6_PrEnt *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    sceVu0UnitMatrix(s->matrix);
    s->delay = 0;
    s->parts = 0;
    s->next = 0;
    s->aux = 0;
    s->nrec = (life->len2 - life->start2) / 4096 + 1;
    s->colors = 0;
    s->done = 0;
}

void pppDrawShapeFieldDes(T6_PObj *o, T6_PrEnt *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    if (s->parts != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->parts);
        s->parts = 0;
    }
    if (s->aux != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->aux);
        s->aux = 0;
    }
    if (s->colors != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->colors);
        s->colors = 0;
    }
}

void pppDrawShapeFieldDraw(T6_PObj *o, PtEmitter *k, T6_PrEnt *ctx)
{
    T6_PLife *life = *o->life;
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
    if (s->parts == 0 && !pppDrawShapeFieldAlloc(o, k, ctx)) {
        return;
    }
    t = o->t;
    n = t / 4096;
    if (s->done == 0 && n < s->nrec) {
        src = SLOT_WORK(ParticleColor16, o, ctx, 1);
        s->colors[n].channel[0] = src->channel[0];
        s->colors[n].channel[1] = src->channel[1];
        s->colors[n].channel[2] = src->channel[2];
        s->colors[n].channel[3] = src->channel[3];
    }
    if (t >= life->len - 0x1000) {
        p = s->parts;
        n = k->count;
        for (i = 0; i < n; i++, p++) {
            if (p->flags & 1) {
                break;
            }
        }
        if (i < n) {
            o->t = t - 0x1000;
        }
        s->done = 1;
    }
    if (g_pppUpdatePaused == 0 && ppvMng->stopMode == 0) {
        pppDrawShapeFieldEmit(o, k, ctx);
    }
    pppDrawShapeFieldRender(o, k, ctx, s);
    if (g_pppUpdatePaused == 0) {
        pppDrawShapeFieldStep(k, s);
    }
}

void func_00271788(ParticleGifPacket *packet)
{
    prcPacketDataDraw(packet);
}

extern void op_rot_m_z(void *, void *, float);

void pppDrawShapeFieldInitParticle(Particle *p, PtEmitter *k, T6_PSysW *s)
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

void pppDrawShapeFieldEmit(T6_PObj *o, PtEmitter *k, T6_PrEnt *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);
    int i;
    int delay = s->delay;

    if (delay == 0) {
        __asm__("" : "+r"(delay)); /* DEBT(ORDER): separate the zero delay test from the loop counter initialization */
        for (i = 0; i < k->draw.burst; i++) {
            Particle *p = &s->parts[s->next];
            pppDrawShapeFieldInitParticle(p, k, s);
            VU0_STORE_UNIT_W(&p->position);
            KeVecAddRandom(&p->position.x, k->spread, k->spreadMode);
            if (++s->next >= (u32)k->count) {
                s->next = 0;
            }
        }
        delay = k->draw.interval;
    }
    s->delay = delay - 1;
    __asm__(""); /* DEBT(ORDER): store the delay before restoring ra */
}


void pppDrawShapeFieldRender(T6_PObj *o, PtEmitter *k, T6_PrEnt *ctx, T6_PSysW *s)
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
            MMI_MUL_COLOR(shapeWork.draw.color.channel, &s->colors[part->age], ppvMng->scale);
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


void pppDrawShapeFieldStep(PtEmitter *e, PtOwner *o)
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

typedef struct YanagiScroll {
    float offset, velocity, acceleration;
} YanagiScroll;

typedef struct YanagiWave {
    Vec4 amplitude;
    Vec4 phaseStep;
    Vec4 frequency;
} YanagiWave;

typedef struct YanagiWaveKey {
    s32 frameTime;
    u32 model;
    YanagiScroll u, v;
    YanagiWave wave;
    u8 texture;
    u8 interval;
    u16 drawId;
    u8 flag10, useLocalMatrix, flag200, flag8;
} YanagiWaveKey;

typedef struct YanagiWaveWork {
    Vec4 matrix[4];
    Vec4 phase;
    YanagiScroll u, v;
    T6_LtPt *vertices;
    u8 *enabled;
    YanagiWaveKey *key;
    ParticleTextureCursor animation;
    u8 deform;
} YanagiWaveWork;

int pppDrawMdlSeaDrawSetup(YanagiWaveKey *key, YanagiWaveWork *work)
{
    u8 pad[0x20]; /* DEBT(PADDING): preserve the wave initializer stack frame. */
    OmdH *shape;
    W3ImgPair *anim;
    void *p;
    int i;
    T6_LtPt *src;
    T6_LtPt *d;
    T6_LtPt *s;
    float f0;

    u8 interval;

    (void)pad;
    shape = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[key->model].shape);
    f0 = 0.0f;
    work->phase.z = f0;
    work->phase.y = f0;
    work->phase.x = f0;
    work->v.acceleration = f0;
    work->v.velocity = f0;
    work->v.offset = f0;
    work->u.acceleration = f0;
    work->u.velocity = f0;
    work->u.offset = f0;
    work->vertices = 0;
    work->enabled = 0;
    work->key = key;
    interval = key->interval;
    work->animation.count = 0;
    work->animation.elapsed = interval;
    work->animation.frame = 0;
    anim = Yn_FpTrxTexGet(key->texture);
    if (anim != 0) {
        Yn_FpTrxTexSetAddr(anim, omdTextureGroup(shape)->texture.tex0.reg);
        work->animation.count = work->animation.frame = Yn_FpTrxTexGetCnt(anim);
    }
    if (key->wave.amplitude.x == f0 && key->wave.amplitude.y == f0 && key->wave.amplitude.z == f0) {
        work->deform = 0;
    } else {
        work->deform = 1;
    }
    if (work->deform != 0) {
        p = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, shape->vc * sizeof(T6_LtPt));
        work->vertices = p;
        if (p == 0) {
            return 0;
        }
        p = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, shape->vc);
        work->enabled = p;
        if (p == 0) {
            return 0;
        }
        func_002EF0D0(p, 1, shape->vc);
        src = omdVertices(shape);
        for (i = 0; i < shape->vc; i++) {
            /* DEBT(CAST): EE GCC needs the byte offset first in both vertex address additions. */
            u32 offset = i * sizeof(*src);
            s = (T6_LtPt *)(offset + (uptr)src);
            d = (T6_LtPt *)(offset + (uptr)work->vertices);
            d->x = s->x;
            d->y = s->y;
            d->z = s->z;
        }
    }
    sceVu0UnitMatrix(work->matrix);
    return 1;
}

void pppDrawMdlSeaCon(ScriptWork *base, T6_PrEnt *ctx) {
    YanagiWaveWork *w = SLOT_WORK(YanagiWaveWork, base, ctx, 2);

    w->vertices = 0;
    w->enabled = 0;
    w->key = 0;
}

void pppDrawMdlSeaCon2(ScriptWork *base, T6_PrEnt *ctx)
{
    YanagiWaveWork *w = SLOT_WORK(YanagiWaveWork, base, ctx, 2);

    w->u.velocity = w->u.acceleration = w->v.velocity = w->v.acceleration = 0.0f;
}

void pppDrawMdlSeaDes(ScriptWork *base, T6_PrEnt *ctx)
{
    YanagiWaveWork *w = SLOT_WORK(YanagiWaveWork, base, ctx, 2);

    if (w->vertices != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->vertices);
        w->vertices = 0;
    }
    if (w->enabled != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->enabled);
        w->enabled = 0;
    }
}

extern double func_002E8D40(double, double);
extern float eff_sin_t[];


void pppDrawMdlSeaDraw(ScriptWork *base, YanagiWaveKey *k, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat[16] __attribute__((aligned(16)));
    YanagiWaveWork *w;
    OmdH *mdl;
    OmdH *mdl2;

    w = SLOT_WORK(YanagiWaveWork, base, ctx, 2);
    if (k->model == 0xFFFF) {
        return;
    }
    mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->model].shape);
    if (w->key == 0) {
        if (pppDrawMdlSeaDrawSetup(k, w) == 0) {
            return;
        }
    }
    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            w->u.offset += k->u.offset;
            w->u.velocity += k->u.velocity;
            w->u.acceleration += k->u.acceleration;
            w->v.offset += k->v.offset;
            w->v.velocity += k->v.velocity;
            w->v.acceleration += k->v.acceleration;
        }
        w->u.velocity += w->u.acceleration;
        w->u.offset += w->u.velocity;
        w->v.velocity += w->v.acceleration;
        w->v.offset += w->v.velocity;
        w->u.offset = (float)func_002E8D40((double)w->u.offset, 32768.0);
        w->v.offset = (float)func_002E8D40((double)w->v.offset, 32768.0);
        if (w->deform != 0) {
            T6_LtPt *dst = omdVertices(mdl);
            T6_LtPt *src = w->vertices;
            u8 *flag = w->enabled;
            int i;
            for (i = 0; i < mdl->vc; i++, src++, dst++, flag++) {
                if (*flag != 0) {
                    float t = (float)(src->x + src->z);
                    u32 ix = (s32)((t + w->phase.x) * k->wave.frequency.x);
                    u32 iy = (s32)((t + w->phase.y) * k->wave.frequency.y);
                    u32 iz = (s32)((t + w->phase.z) * k->wave.frequency.z);
                    dst->x = src->x + (s32)(eff_sin_t[(ix >> 4) & 0xFFF] * k->wave.amplitude.x);
                    dst->y = src->y + (s32)(eff_sin_t[(iy >> 4) & 0xFFF] * k->wave.amplitude.y);
                    dst->z = src->z + (s32)(eff_sin_t[(iz >> 4) & 0xFFF] * k->wave.amplitude.z);
                }
            }
            w->phase.x += k->wave.phaseStep.x;
            w->phase.y += k->wave.phaseStep.y;
            w->phase.z += k->wave.phaseStep.z;
        }
        if (k->interval != 0) {
            w->animation.elapsed++;
            if (w->animation.elapsed >= k->interval) {
                W3ImgPair *anim = Yn_FpTrxTexGet(k->texture);
                if (anim != 0) {
                    PARTICLE_ADVANCE_TEXTURE(anim, w->animation);
                }
                w->animation.elapsed = 0;
            }
        }
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl2 = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->model].shape);
    draw.flags = 4;
    if (k->flag10 != 0) {
        draw.flags |= 0x10;
    }
    if (k->useLocalMatrix != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
        draw.viewMatrix = mat;
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->m10);
    } else {
        draw.viewMatrix = 0;
    }
    if (k->flag200 != 0) {
        draw.flags |= 0x200;
    }
    if (k->flag8 != 0) {
        draw.flags |= 0x8;
    }
    draw.workBuffer = g_SgPacketPtr;
    if ((u8)k->drawId == 0xFF) {
        draw.drawId = omdDrawId(mdl2);
    } else {
        draw.drawId = k->drawId;
    }
    draw.matrix = base->m50;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.uv.offset.u = (s32)(w->u.offset * 65536.0f);
    draw.localMatrix = base->m10;
    draw.uv.offset.v = (s32)(w->v.offset * 65536.0f);
    draw.packet = g_pppPacketPtr;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.x0A = 0;
    draw.textureOffsets.packed = 0;
    draw.specular = 0;
    draw.secondMatrix = 0;
    draw.x40 = 0;
    g_pppPacketPtr = op1_md_draw((OmdH *)mdl2, &draw);
}

typedef struct YanagiGridKey {
    s32 frameTime;
    u32 model;
    YanagiScroll u, v;
    YanagiWave waveXZ;
    YanagiWave waveX;
    u8 texture, interval;
    u16 drawId;
    u8 flag10, localMatrix, flag200, flag8;
    u8 disableFlag20, includeCenter;
    u8 pad8A[2];
    float radius;
    u8 followCamera;
} YanagiGridKey;

typedef struct YanagiGridWork {
    Vec4 matrix[4];
    Vec4 translation;
    Vec4 rotation;
    Vec4 scrollStep;
    Vec4 phaseXZ;
    Vec4 phaseX;
    Vec4 minimum;
    Vec4 maximum;
    float width, depth;
    YanagiScroll u, v;
    T6_LtPt *vertices;
    u16 *xPhase, *zPhase;
    YanagiGridKey *key;
    ParticleTextureCursor animation;
    u8 waves;
    u8 overrideScroll, useMatrix;
} YanagiGridWork;

enum {
    YANAGI_WAVE_XZ = 1,
    YANAGI_WAVE_X = 2,
    YANAGI_RESTORE_VERTICES = 4
};

int pppDrawMdlInfDrawSetup(YanagiGridKey *k, YanagiGridWork *w)
{
    s16 minv[8];
    s16 maxv[8];
    T6_LtPt *vtx = 0;
    OmdH *mdl;
    int i;
    W3ImgPair *anim;

    u32 id;

    g_pppDrawMdlInfActive = w;
    id = k->model;
    if (id == 0xFFFF) {
        return;
    }
    mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[id].shape);
    if (mdl == 0) {
        return;
    }
    sceVu0UnitMatrix(w->matrix);
    VU0_STORE_UNIT_W(&w->translation);
    VU0_STORE_UNIT_W(&w->rotation);
    VU0_STORE_UNIT_W(&w->scrollStep);
    w->phaseX.x = w->phaseX.y = w->phaseX.z = w->phaseXZ.x = w->phaseXZ.y = w->phaseXZ.z = 0.0f;
    if (mdl->vc > 0) {
        vtx = omdVertices(mdl);
        minv[0] = maxv[0] = vtx[0].x;
        minv[1] = maxv[1] = vtx[0].y;
        minv[2] = maxv[2] = vtx[0].z;
        for (i = 1; i < mdl->vc; i++) {
            if (vtx[i].x < minv[0]) {
                minv[0] = vtx[i].x;
            } else if (vtx[i].z < minv[2]) {
                minv[2] = vtx[i].z;
            }
            if (vtx[i].x > maxv[0]) {
                maxv[0] = vtx[i].x;
            } else if (vtx[i].z > maxv[2]) {
                maxv[2] = vtx[i].z;
            }
        }
        w->minimum.x = (float)minv[0];
        w->minimum.y = (float)minv[1];
        w->minimum.z = (float)minv[2];
        w->maximum.x = (float)maxv[0];
        w->maximum.y = (float)maxv[1];
        w->maximum.z = (float)maxv[2];
        w->width = w->maximum.x - w->minimum.x;
        w->depth = w->maximum.z - w->minimum.z;
    }
    w->vertices = 0;
    w->u.offset = w->u.velocity = w->u.acceleration = w->v.offset = w->v.velocity = w->v.acceleration = 0.0f;
    w->key = k;
    w->animation.elapsed = k->interval;
    w->animation.count = 0;
    w->animation.frame = 0;
    anim = Yn_FpTrxTexGet(k->texture);
    if (anim != 0) {
        Yn_FpTrxTexSetAddr(anim, omdTextureGroup(mdl)->texture.tex0.reg);
        w->animation.count = w->animation.frame = Yn_FpTrxTexGetCnt(anim);
    }
    w->waves = 0;
    if (k->waveXZ.amplitude.x != 0.0f || k->waveXZ.amplitude.y != 0.0f || k->waveXZ.amplitude.z != 0.0f) {
        w->waves |= YANAGI_WAVE_XZ;
    }
    if (k->waveX.amplitude.x != 0.0f || k->waveX.amplitude.y != 0.0f || k->waveX.amplitude.z != 0.0f) {
        w->waves |= YANAGI_WAVE_X;
    }
    w->useMatrix = 0;
    w->overrideScroll = 0;
    if (w->waves != 0 && vtx != 0) {
        w->vertices = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, mdl->vc * sizeof(*w->vertices));
        if (w->vertices == 0) {
            return 0;
        }
        for (i = 0; i < mdl->vc; i++) {
            w->vertices[i].x = vtx[i].x;
            w->vertices[i].y = vtx[i].y;
            w->vertices[i].z = vtx[i].z;
        }
        w->xPhase = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, mdl->vc * sizeof(u16));
        if (w->xPhase == 0) {
            return 0;
        }
        w->zPhase = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, mdl->vc * sizeof(u16));
        if (w->zPhase == 0) {
            return 0;
        }
        for (i = 0; i < mdl->vc; i++) {
            w->xPhase[i] = (s16)(((float)vtx[i].x - w->minimum.x) * 65536.0f / w->width);
            w->zPhase[i] = (s16)(((float)vtx[i].z - w->minimum.z) * 65536.0f / w->depth);
        }
    }
    return 1;
}

void pppDrawMdlInfCon(ScriptWork *base, T6_PrEnt *ctx) {
    YanagiGridWork *w = SLOT_WORK(YanagiGridWork, base, ctx, 2);

    w->vertices = 0;
    w->zPhase = w->xPhase = 0;
    w->key = 0;
}

void pppDrawMdlInfCon2(ScriptWork *base, T6_PrEnt *ctx)
{
    YanagiGridWork *w = SLOT_WORK(YanagiGridWork, base, ctx, 2);

    w->u.velocity = w->u.acceleration = w->v.velocity = w->v.acceleration = 0.0f;
}

void pppDrawMdlInfDes(ScriptWork *base, T6_PrEnt *ctx)
{
    YanagiGridWork *w = SLOT_WORK(YanagiGridWork, base, ctx, 2);
    OmdH *shape;
    T6_LtPt *dst;
    T6_LtPt *src;
    int i;

    if (w->vertices != 0) {
        src = w->vertices;
        shape = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[w->key->model].shape);
        dst = omdVertices(shape);
        for (i = 0; i < shape->vc; i++) {
            dst[i].x = src[i].x;
            dst[i].y = src[i].y;
            dst[i].z = src[i].z;
        }
        if (w->vertices != 0) {
            pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->vertices);
            w->vertices = 0;
        }
    }
    if (w->xPhase != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->xPhase);
        w->xPhase = 0;
    }
    if (w->zPhase != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->zPhase);
        w->zPhase = 0;
    }
    g_pppDrawMdlInfActive = 0;
}

/* Tier 1.5: tmp->x = length of src.xyz.
 * DEBT(REG): the block names $2 as clobbered scratch (the original inline helper evidently did); without it the
 * surrounding integer allocation differs. */
#define YANAGI_VEC_LENGTH(tmp, src) \
    __asm__ volatile( \
        "lqc2 $vf10, 0(%1)\n\tvmul.xyz $vf10, $vf10, $vf10\n\tvmove.xyz $vf9, $vf10\n\t" \
        "vaddx.y $vf9, $vf9, $vf9x\n\tvaddy.z $vf9, $vf9, $vf9y\n\tvsqrt Q, $vf9z\n\tvwaitq\n\t" \
        "vaddq.x $vf10, $vf0, Q\n\tsqc2 $vf10, 0(%0)" \
        : : "r"(tmp), "r"(src) : "$2", "memory")

extern void op_rt_m_yxz(void *, void *, void *, void *);

void pppDrawMdlInfDraw(ScriptWork *base_, YanagiGridKey *k_, T6_PrEnt *ctx_)
{
    OpMdDrawReq draw;
    float pos[4] __attribute__((aligned(16)));
    float box[4][4] __attribute__((aligned(16)));
    float rot[4] __attribute__((aligned(16)));
    float trans[4] __attribute__((aligned(16)));
    float scale[4] __attribute__((aligned(16)));
    float ofs[4] __attribute__((aligned(16)));
    float matA[16] __attribute__((aligned(16)));
    float matB[16] __attribute__((aligned(16)));
    float matC[16] __attribute__((aligned(16)));
    float matD[16] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float matE[16] __attribute__((aligned(16)));
    float matF[16] __attribute__((aligned(16)));
    float matG[16] __attribute__((aligned(16)));
    ScriptWork *base = base_;
    YanagiGridKey *k = k_;
    T6_PrEnt *ctx = ctx_;
    YanagiGridWork *w;
    OmdH *mdl;
    OmdH *mdl2;
    float len, stepx, stepz;
    int nz, nx, ix;
    int i;
    int t;
    u32 jx;
    u32 jy, jz;
    T6_LtPt *dst, *src;
    u16 *xPhase, *zPhase;
    float px, py, pz;
    int ax, ay, az, mx, my, mz;

    w = SLOT_WORK(YanagiGridWork, base, ctx, 2);
    if (k->model == 0xFFFF) {
        return;
    }
    mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->model].shape);
    if (mdl == 0) {
        return;
    }
    if (w->key == 0) {
        if (pppDrawMdlInfDrawSetup(k, w) == 0) {
            return;
        }
    }
    /* DEBT(REG): second copy of the model pointer for the draw call at the bottom; with a single variable the
     * pointer is allocated differently (LEV 50). */
    mdl2 = mdl;
    if (g_pppUpdatePaused == 0) {
        if (w->overrideScroll == 0) {
            if (k->frameTime == base->frameTime) {
                w->u.offset += k->u.offset;
                w->u.velocity += k->u.velocity;
                w->u.acceleration += k->u.acceleration;
                w->v.offset += k->v.offset;
                w->v.velocity += k->v.velocity;
                w->v.acceleration += k->v.acceleration;
            }
            w->u.velocity += w->u.acceleration;
            w->u.offset += w->u.velocity;
            w->v.velocity += w->v.acceleration;
            w->v.offset += w->v.velocity;
        } else {
            w->u.offset += w->scrollStep.x;
            w->v.offset += w->scrollStep.y;
        }
        w->u.offset = (float)func_002E8D40((double)w->u.offset, 32768.0);
        w->v.offset = (float)func_002E8D40((double)w->v.offset, 32768.0);
        if (w->waves & YANAGI_RESTORE_VERTICES) {
            dst = omdVertices(mdl);
            src = w->vertices;
            for (i = 0; i < mdl->vc; i++) {
                dst->x = src->x;
                dst->y = src->y;
                dst->z = src->z;
                src++;
                dst++;
            }
        } else {
            if (w->waves & YANAGI_WAVE_XZ) {
                dst = omdVertices(mdl);
                px = w->phaseXZ.x;
                py = w->phaseXZ.y;
                pz = w->phaseXZ.z;
                ax = (int)px;
                ay = (int)py;
                az = (int)pz;
                mx = (int)k->waveXZ.frequency.x;
                my = (int)k->waveXZ.frequency.y;
                mz = (int)k->waveXZ.frequency.z;
                src = w->vertices;
                xPhase = w->xPhase;
                zPhase = w->zPhase;
                for (i = 0; i < mdl->vc; i++) {
                    t = xPhase[i] + zPhase[i];
                    jx = (t + ax) * mx;
                    jy = (t + ay) * my;
                    jz = (t + az) * mz;
                    dst->x = src->x + (s32)(eff_sin_t[(jx >> 4) & 0xFFF] * k->waveXZ.amplitude.x);
                    dst->y = src->y + (s32)(eff_sin_t[(jy >> 4) & 0xFFF] * k->waveXZ.amplitude.y);
                    dst->z = src->z + (s32)(eff_sin_t[(jz >> 4) & 0xFFF] * k->waveXZ.amplitude.z);
                    src++;
                    dst++;
                }
                w->phaseXZ.x = px + k->waveXZ.phaseStep.x * 256.0f;
                w->phaseXZ.y = py + k->waveXZ.phaseStep.y * 256.0f;
                w->phaseXZ.z = pz + k->waveXZ.phaseStep.z * 256.0f;
            }
            if (w->waves & YANAGI_WAVE_X) {
                dst = omdVertices(mdl);
                px = w->phaseX.x;
                py = w->phaseX.y;
                pz = w->phaseX.z;
                ax = (int)px;
                ay = (int)py;
                az = (int)pz;
                mx = (int)k->waveX.frequency.x;
                my = (int)k->waveX.frequency.y;
                mz = (int)k->waveX.frequency.z;
                src = w->vertices;
                xPhase = w->xPhase;
                for (i = 0; i < mdl->vc; i++) {
                    t = xPhase[i];
                    jx = (t + ax) * mx;
                    jy = (t + ay) * my;
                    jz = (t + az) * mz;
                    dst->x = src->x + (s32)(eff_sin_t[(jx >> 4) & 0xFFF] * k->waveX.amplitude.x);
                    dst->y = src->y + (s32)(eff_sin_t[(jy >> 4) & 0xFFF] * k->waveX.amplitude.y);
                    dst->z = src->z + (s32)(eff_sin_t[(jz >> 4) & 0xFFF] * k->waveX.amplitude.z);
                    src++;
                    dst++;
                }
                w->phaseX.x = px + k->waveX.phaseStep.x * 256.0f;
                w->phaseX.y = py + k->waveX.phaseStep.y * 256.0f;
                w->phaseX.z = pz + k->waveX.phaseStep.z * 256.0f;
            }
        }
        if (k->interval != 0) {
            w->animation.elapsed++;
            if (w->animation.elapsed >= k->interval) {
                W3ImgPair *anim = Yn_FpTrxTexGet(k->texture);
                if (anim != 0) {
                    w->animation.elapsed = 0;
                    PARTICLE_ADVANCE_TEXTURE(anim, w->animation);
                }
            }
        }
    }
    ScreenProjection((void *)matA);
    box[0][0] = w->minimum.x;
    box[0][1] = w->minimum.y;
    box[0][2] = w->minimum.z;
    box[0][3] = 1.0f;
    box[1][0] = w->maximum.x;
    box[1][1] = w->maximum.y;
    box[1][2] = w->maximum.z;
    box[1][3] = 1.0f;
    box[2][0] = w->minimum.x;
    box[2][1] = w->minimum.y;
    box[2][2] = w->maximum.z;
    box[2][3] = 1.0f;
    box[3][0] = w->maximum.x;
    box[3][1] = w->maximum.y;
    box[3][2] = w->minimum.z;
    box[3][3] = 1.0f;
    rot[0] = w->rotation.x * 651.89862060546875f;
    rot[1] = w->rotation.y * 651.89862060546875f;
    rot[2] = w->rotation.z * 651.89862060546875f;
    rot[3] = 0.0f;
    VU0_STORE_UNIT_W(trans);
    YANAGI_VEC_LENGTH(tmp, base->m10);
    len = tmp[0];
    scale[0] = len;
    YANAGI_VEC_LENGTH(tmp, &base->m10[1]);
    scale[1] = len;
    YANAGI_VEC_LENGTH(tmp, &base->m10[2]);
    scale[2] = len;
    scale[3] = 1.0f;
    stepx = w->width * len;
    stepz = w->depth * len;
    if (k->followCamera == 0) {
        VU0_STORE_UNIT_W(ofs);
    } else {
        sceVu0InversMatrix(matD, g_pppCameraMatrix);
        VU0_KE_COPY_XYZW(ofs, &matD[12]);
        ofs[0] = (float)((double)ofs[0] - func_002E8D40((double)ofs[0], (double)stepx));
        ofs[2] = (float)((double)ofs[2] - func_002E8D40((double)ofs[2], (double)stepz));
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    draw.flags = 4;
    if (k->flag10 != 0) {
        draw.flags |= 0x10;
    }
    if (k->localMatrix != 0) {
        draw.flags &= ~0x10;
    }
    if (k->flag200 != 0) {
        draw.flags |= 0x200;
    }
    if (k->flag8 != 0) {
        draw.flags |= 0x8;
    }
    if (k->disableFlag20 == 0) {
        draw.flags |= 0x20;
    }
    draw.workBuffer = g_SgPacketPtr;
    if ((u8)k->drawId == 0xFF) {
        draw.drawId = omdDrawId(mdl);
    } else {
        draw.drawId = k->drawId;
    }
    draw.lightColors = g_pppLightColors.vectors;
    draw.geometry.tables.points = base->pts;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.uv.offset.u = (s32)(w->u.offset * 65536.0f);
    nz = (s32)(k->radius / stepz + 1.0f);
    nx = (s32)(k->radius / stepx + 1.0f);
    draw.uv.offset.v = (s32)(w->v.offset * 65536.0f);
    draw.geometry.tables.normals = base->normals;
    draw.x0A = 0;
    draw.textureOffsets.packed = 0;
    draw.specular = 0;
    draw.matrix = matE;
    draw.secondMatrix = 0;
    draw.localMatrix = base->m10;
    draw.viewMatrix = matF;
    draw.x40 = 0;
    pos[1] = pos[3] = 0.0f;
    for (i = -nz; i <= nz; i++) {
        for (ix = -nx; ix <= nx; ix++) {
            pos[2] = (float)i * stepz;
            pos[0] = (float)ix * stepx;
            YANAGI_VEC_LENGTH(tmp, pos);
            if (tmp[0] <= k->radius) {
                if (i == 0 && ix == 0 && k->includeCenter == 0) {
                    continue;
                }
                if (k->localMatrix != 0) {
                    if (ix < -1 || ix > 1 || i < -1 || i > 1) {
                        draw.flags &= ~0x2000;
                    } else {
                        draw.flags |= 0x2000;
                    }
                }
                if (w->useMatrix == 0) {
                    sceVu0UnitMatrix(matC);
                    matC[12] = w->translation.x + ofs[0] + pos[0];
                    matC[13] = w->translation.y;
                    matC[14] = w->translation.z + ofs[2] + pos[2];
                    op_rt_m_yxz(w->matrix, matC, rot, trans);
                    sceVu0MulMatrix(matF, w->matrix, base->m10);
                } else {
                    sceVu0UnitMatrix(matC);
                    matC[12] = ofs[0] + pos[0];
                    matC[14] = ofs[2] + pos[2];
                    sceVu0CopyMatrix(matG, w->matrix);
                    sceVu0MulMatrix(matG, matG, matC);
                    sceVu0MulMatrix(matF, matG, base->m10);
                }
                sceVu0MulMatrix(matF, g_pppCameraMatrix, matF);
                sceVu0MulMatrix(matE, g_pppScreenMatrix, matF);
                sceVu0MulMatrix(matB, matA, matF);
                if (prcClipVertex((char *)matB, (char *)box, 4) == 0) {
                    draw.packet = g_pppPacketPtr;
                    g_pppPacketPtr = op1_md_draw((OmdH *)mdl2, &draw);
                }
            }
        }
    }
}


struct YanagiGridWork *pppDrawMdlInfGetActive(void)
{
    return g_pppDrawMdlInfActive;
}

typedef struct SimulationEvent {
    s32 frameTime;
    u32 model;
    YanagiScroll u, v;
    u16 drawId;
    u8 anchorCount;
    u8 useDamping;
    float damping;
    u8 useGravity;
    u8 pad29[7];
    Vec4 gravity;
    u8 useWind;
    u8 pad41[15];
    Vec4 direction;
    Vec4 variation;
    float windInterval;
    u8 b74;
    u8 useMatrix;
    u8 b76;
    u8 b77;
    u8 b78;
    u8 pad79;
    s16 group[4];
} SimulationEvent;

typedef struct {
    R2ObjA8 *simulation;
    YanagiScroll u, v;
    SimulationEvent *event;
} YanagiSimulationWork;

s32 pppDrawMdlPSimInit(ScriptWork *base, SimulationEvent *key, YanagiSimulationWork *w)
{
    float v0[4] __attribute__((aligned(16)));
    Vec4 v1 __attribute__((aligned(16)));
    Vec4 v2 __attribute__((aligned(16)));
    s32 id = key->model;
    OmdH *mdl;
    register R2ObjA8 *sim __asm__("$4"); /* DEBT(REG): retain the handle in a0 for model initialization */
    s32 n;
    s32 i;
    s32 *drawFlags;

    if (id == 0xFFFF) {
        return;
    }
    mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[id].shape);
    if (mdl == 0) {
        return;
    }
    sim = rcbgPSimNew();
    w->simulation = sim;
    {
        register void *r0 __asm__("$3") = base->m10; /* DEBT(REG): feed the first basis vector to VU0 through v1 */
        __asm__ volatile("lqc2     $vf10, 0(%0)\n"
                         "vmul.xyz $vf10, $vf10, $vf10\n"
                         "vmove.xyz $vf9, $vf10\n"
                         "vaddx.y  $vf9, $vf9, $vf9x\n"
                         "vaddy.z  $vf9, $vf9, $vf9y\n"
                         "vsqrt    Q, $vf9z\n"
                         "vwaitq\n"
                         "vaddq.x  $vf10, $vf0, Q\n"
                         "sqc2     $vf10, 0(%1)"
                         :
                         : "r"(r0), "r"(v0)
                         : "memory");
    }
    rcbgPSimCreateFromOMD(sim, (sptr)mdl, v0[0]);
    n = key->anchorCount;
    if (n >= 5) {
        n = 4;
    }
    rcbgPSimSetInitCnt(w->simulation, n);
    for (i = 0; i < n; i++) {
        T6_LtGrp *grp = 0;
        s32 *buf;
        s32 j;

        switch (i) {
        case 0:
            grp = &g_PppCurrentHeapMgr->grp[key->group[0]];
            break;
        case 1:
            grp = &g_PppCurrentHeapMgr->grp[key->group[1]];
            break;
        case 2:
            grp = &g_PppCurrentHeapMgr->grp[key->group[2]];
            break;
        case 3:
            grp = &g_PppCurrentHeapMgr->grp[key->group[3]];
            break;
        }
        buf = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, grp->n * sizeof(*buf));
        if (buf == 0) {
            return 0;
        }
        for (j = 0; j < grp->n; j++) {
            buf[j] = DISC_PTR(u16, grp->idx)[j];
        }
        rcbgPSimAddNail(w->simulation, i, buf, grp->n);
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, buf);
    }
    if (key->useDamping != 0) {
        rcbgPSimAddDamp(w->simulation, key->damping);
    }
    if (key->useGravity != 0) {
        v0[0] = key->gravity.x;
        v0[1] = key->gravity.y;
        v0[2] = key->gravity.z;
        *(u32 *)&v0[3] = 0;
        rcbgPSimAddGravity(w->simulation, v0);
    }
    if (key->useWind != 0) {
        v1.x = key->direction.x;
        v1.y = key->direction.y;
        v1.z = key->direction.z;
        *(u32 *)&v1.w = 0;
        v2.x = key->variation.x;
        v2.y = key->variation.y;
        v2.z = key->variation.z;
        *(u32 *)&v2.w = 0;
        rcbgPSimAddWind(w->simulation, &v1, &v2, key->windInterval);
    }
    drawFlags = &rcbgPSimGetDrawRequest(w->simulation)->flags;
    *drawFlags = 4;
    if (key->b74 != 0) {
        *drawFlags = 0x14;
    }
    if (key->useMatrix != 0) {
        *drawFlags = (*drawFlags & ~0x10) | 0x2000;
    }
    if (key->b76 != 0) {
        *drawFlags |= 0x200;
    }
    if (key->b77 != 0) {
        *drawFlags |= 8;
    }
    if (key->b78 == 0) {
        *drawFlags |= 0x20;
    }
    w->event = key;
    w->u.offset = w->u.velocity = w->u.acceleration = w->v.offset = w->v.velocity = w->v.acceleration = 0.0f;
    return 1;
}

void pppDrawMdlPSimCon(ScriptWork *base, T6_PrEnt *ctx) {
    YanagiSimulationWork *w = SLOT_WORK(YanagiSimulationWork, base, ctx, 2);

    w->simulation = 0;
    w->event = 0;
}

void pppDrawMdlPSimCon2(ScriptWork *base, T6_PrEnt *ctx)
{
    YanagiSimulationWork *w = SLOT_WORK(YanagiSimulationWork, base, ctx, 2);

    w->u.velocity = w->u.acceleration = w->v.velocity = w->v.acceleration = 0.0f;
}

void pppDrawMdlPSimDes(ScriptWork *base, T6_PrEnt *ctx) {
    YanagiSimulationWork *w = SLOT_WORK(YanagiSimulationWork, base, ctx, 2);

    if (w->simulation != 0) {
        rcbgPSimClearOMD(w->simulation);
        rcbgPSimDelete(w->simulation);
        w->simulation = 0;
    }
}


/* DEBT(FAKE): alias the handle so EE GCC keeps its load after the draw stores. */
typedef union SimulationHandle {
    R2ObjA8 *simulation;
    u32 word;
} SimulationHandle;

void pppDrawMdlPSimDraw(ScriptWork *base, SimulationEvent *k, T6_PrEnt *ctx)
{
    R2ObjA8 *sim;
    float mat[16] __attribute__((aligned(16)));
    YanagiSimulationWork *w;
    OmdH *mdl;
    OpMdDrawReq *draw;
    uptr packetAddress;
    T6_LtPt *points;
    void *normals;

    w = SLOT_WORK(YanagiSimulationWork, base, ctx, 2);
    if (k->model == 0xFFFF) {
        return;
    }
    mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->model].shape);
    if (mdl == 0) {
        return;
    }
    if (w->event == 0) {
        if (pppDrawMdlPSimInit(base, k, w) == 0) {
            return;
        }
    }
    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            w->u.offset += k->u.offset;
            w->u.velocity += k->u.velocity;
            w->u.acceleration += k->u.acceleration;
            w->v.offset += k->v.offset;
            w->v.velocity += k->v.velocity;
            w->v.acceleration += k->v.acceleration;
        }
        w->u.velocity += w->u.acceleration;
        w->u.offset += w->u.velocity;
        w->v.velocity += w->v.acceleration;
        w->v.offset += w->v.velocity;
        w->u.offset = (float)func_002E8D40((double)w->u.offset, 32768.0);
        w->v.offset = (float)func_002E8D40((double)w->v.offset, 32768.0);
    }
    draw = rcbgPSimGetDrawRequest(w->simulation);
    MMI_MUL_COLOR(draw->color.channel, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw->color.channel[3] == 0) {
        return;
    }
    draw->workBuffer = g_SgPacketPtr;
    if ((u8)k->drawId == 0xFF) {
        draw->drawId = omdDrawId(mdl);
    } else {
        draw->drawId = k->drawId;
    }
    draw->x0A = 0;
    {
        float u = w->u.offset * 65536.0f;
        float v = w->v.offset * 65536.0f;
        draw->textureOffsets.packed = 0;
        draw->uv.offset.u = (s32)u;
        draw->uv.offset.v = (s32)v;
    }
    if (k->useMatrix != 0) {
        draw->viewMatrix = mat;
        sceVu0MulMatrix(mat, g_pppWorldViewMatrix, base->m10);
    } else {
        draw->viewMatrix = 0;
    }
    draw->specular = 0;
    packetAddress = *(uptr *)&g_pppPacketPtr; /* DEBT(CAST): read the packet address as an integer to retain the original load order */
    normals = base->normals;
    points = base->pts;
    draw->packet = (u8 *)packetAddress;
    draw->geometry.tables.points = points;
    draw->geometry.tables.normals = normals;
    draw->localMatrix = base->m10;
    sim = ((SimulationHandle *)w)->simulation;
    draw->secondMatrix = 0;
    draw->x40 = 0;
    draw->matrix = base->m50;
    draw->lightColors = g_pppLightColors.vectors;
    draw->lightPositions = g_pppLightPositions.vectors;
    rcbgPSimProc(sim);
    g_pppPacketPtr = op1_md_draw((OmdH *)mdl, draw);
}


void pppDrawRainRespawnDrop(YanagiStreak *m, YanagiFieldKey *key, float *pos, int a) {
    float *p1;
    float *p2;
    float f;
    s32 v;

    m->pos[0] = pos[0] + op_random(key->radius);
    m->pos[1] = pos[1] + op_random(key->radius);
    m->pos[2] = pos[2] + op_random(key->radius);
    m->pos[3] = 1.0f;
    switch (a) {
    case 1:
        m->pos[0] = pos[0] - key->radius;
        break;
    case 2:
        m->pos[0] = pos[0] + key->radius;
        break;
    case 3:
        m->pos[1] = pos[1] - key->radius;
        break;
    case 4:
        m->pos[1] = pos[1] + key->radius;
        break;
    case 5:
        m->pos[2] = pos[2] - key->radius;
        break;
    case 6:
        m->pos[2] = pos[2] + key->radius;
        break;
    }
    p1 = m->vel;
    p2 = m->ofs;
    m->vel[0] = key->velocity[0];
    m->vel[1] = key->velocity[1];
    m->vel[2] = key->velocity[2];
    m->vel[3] = 0.0f;
    KeVecAddRandom(p1, key->variation, 0);
    VU0_COPY_VEC_VF31(p2, p1);
    sceVu0Normalize(p2, p2);
    f = -(key->length + op_random(key->lengthVariation));
    __asm__ volatile("mfc1     %0, %1\n"
                     "lqc2     $vf31, 0(%2)\n"
                     "qmtc2.ni %0, $vf30\n"
                     "vmulx.xyz $vf31, $vf31, $vf30x\n"
                     "sqc2     $vf31, 0(%2)"
                     : "=&r"(v)
                     : "f"(f), "r"(p2)
                     : "memory");
}

int pppDrawRainAlloc(YanagiFieldKey *key, YanagiFieldWork *w)
{
    float buf[4];
    YanagiStreak *m;
    u32 i;

    pppDrawRainGetCameraPos(buf);
    m = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, key->count * sizeof(*m));
    w->particles = m;
    if (m == 0) {
        return 0;
    }
    for (i = 0; i < key->count; i++) {
        pppDrawRainRespawnDrop(m, key, buf, 0);
        m++;
    }
    w->key = key;
    return 1;
}

void pppDrawRainCon(ScriptWork *base, T6_PrEnt *ctx) {
    YanagiFieldWork *w = SLOT_WORK(YanagiFieldWork, base, ctx, 1);

    w->key = 0;
    w->particles = 0;
}

void pppDrawRainDes(ScriptWork *base, T6_PrEnt *ctx) {
    YanagiFieldWork *w = SLOT_WORK(YanagiFieldWork, base, ctx, 1);

    if (w->particles != 0) {
        pppMemFree(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, w->particles);
        w->particles = 0;
    }
}

void pppDrawRainDraw(ScriptWork *base, YanagiFieldKey *k, T6_PrEnt *ctx)
{
    YanagiFieldWork *w = SLOT_WORK(YanagiFieldWork, base, ctx, 1);

    if (w->key == 0 && pppDrawRainAlloc(k, w) == 0) {
        return;
    }
    pppDrawRainStep(base, k, ctx);
    pppDrawRainLines(base, k, ctx);
}

void pppDrawRainStep(ScriptWork *base, YanagiFieldKey *k, T6_PrEnt *ctx)
{
    float center[4];
    float minv[4];
    float maxv[4];
    float tmp[4];
    YanagiStreak *p;
    u32 i;
    float r;

    p = SLOT_WORK(YanagiFieldWork, base, ctx, 1)->particles;
    pppDrawRainGetCameraPos(center);
    r = k->radius;
    minv[0] = center[0] - r;
    minv[1] = center[1] - r;
    minv[2] = center[2] - r;
    maxv[0] = center[0] + r;
    maxv[1] = center[1] + r;
    maxv[2] = center[2] + r;
    for (i = 0; i < k->count; i++, p++) {
        float *v1 = p->vel;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyzw $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%0)"
                         :
                         : "r"(p->pos), "r"(v1)
                         : "memory");
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyzw $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%2)"
                         :
                         : "r"(p->pos), "r"(p->ofs), "r"(tmp)
                         : "memory");
        if (p->pos[0] < minv[0] && tmp[0] < minv[0]) {
            pppDrawRainRespawnDrop(p, k, center, 2);
        }
        if (p->pos[1] < minv[1] && tmp[1] < minv[1]) {
            pppDrawRainRespawnDrop(p, k, center, 4);
        }
        if (p->pos[2] < minv[2] && tmp[2] < minv[2]) {
            pppDrawRainRespawnDrop(p, k, center, 6);
        }
        if (p->pos[0] > maxv[0] && tmp[0] > maxv[0]) {
            pppDrawRainRespawnDrop(p, k, center, 1);
        }
        if (p->pos[1] > maxv[1] && tmp[1] > maxv[1]) {
            pppDrawRainRespawnDrop(p, k, center, 3);
        }
        if (p->pos[2] > maxv[2] && tmp[2] > maxv[2]) {
            pppDrawRainRespawnDrop(p, k, center, 5);
        }
    }
}

void sceVu0DivVectorXYZ(void *dst, void *src, float s);
int sceVu0ClipScreen(void *v);

void pppDrawRainLines(ScriptWork *base, YanagiFieldKey *k, T6_PrEnt *ctx)
{
    float v0[4];
    float v1[4];
    float col[4];
    s32 iv4[4];
    s32 iv0[4];
    struct W3Whole m1;
    struct W3Whole m2;
    ParticleGifPacket pkt;
    YanagiStreak *p;
    s16 *c;
    Qword *q;
    u32 i;

    pkt.base = (Qword *)g_pppPacketPtr;
    q = pkt.cursor = pkt.base + 1;
    p = SLOT_WORK(YanagiFieldWork, base, ctx, 1)->particles;
    c = SLOT_WORK(s16, base, ctx, 0);
    pkt.capacityBytes = 0x7FFFFFFF;
    ScreenProjection(&m1);
    sceVu0MulMatrix(&m1, &m1, g_pppCameraMatrix);
    sceVu0MulMatrix(&m2, g_pppScreenMatrix, g_pppCameraMatrix);
    col[0] = (c[0] * ppvMng->scale[0]) >> 19;
    col[1] = (c[1] * ppvMng->scale[1]) >> 19;
    col[2] = (c[2] * ppvMng->scale[2]) >> 19;
    col[3] = (c[3] * ppvMng->scale[3]) >> 19;
    q->ul64[0] = 0x1000000000000001ULL;
    q->ul64[1] = 0xE;
    q++;
    q->ul64[0] = 0x44;
    q->ul64[1] = 0x42;
    q++;
    for (i = 0; i < k->count; i++, p++) {
        float *ofs;
        VU0_COPY_VEC_VF31(v0, p->pos);
        ofs = p->ofs;
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "lqc2     $vf30, 0(%1)\n"
                         "vadd.xyzw $vf31, $vf31, $vf30\n"
                         "sqc2     $vf31, 0(%2)"
                         :
                         : "r"(p->pos), "r"(ofs), "r"(v1)
                         : "memory");
        if (prcClipVertex((char *)&m1, (char *)v0, 2) == 0) {
            sceVu0ApplyMatrix(v0, &m2, v0);
            sceVu0DivVectorXYZ(v0, v0, v0[3]);
            sceVu0ApplyMatrix(v1, &m2, v1);
            sceVu0DivVectorXYZ(v1, v1, v1[3]);
            if (sceVu0ClipScreen(v0) == 0 && sceVu0ClipScreen(v1) == 0) {
                s32 *p4 = iv4;
                s32 *p0;
                q->ul64[0] = 0x4024C00000000001ULL;
                q->ul64[1] = 0x5151;
                q++;
                q->ui32[0] = (s32)col[0];
                q->ui32[1] = (s32)col[1];
                q->ui32[2] = (s32)col[2];
                q->ui32[3] = (s32)col[3];
                q++;
                VU0_FTOI4_VF31(p4, v0);
                p0 = iv0;
                __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                                 "vftoi0.xyzw $vf31, $vf31\n"
                                 "sqc2     $vf31, 0(%1)"
                                 :
                                 : "r"(v0), "r"(p0)
                                 : "memory");
                q->ui32[0] = iv4[0];
                q->ui32[1] = iv4[1];
                q->ui32[2] = iv0[2];
                q->ui32[3] = 0;
                q++;
                q->ui32[0] = (s32)col[0];
                q->ui32[1] = (s32)col[1];
                q->ui32[2] = (s32)col[2];
                q->ui32[3] = 0;
                q++;
                __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                                 "vftoi4.xyzw $vf31, $vf31\n"
                                 "sqc2     $vf31, 0(%1)\n"
                                 "lqc2     $vf31, 0(%0)\n"
                                 "vftoi0.xyzw $vf31, $vf31\n"
                                 "sqc2     $vf31, 0(%2)"
                                 :
                                 : "r"(v1), "r"(p4), "r"(p0)
                                 : "memory");
                q->ui32[0] = iv4[0];
                q->ui32[1] = iv4[1];
                q->ui32[2] = iv0[2];
                q->ui32[3] = 0;
                q++;
            }
        }
    }
    pkt.cursor = q;
    prcPacketDataClose(&pkt);
    g_pppPacketPtr = (u8 *)(++pkt.cursor);
    prcPacketDataDraw(&pkt);
}


void pppDrawRainGetCameraPos(void *buf) {
    struct {
        char pad[0x30];
        u_long128 v;
    } t;

    sceVu0InversMatrix(&t, g_pppCameraMatrix);
    VU0_COPY_VEC_VF31(buf, &t.v);
}

/* This property keeps the first event until the object slot is reset. */
void pppDrawSpriteInit(PropertyEvent *event, PropertyEvent **slot)
{
    *slot = event;
}

void pppDrawSpriteCon(ScriptWork *base, T6_PrEnt *ctx)
{
    *SLOT_WORK(PropertyEvent *, base, ctx, 1) = 0;
}

void pppDrawSpriteDes(void) {
}

void pppDrawSprite(ScriptWork *base, PropertyEvent *ev, T6_PrEnt *ctx)
{
    PropertyEvent **w = SLOT_WORK(PropertyEvent *, base, ctx, 1);

    if (*w == 0) {
        pppDrawSpriteInit(ev, w);
        __asm__(""); /* DEBT(ORDER): keep the callback from becoming a tail jump. */
    }
}

typedef struct YanagiMotionKey {
    u32 frame;
    u32 model;
    ParticleUvMotion uv;
    u8 animId, frameDelay;
    u16 drawId;
    u8 flag10, flag2000, flag200, flag8, disable20, mode;
} YanagiMotionKey;

typedef struct YanagiMotion {
    Vec4 matrix[4];
    Vec4 translation;
    Vec4 rotation;
    Vec4 step;
    ParticleUvMotion uv;
    YanagiMotionKey *key;
    ParticleTextureCursor animation;
    u8 useUvStep;
} YanagiMotion;

void pppDrawMdlCameraTex(YanagiMotionKey *k, YanagiMotion *w) {
    OmdH *shape;
    W3ImgPair *anim;
    float f0;
    u32 delay;

    if (k->model != 0xFFFF) {
        shape = DISC_PTR(OmdH, (k->model + g_PppCurrentHeapMgr->res)->shape);
        if (shape == 0) {
            return;
        }
        sceVu0UnitMatrix(w->matrix);
        VU0_STORE_UNIT_W(&w->translation);
        VU0_STORE_UNIT_W(&w->rotation);
        VU0_STORE_UNIT_W(&w->step);
        f0 = 0.0f;
        w->key = k;
        w->uv.av = f0;
        w->uv.vv = f0;
        w->uv.v = f0;
        w->uv.au = f0;
        w->uv.vu = f0;
        w->uv.u = f0;
        delay = k->frameDelay;
        w->animation.count = 0;
        w->animation.elapsed = delay;
        w->animation.frame = 0;
        anim = Yn_FpTrxTexGet(k->animId);
        if (anim != 0) {
            Yn_FpTrxTexSetAddr(anim, omdTextureGroup(shape)->texture.tex0.reg);
            w->animation.count = w->animation.frame = Yn_FpTrxTexGetCnt(anim);
        }
        w->useUvStep = 0;
    }
}

void pppDrawMdlCameraCon(ScriptWork *base, T6_PrEnt *ctx)
{
    SLOT_WORK(YanagiMotion, base, ctx, 2)->key = 0;
}

void pppDrawMdlCameraCon2(ScriptWork *base, T6_PrEnt *ctx)
{
    YanagiMotion *w = SLOT_WORK(YanagiMotion, base, ctx, 2);

    w->uv.vu = w->uv.au = w->uv.vv = w->uv.av = 0.0f;
}

void pppDrawMdlCameraDes(void) {
}


#define MUL_COL_275500(dst_p, src_p, mng_p) \
    __asm__ volatile("ld       $8, 0(%0)\n\t" \
                     "ld       $9, 0(%1)\n\t" \
                     "pextlh   $8, $0, $8\n\t" \
                     "pextlh   $9, $0, $9\n\t" \
                     "pmulth   $8, $8, $9\n\t" \
                     "psrlw    $8, $8, 19\n\t" \
                     "ppach    $8, $0, $8\n\t" \
                     "ppacb    $8, $0, $8\n\t" \
                     "sw       $8, 0(%2)" \
                     : \
                     : "r"(src_p), "r"(mng_p), "r"(dst_p) \
                     : "$8", "$9", "memory")

#define VU0_LEN_275500(src, tmp) \
    __asm__ volatile("lqc2     $vf10, 0(%0)\n\t" \
                     "vmul.xyz $vf10, $vf10, $vf10\n\t" \
                     "vmove.xyz $vf9, $vf10\n\t" \
                     "vaddx.y  $vf9, $vf9, $vf9x\n\t" \
                     "vaddy.z  $vf9, $vf9, $vf9y\n\t" \
                     "vsqrt    Q, $vf9z\n\t" \
                     "vwaitq\n\t" \
                     "vaddq.x  $vf10, $vf0, Q\n\t" \
                     "sqc2     $vf10, 0(%1)" \
                     : \
                     : "r"(src), "r"(tmp) \
                     : "memory")

void pppDrawMdlCameraDraw(ScriptWork *base, YanagiMotionKey *k, T6_PrEnt *ctx)
{
    register Vec4 *b20 __asm__("$3"); /* DEBT(REG): stage the second and third basis rows in v1 */
    OpMdDrawReq draw;
    float rot[4] __attribute__((aligned(16)));
    float trans[4] __attribute__((aligned(16)));
    float scale[4] __attribute__((aligned(16)));
    Vec4 matA[4] __attribute__((aligned(16)));
    Vec4 matB[4] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float matC[16] __attribute__((aligned(16)));
    float matD[16] __attribute__((aligned(16)));
    YanagiMotion *w;
    OmdH *mdl;
    Vec4 *b10;
    register float *tmp_p __asm__("$4"); /* DEBT(REG): keep the VU length result address in a0 across all three stores */
    float len;

    w = SLOT_WORK(YanagiMotion, base, ctx, 2);
    if (k->model == 0xFFFF) {
        return;
    }
    mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->model].shape);
    if (mdl == 0) {
        return;
    }
    if (w->key == 0) {
        pppDrawMdlCameraTex(k, w);
    }
    if (g_pppUpdatePaused == 0) {
        if (w->useUvStep == 0) {
            if (k->frame == (u32)base->frameTime) {
                w->uv.u += k->uv.u;
                w->uv.vu += k->uv.vu;
                w->uv.au += k->uv.au;
                w->uv.v += k->uv.v;
                w->uv.vv += k->uv.vv;
                w->uv.av += k->uv.av;
            }
            w->uv.vu += w->uv.au;
            w->uv.u += w->uv.vu;
            w->uv.vv += w->uv.av;
            w->uv.v += w->uv.vv;
        } else {
            w->uv.u += w->step.x;
            w->uv.v += w->step.y;
        }
        w->uv.u = (float)func_002E8D40((double)w->uv.u, 32768.0);
        w->uv.v = (float)func_002E8D40((double)w->uv.v, 32768.0);
        if (k->frameDelay != 0) {
            w->animation.elapsed++;
            if (w->animation.elapsed >= k->frameDelay) {
                W3ImgPair *anim = Yn_FpTrxTexGet(k->animId);
                if (anim != 0) {
                    w->animation.elapsed = 0;
                    PARTICLE_ADVANCE_TEXTURE(anim, w->animation);
                }
            }
        }
    }
    rot[0] = w->rotation.x * 651.89862060546875f;
    rot[1] = w->rotation.y * 651.89862060546875f;
    rot[2] = w->rotation.z * 651.89862060546875f;
    rot[3] = 0.0f;
    VU0_STORE_UNIT_W(trans);
    b10 = base->m10;
    tmp_p = tmp;
    VU0_LEN_275500(b10, tmp_p);
    len = tmp[0];
    {
        b20 = &base->m10[1];
        scale[0] = len;
        VU0_LEN_275500(b20, tmp_p);
    }
    scale[1] = len;
    {
        b20 = &base->m10[2];
        VU0_LEN_275500(b20, tmp_p);
    }
    {
        float one = 1.0f;
        scale[2] = len;
        scale[3] = one;
    }
    sceVu0UnitMatrix(matA);
    MUL_COL_275500(draw.color.channel, SLOT_WORK(s16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    draw.flags = 0;
    if (k->mode & 2) {
        draw.flags = 4;
    } else if (k->mode & 1) {
        draw.flags = 0x80;
    }
    if (k->flag10 != 0) {
        draw.flags |= 0x10;
    }
    if (k->flag2000 != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
    }
    if (k->flag200 != 0) {
        draw.flags |= 0x200;
    }
    if (k->flag8 != 0) {
        draw.flags |= 0x8;
    }
    if (k->disable20 == 0) {
        draw.flags |= 0x20;
    }
    draw.workBuffer = g_SgPacketPtr;
    if ((u8)k->drawId == 0xFF) {
        draw.drawId = omdDrawId(mdl);
    } else {
        draw.drawId = k->drawId;
    }
    draw.lightPositions = g_pppLightPositions.vectors;
    {
        register T6_LtPt *s90 __asm__("$5") = base->pts; /* DEBT(REG): stage the point table in a1 before setting up the draw call */
        draw.geometry.tables.points = s90;
    }
    draw.lightColors = g_pppLightColors.vectors;
    draw.geometry.tables.normals = base->normals;
    draw.uv.offset.u = (s32)(w->uv.u * 65536.0f);
    draw.x0A = 0;
    draw.uv.offset.v = (s32)(w->uv.v * 65536.0f);
    draw.textureOffsets.packed = 0;
    draw.specular = 0;
    draw.matrix = matC;
    draw.secondMatrix = 0;
    draw.localMatrix = b10;
    draw.viewMatrix = matD;
    draw.x40 = 0;
    sceVu0InversMatrix(matB, g_pppCameraMatrix);
    matA[3].x = matB[3].x + w->translation.x;
    matA[3].y = matB[3].y + w->translation.y;
    matA[3].z = matB[3].z + w->translation.z;
    op_rt_m_yxz(w->matrix, matA, rot, trans);
    sceVu0MulMatrix(matD, w->matrix, b10);
    sceVu0MulMatrix(matD, g_pppCameraMatrix, matD);
    sceVu0MulMatrix(matC, g_pppScreenMatrix, matD);
    draw.packet = g_pppPacketPtr;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

int pppDrawShapeFieldCameraAlloc(T6_PObj *o, PtEmitterB *k, T6_PrEnt *ctx)
{
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

    s->parts = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, k->count * sizeof(*s->parts));
    if (s->parts == 0) {
        return 0;
    }
    func_002EF0D0(s->parts, 0, k->count * sizeof(*s->parts));
    s->colors = pppMemAlloc(&g_PppCurrentHeapMgr->main, &g_PppCurrentHeapMgr->sub, s->nrec * sizeof(*s->colors));
    if (s->colors == 0) {
        return 0;
    }
    func_002EF0D0(s->colors, 0, s->nrec * sizeof(*s->colors));
    return 1;
}

void pppDrawShapeFieldCameraCon(T6_PObj *o, T6_PrEnt *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

    sceVu0UnitMatrix(s->matrix);
    s->delay = 0;
    s->next = 0;
    s->parts = 0;
    s->colors = 0;
    s->nrec = (life->len - life->start) / 4096 + 1;
    s->done = 0;
}

void pppDrawShapeFieldCameraDes(T6_PObj *base, T6_PrEnt *ctx)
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

void pppDrawShapeFieldCameraEmit(T6_PObj *o, PtEmitterB *k, T6_PrEnt *ctx);
void pppDrawShapeFieldCameraStep(PtEmitterB *e, PtOwnerB *o);

void pppDrawShapeFieldCameraDraw(T6_PObj *o, PtEmitterB *k, T6_PrEnt *ctx)
{
    T6_PLife *life = *o->life;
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
    if (s->parts == 0 && !pppDrawShapeFieldCameraAlloc(o, k, ctx)) {
        return;
    }
    t = o->t;
    n = t / 4096;
    if (s->done == 0 && n < s->nrec) {
        src = SLOT_WORK(ParticleColor16, o, ctx, 1);
        s->colors[n].channel[0] = src->channel[0];
        s->colors[n].channel[1] = src->channel[1];
        s->colors[n].channel[2] = src->channel[2];
        s->colors[n].channel[3] = src->channel[3];
    }
    if (t >= life->len - 0x1000) {
        p = s->parts;
        n = k->count;
        for (i = 0; i < n; i++, p++) {
            if (p->flags & 1) {
                break;
            }
        }
        if (i < n) {
            o->t = t - 0x1000;
        }
        s->done = 1;
    }
    if (g_pppUpdatePaused == 0) {
        if (ppvMng->stopMode == 0) {
            pppDrawShapeFieldCameraEmit(o, k, ctx);
        }
        pppDrawShapeFieldCameraRender(o, k, ctx, s);
        pppDrawShapeFieldCameraStep(k, s);
    }
}

void pppDrawShapeFieldCameraInitParticle(Particle *p, PtEmitterB *k, T6_PSysB *s)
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

void pppDrawShapeFieldCameraEmit(T6_PObj *o, PtEmitterB *k, T6_PrEnt *ctx)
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
        Vec4 *position;
        pppDrawShapeFieldCameraInitParticle(p, k, s);
        position = &p->position;
        VU0_COPY_VEC_VF31(position, mat[3]);
        KeVecAddRandom(&position->x, k->spread, k->spreadMode);
        if (++s->next >= (u32)k->count) {
            s->next = 0;
        }
    }
    s->delay = k->draw.interval - 1;
}


void pppDrawShapeFieldCameraRender(T6_PObj *o, PtEmitterB *k, T6_PrEnt *ctx, T6_PSysB *s)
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
            MMI_MUL_COLOR(shapeWork.draw.color.channel, &s->colors[part->age], ppvMng->scale);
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


void pppDrawShapeFieldCameraStep(PtEmitterB *e, PtOwnerB *o)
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
