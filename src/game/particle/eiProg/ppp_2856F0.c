/* tu_307 0x2856f0-0x288570: low; ~ppp (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "../particle_angle.h"

void KeBornPtOriTimed_Step(ScriptWork *base, const ParticlePointEvent *event, T6_PrEnt *ctx) {
    const ParticleOrientationKey *ev = &event->orientation;
    ParticleTimedPoints *w;
    int cnt;

    if (g_pppUpdatePaused == 0) {
        cnt = ev->burst.gate.interval;
        if (cnt != 0) {
            w = SLOT_WORK(ParticleTimedPoints, base, ctx, 0);
            if (w->remaining != 0) {
                w->remaining--;
            } else {
                w->remaining = cnt;
                if (ev->position.classIndex != SCRIPT_CLASS_NONE && ev->orientation.classIndex != SCRIPT_CLASS_NONE) {
                    if (KeBornPtBurst(base, event, KeBornPtOriTimed_Spawn, &w->nextPoint,
                                    ev->groupIndex, ev->burst.randomOrder, ev->burst.count)) {
                        w->remaining--;
                    }
                }
            }
        }
    }
}

void KeBornPtOriTimed_Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleTimedPoints *w = SLOT_WORK(ParticleTimedPoints, base, ctx, 0);

    w->nextPoint = 0;
    w->remaining = 0;
}

typedef struct {
    Vec4 *previous;
    u8 pad4[4];
    float step;
} ParticleInterpolationWork;

void KeBornPtCmlp(ScriptWork *base, const ParticleInterpolateKey *p, T6_PrEnt *ctx, ScriptWork **out) {
    T6_PrCls *e = SCRIPT_WORK_CLASS(&p->position);
    ScriptWork *m;
    Vec4 *position;
    ParticleInterpolationWork *work;
    float remaining, step;
    Vec4 previous, delta, offset;

    if (e == 0) {
        *out = 0;
    } else {
        m = pppCreatePObject(ppvMng, e);
        *out = m;
        if (m == 0) {
            return;
        }
        m->user = base;
    }
    position = SCRIPT_WORK_FIELD(*out, &p->position);
    KeVu0CopyVecXYZ(position, SLOT_WORK(Vec4, base, ctx, 1));
    work = SLOT_WORK(ParticleInterpolationWork, base, ctx, 0);
    if (work->previous == 0) {
        work->step = 1.0f / (float)(p->count + 1);
    } else {
        sceVu0CopyVector(&previous, work->previous);
        sceVu0SubVector(&delta, position, &previous);
        remaining = p->count;
        step = work->step;
        while (remaining > 0.0f) {
            Vec4 *sample;
            float t;

            e = SCRIPT_WORK_CLASS(&p->position);
            if (e == 0) {
                *out = 0;
            } else {
                m = pppCreatePObject(ppvMng, e);
                *out = m;
                if (m == 0) {
                    return;
                }
                m->user = base;
            }
            t = step * remaining;
            sample = SCRIPT_WORK_FIELD(*out, &p->position);
            remaining -= 1.0f;
            sceVu0ScaleVector(&offset, &delta, t);
            KeVu0AddVecXYZ(sample, &previous, &offset);
        }
    }
    work->previous = position;
}

void pppKeBornPtCmpl(ScriptWork *base, const ParticleInterpolateKey *p, T6_PrEnt *ctx) {
    ScriptWork *out;

    if (g_pppUpdatePaused == 0) {
        if (p->position.classIndex != SCRIPT_CLASS_NONE && p->w10 != 0xFFFFFFFF) {
            KeBornPtCmlp(base, p, ctx, &out);
        }
    }
}

void pppKeBornPtCmplCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleInterpolationWork *w = SLOT_WORK(ParticleInterpolationWork, base, ctx, 0);

    w->previous = 0;
}

int KeDirAtan2(const Vec4 *v, float *out)
{
    return particleDirectionAngle(v, out);
}

float KeVu0Sqrt(float x);
extern double D_00574408;
extern double D_00574410;

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-allocated $at. */
void KeDirAngle_Step(ScriptWork *base, PropertyEvent *unused, T6_PrEnt *ctx) {
    Vec4 *direction;
    s32 *angles;
    float y, x;
    Vec4 v;
    float out;

    if (g_pppUpdatePaused == 0) {
        direction = SLOT_WORK(Vec4, base, ctx, 1);
        y = direction->y;
        x = direction->x;
        if (y != 0.0f || x != 0.0f || direction->z != 0.0f) {
            angles = SLOT_WORK(s32, base, ctx, 0);
            v.x = -y;
            v.y = x;
            if (KeDirAtan2(&v, &out) != 0) {
                double scaled = func_002ED038(out * 32768.0f);
                double d;
                __asm__ volatile(".set noat; lui $1, %%hi(D_00574408); ld %0, %%lo(D_00574408)($1); .set at" : "=r"(d));
                angles[2] = func_002EC2A0(func_002EBF18(scaled, d));
            }
            v.x = KeVu0Sqrt(y * y + x * x);
            v.y = -direction->z;
            if (KeDirAtan2(&v, &out) != 0) {
                double scaled = func_002ED038(out * 32768.0f);
                double d;
                __asm__ volatile(".set noat; lui $1, %%hi(D_00574410); ld %0, %%lo(D_00574410)($1); .set at" : "=r"(d));
                angles[0] = func_002EC2A0(func_002EBF18(scaled, d));
            }
        }
    }
}


void pppTexFade_Step(ScriptWork *base, PppTexFadeParam *key, T6_PrEnt *ctx) {
    float value;
    float velocity;
    float acceleration;
    s32 id;
    s32 off;
    u32 tex;
    GsLoadImage *image;
    ParticleFadePacket *packet;
    ParticleFadeWork *w;

    w = SLOT_WORK(ParticleFadeWork, base, ctx, 2);
    if (g_pppUpdatePaused == 0) {
        acceleration = w->acceleration;
        velocity = w->velocity + acceleration;
        value = w->value + velocity;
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
        off = key->palette * 4;
        tex = PARTICLE_RESOURCE(id)->tex0Hi;
        image = &((ParticleFadePacket *)g_pppPacketPtr)->image;
        sceGsSetDefLoadImage(image, ((tex >> 5) & 0x3FFF) + off, 4, (tex >> 19) & 0xF, 0, 0, 0x10, 0x10);
        PARTICLE_SET_FADE_TAG(image);
        packet = (ParticleFadePacket *)g_pppPacketPtr;
        KeMdl_MkTkClut(key->gradient.startColor, key->gradient.endColor, packet->colors, w->value);
        op_packet_add_wot((OpChain10 *)g_pppPacketPtr, PARTICLE_FADE_QWC, 0, 0);
        g_pppPacketPtr = (u8 *)(packet + 1);
        KeMdl_Draw(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), off, 0, 0, 1, 0, ppvMng->scale, ppvMng->specular);
    }
}

void pppTexFade_Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 2);

    w->value = 0.0f;
    w->velocity = 0.0f;
    w->acceleration = 0.0f;
}

#define RESET_FADE_UV(w) \
    ((w)->fade.value = (w)->fade.velocity = (w)->fade.acceleration = \
        (w)->uv.u = (w)->uv.vu = (w)->uv.au = (w)->uv.v = (w)->uv.vv = (w)->uv.av = 0.0f)

#define STEP_FADE_UV(w, key, base) { \
    (w)->fade.velocity += (w)->fade.acceleration; \
    (w)->fade.value += (w)->fade.velocity; \
    (w)->uv.vu += (w)->uv.au; \
    (w)->uv.u += (w)->uv.vu; \
    (w)->uv.vv += (w)->uv.av; \
    (w)->uv.v += (w)->uv.vv; \
    if ((base)->frameTime == (key)->gradient.triggerTime) { \
        (w)->fade.value += (key)->gradient.delta.value; \
        (w)->fade.velocity += (key)->gradient.delta.velocity; \
        (w)->fade.acceleration += (key)->gradient.delta.acceleration; \
        PARTICLE_ADD_UV_MOTION(&(w)->uv, &(key)->delta); \
    } \
}

void pppTexFadeUv_Step(ScriptWork *base, PppTexFadeUvParam *key, T6_PrEnt *ctx) {
    ParticleFadeUvWork *w;
    s32 id;
    s32 off;
    u32 tex;
    GsLoadImage *image;
    ParticleFadePacket *packet;

    w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);
    if (g_pppUpdatePaused == 0) {
        STEP_FADE_UV(w, key, base);
    }
    id = key->gradient.resIdx;
    if (id != 0xFFFF) {
        off = key->palette * 4;
        tex = PARTICLE_RESOURCE(id)->tex0Hi;
        image = &((ParticleFadePacket *)g_pppPacketPtr)->image;
        sceGsSetDefLoadImage(image, ((tex >> 5) & 0x3FFF) + off, 4, (tex >> 19) & 0xF, 0, 0, 0x10, 0x10);
        PARTICLE_SET_FADE_TAG(image);
        packet = (ParticleFadePacket *)g_pppPacketPtr;
        KeMdl_MkTkClut(key->gradient.startColor, key->gradient.endColor, packet->colors, w->fade.value);
        op_packet_add_wot((OpChain10 *)g_pppPacketPtr, PARTICLE_FADE_QWC, 0, 0);
        g_pppPacketPtr = (u8 *)(packet + 1);
        KeMdl_Draw(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), off, (s32)w->uv.u, (s32)w->uv.v, 1, 0, ppvMng->scale, ppvMng->specular);
    }
}

void pppTexFadeUv_Con(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleFadeUvWork *w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);

    RESET_FADE_UV(w);
}


void pppTexFadeFlag_Step(ScriptWork *base, PppTexFadeParam *key, T6_PrEnt *ctx) {
    ParticleFadeWork *w;
    s32 id;
    s32 off;
    u32 tex;
    GsLoadImage *image;
    ParticleFadePacket *packet;
    u32 *colors;

    w = SLOT_WORK(ParticleFadeWork, base, ctx, 2);
    if (g_pppUpdatePaused == 0) {
        w->velocity += w->acceleration;
        w->value += w->velocity;
        if (base->frameTime == key->gradient.triggerTime) {
            w->value += key->gradient.delta.value;
            w->velocity += key->gradient.delta.velocity;
            w->acceleration += key->gradient.delta.acceleration;
        }
    }
    id = key->gradient.resIdx;
    if (id != 0xFFFF) {
        off = key->palette * 4;
        tex = PARTICLE_RESOURCE(id)->tex0Hi;
        image = &((ParticleFadePacket *)g_pppPacketPtr)->image;
        sceGsSetDefLoadImage(image, ((tex >> 5) & 0x3FFF) + off, 4, (tex >> 19) & 0xF, 0, 0, 0x10, 0x10);
        PARTICLE_SET_FADE_TAG(image);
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
        KeMdl_Draw(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), off, 0, 0, key->flags[0], 0, ppvMng->scale, ppvMng->specular);
    }
}

void pppTexFadeFlag_Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 2);

    w->value = 0.0f;
    w->velocity = 0.0f;
    w->acceleration = 0.0f;
}

void pppTexFadeFlagUv_Step(ScriptWork *base, PppTexFadeUvParam *key, T6_PrEnt *ctx) {
    ParticleFadeUvWork *w;
    s32 id;
    s32 off;
    u32 tex;
    GsLoadImage *image;
    ParticleFadePacket *packet;
    u32 *colors;

    w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);
    if (g_pppUpdatePaused == 0) {
        STEP_FADE_UV(w, key, base);
    }
    id = key->gradient.resIdx;
    if (id != 0xFFFF) {
        off = key->palette * 4;
        tex = PARTICLE_RESOURCE(id)->tex0Hi;
        image = &((ParticleFadePacket *)g_pppPacketPtr)->image;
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
        KeMdl_Draw(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), off, (s32)w->uv.u, (s32)w->uv.v, key->flags[0], 0, ppvMng->scale, ppvMng->specular);
    }
}

void pppTexFadeFlagUv_Con(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleFadeUvWork *w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);

    RESET_FADE_UV(w);
}

typedef struct {
    u64 x00;
    u64 x08;
    void *x10;
    void *x14;
    u8 *x18;
    OmdH *x1C;
    float x20;
    int x24;
    u64 x28;
    float *x30;
    float *x34;
    int x38;
    int x3C;
    int x40;
    void *x44;
    int pad48[2];
} Req6630;

typedef struct {
    int id;
    int idx;
    float f8;
    float fC;
    float f10;
    u8 b14;
    u8 b15;
} Ev6630;

typedef struct {
    float f0;
    float f4;
    union {
        float f8;
        int *p8;
    } u;
} Wk6630;

void pppRefract_BuildPackets(Req6630 *req);

#define SCE_GS_SET_TEX0_6630(tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((u64)(tbp0) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) | \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))

void pppRefract_Step(ScriptWork *base, Ev6630 *msg, T6_PrEnt *ctx) {
    T6_ColMgr *mgr = ppvMng;
    int *slot = PROPERTY_SLOTS(ctx);
    void *w2 = (char *)base + (slot[2] + 0xA0);
    Wk6630 *s0 = (Wk6630 *)((char *)base + (slot[0] + 0xA0));
    s16 *t1;
    int a;
    Req6630 req;
    float col[4];
    int dbuf;
    SgDBuffDc *db;
    SgDrawEnv *draw;

    if (g_pppUpdatePaused == 0) {
        s0->f4 += s0->u.f8;
        s0->f0 += s0->f4;
        if (base->frameTime == msg->id) {
            s0->f0 += msg->f8;
            s0->f4 += msg->fC;
            if (msg->b14 < 4) {
                s0->u.f8 += msg->f10;
            }
        }
    }
    if (msg->idx == 0xFFFF) {
        return;
    }
    t1 = (s16 *)((char *)base + (slot[1] + 0xA0));
    a = t1[3] * ppvMng->scale[3];
    if (a == 0) {
        return;
    }
    col[3] = (float)a * 1.4901161e-8f;
    col[0] = (float)(t1[0] * ppvMng->scale[0]) * 1.4901161e-8f;
    col[1] = (float)(t1[1] * ppvMng->scale[1]) * 1.4901161e-8f;
    col[2] = (float)(t1[2] * ppvMng->scale[2]) * 1.4901161e-8f;
    req.x10 = g_pppScreenMatrix;
    req.x14 = w2;
    req.x30 = col;
    req.x34 = col;
    req.x18 = g_pppPacketPtr;
    req.x1C = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[msg->idx].shape);
    req.x20 = s0->f0 * mgr->pose.scale[0];
    req.x24 = msg->b15;
    req.x44 = base->pts;
    if (msg->b14 >= 4 && s0->u.p8 != 0) {
        int v = *s0->u.p8;
        req.x3C = msg->b14 & 8;
        req.x40 = 1;
        req.x38 = v;
    } else {
        req.x40 = 0;
    }
    db = Sg_GetDBuffDC(&dbuf);
    draw = (SgDrawEnv *)((u8 *)db + SG_DRAW_OFFSET((dbuf + msg->b14) & 1));
    if (msg->b14 < 2) {
        req.x08 = SCE_GS_SET_TEX0_6630((draw->ad.frame.data & 0xFF) << 5, (draw->ad.frame.data >> 16) & 0x3F, (draw->ad.frame.data >> 24) & 0x3F, 10, 10, 0, 0, 0, 0, 0, 0, 0);
    } else {
        req.x08 = (((draw->ad.frame.data >> 16) & 0x3F) << 14) | 0x2A8201A00ULL;
    }
    req.x28 = draw->ad.scissor.data;
    req.x00 = draw->ad.xyoffset.data;
    pppRefract_BuildPackets(&req);
    g_pppPacketPtr = req.x18;
    if (msg->b14 >= 4 && s0->u.p8 != 0) {
        *s0->u.p8 = req.x38;
    }
}

void pppRefract_Con(char *base, T6_PrEnt *ctx) {
    Wkq0w8 *w = SLOT_WORK(Wkq0w8, base, ctx, 0);

    w->q0 = 0;
    w->w8 = 0;
}

void pppRefract_Con2(char *base, T6_PrEnt *ctx) {
    Wkq0w8 *w = SLOT_WORK(Wkq0w8, base, ctx, 0);

    w->q0 = 0;
    w->w8 = 0;
}

#include "ppp_refract_vu0.h"

void *op_spr_alloc(int size);
void op_spr_free(int size);
void op_packet_add_ot_model(void *pkt, int qwc, int z, int mode);

void pppRefract_BuildPackets(Req6630 *req)
{
    int useCache = req->x40;
    int readCache = req->x3C;
    u8 *omd = (u8 *)req->x1C;
    u8 *pts = (u8 *)req->x44;
    u8 *hdr = omd + *(s32 *)(omd + 4);
    u8 *pkt = req->x18;
    u8 *spr;
    u32 cachePtr;
    int refractMode;

    spr = (u8 *)op_spr_alloc(0xE0);
    if (pts == 0) {
        u8 *omd2 = (u8 *)req->x1C;
        pts = omd2 + *(s32 *)(omd2 + 8);
    }

    *(u64 *)(spr + 0x00) = 0xC02DC00000008001ULL;
    *(u64 *)(spr + 0x08) = 0x412412412EEEULL;
    *(u64 *)(spr + 0x10) = req->x08;
    *(u64 *)(spr + 0x18) = 6ULL;
    *(u64 *)(spr + 0x30) = 0x44ULL;
    *(u64 *)(spr + 0x38) = 0x42ULL;
    cachePtr = (u32)req->x38;
    {
        u64 xy = req->x28;
        u64 maxv = ((xy >> 48) & 0x7FFULL) - 1;
        u64 maxu = ((xy >> 16) & 0x7FFULL) - 1;
        u64 minu = xy & 0x7FFULL;
        *(u64 *)(spr + 0x58) = 8ULL;
        *(u32 *)(spr + 0xD0) = cachePtr;
        *(u64 *)(spr + 0x50) = 0xAULL | (minu << 4) | (maxu << 14) | (((xy >> 32) & 0x7FFULL) << 24) | (maxv << 34);
    }
    {
        u64 zbuf = req->x00;
        *(s32 *)(spr + 0xC0) = (s32)((zbuf & 0xFFFF) - 8);
        *(s32 *)(spr + 0xC4) = (s32)(((zbuf >> 32) & 0xFFFF) - 8);
    }
    refractMode = req->x24;
    PPP_REFRACT_INIT_VU0(req->x10, req->x14, req, spr, req->x30, req->x34);

    do {
        s16 count = *(s16 *)(hdr + 2);
        u8 *tri;

        __asm__(""); /* DEBT(ORDER): keep lh count before hdr[1] branch */
        tri = hdr + 0x10;
        if (hdr[1] != 0) {
            break;
        }
        hdr = (u8 *)(count * 0x14 + (uptr)tri);
        if (count > 0) {
            do {
                u16 i0 = *(u16 *)(tri + 0xC);
                u16 i1 = *(u16 *)(tri + 0xE);
                u16 i2 = *(u16 *)(tri + 0x10);
                s16 *p;
                u32 clipped;

                p = (s16 *)(pts + i0 * 6);
                *(s32 *)(spr + 0x60) = p[0];
                *(s32 *)(spr + 0x64) = p[1];
                *(s32 *)(spr + 0x68) = p[2];
                p = (s16 *)(pts + i1 * 6);
                *(s32 *)(spr + 0x70) = p[0];
                *(s32 *)(spr + 0x74) = p[1];
                *(s32 *)(spr + 0x78) = p[2];
                p = (s16 *)(pts + i2 * 6);
                *(s32 *)(spr + 0x80) = p[0];
                *(s32 *)(spr + 0x84) = p[1];
                *(s32 *)(spr + 0x88) = p[2];

                *(float *)(spr + 0x90) = (float)tri[0];
                *(float *)(spr + 0x94) = (float)tri[1];
                *(float *)(spr + 0x98) = (float)tri[2];
                *(float *)(spr + 0x9C) = (float)tri[3];
                *(float *)(spr + 0xA0) = (float)tri[4];
                *(float *)(spr + 0xA4) = (float)tri[5];
                *(float *)(spr + 0xA8) = (float)tri[6];
                *(float *)(spr + 0xAC) = (float)tri[7];
                *(float *)(spr + 0xB0) = (float)tri[8];
                *(float *)(spr + 0xB4) = (float)tri[9];
                *(float *)(spr + 0xB8) = (float)tri[10];
                *(float *)(spr + 0xBC) = (float)tri[11];

                PPP_REFRACT_DRAW_TRI(spr, pkt, useCache, readCache, refractMode, cachePtr, clipped);
                if (clipped == 0) {
                    op_packet_add_ot_model(pkt, 0xE, *(s32 *)(spr + 0xC8) / 0x3000, 0);
                    pkt += 0xE0;
                }
                cachePtr = *(u32 *)(spr + 0xD0) + 0x30;
                *(u32 *)(spr + 0xD0) = cachePtr;
                tri += 0x14;
                count--;
            } while (count > 0);
        }
    } while ((s8)hdr[1] != -1);

    req->x18 = pkt;
    req->x38 = (int)cachePtr;
    op_spr_free(0xE0);
}

/* Two texture-coordinate edges followed by three integer positions. */
#define PPP_LOAD_GRADIENT_ROW(vf, row, buf) \
    __asm__ volatile("lqc2 $vf" #vf ", " #row "*16(%0)" \
                     : : "r"(buf), "m"(((const u_long128 *)(buf))[row]))

static inline void pppBuildTextureGradient(const void *buf)
{
    PPP_LOAD_GRADIENT_ROW(30, 0, buf);
    __asm__ volatile("vmul.xy  $vf28, $vf30, $vf30\n"
                     "vaddy.x  $vf28, $vf28, $vf28y\n"
                     "vsqrt    Q, $vf28x");
    PPP_LOAD_GRADIENT_ROW(31, 1, buf);
    __asm__ volatile("vmul.xy  $vf27, $vf31, $vf31\n"
                     "vaddy.x  $vf27, $vf27, $vf27y\n"
                     "vmove.xyzw $vf11, $vf31\n"
                     "vwaitq\n"
                     "vaddq.x  $vf29, $vf0, Q\n"
                     "vsqrt    Q, $vf27x");
    PPP_LOAD_GRADIENT_ROW(20, 2, buf);
    PPP_LOAD_GRADIENT_ROW(21, 3, buf);
    PPP_LOAD_GRADIENT_ROW(22, 4, buf);
    /* Leave the winding sign in the VU status flags for the caller. */
    __asm__ volatile("vitof0.xyzw $vf20, $vf20\n"
                     "vitof0.xyzw $vf21, $vf21\n"
                     "vitof0.xyzw $vf22, $vf22\n"
                     "vwaitq\n"
                     "vaddq.y  $vf29, $vf0, Q\n"
                     "vdiv     Q, $vf29y, $vf29x\n"
                     "vwaitq\n"
                     "vaddq.z  $vf29, $vf0, Q\n"
                     "vdiv     Q, $vf0w, $vf29x\n"
                     "vsub.xyz $vf21, $vf21, $vf22\n"
                     "vmulz.xyz $vf21, $vf21, $vf29z\n"
                     "vwaitq\n"
                     "vmulq.xy $vf30, $vf30, Q\n"
                     "vdiv     Q, $vf0w, $vf29y\n"
                     "vwaitq\n"
                     "vmulq.xy $vf31, $vf31, Q\n"
                     "vmul.xy  $vf30, $vf30, $vf31\n"
                     "vaddy.x  $vf30, $vf30, $vf30y\n"
                     "vmulx.xyz $vf21, $vf21, $vf30x\n"
                     "vadd.xyz $vf21, $vf22, $vf21\n"
                     "vsub.xyz $vf22, $vf21, $vf20\n"
                     "vsubz.y  $vf0, $vf11, $vf11z\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop\n"
                     "vnop");
}

static inline void pppReverseTextureGradient(void)
{
    __asm__ volatile("vnop\n"
                     "vsubw.x  $vf31, $vf0, $vf0w\n"
                     "vmulx.xyz $vf22, $vf22, $vf31x");
}

static inline void pppStoreTextureNormal(void *buf)
{
    __asm__ volatile("vmul.xyz $vf21, $vf22, $vf22\n"
                     "vaddy.x  $vf21, $vf21, $vf21y\n"
                     "vaddz.x  $vf21, $vf21, $vf21z\n"
                     "vsqrt    Q, $vf21x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf21, $vf0, Q\n"
                     "vdiv     Q, $vf0w, $vf21x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf22, $vf22, Q");
    __asm__ volatile("sqc2 $vf22, 0x20(%1)" : "=m"(((u_long128 *)buf)[2]) : "r"(buf));
}

typedef struct Ev287058 {
    int id;
    u8 pad4[0x20];
    int shape;      /* 0x24 */
    int tri;        /* 0x28 */
    ScriptWorkRef target; /* 0x2C */
    u8 pad34[8];
    int dbg;        /* 0x3C */
} Ev287058;

typedef struct Buf287058 {
    float f[8];
    int i[12];
} Buf287058;

typedef struct KeBmpReq_s {
    void *mtx;
    void *proj;
    u8 *out;
    OmdH *mdl;
    OmdH *mdl2;
    u32 pad14;
    void *col;
    void *v1C;
    void *light;
    s32 dbg;
} KeBmpReq;

extern char g_KeMdlBmpDbgTexAFmt[], g_KeMdlBmpDbgTexBFmt[], g_KeMdlBmpDbgTexCFmt[], g_KeMdlBmpDbgCaseBCAMsg[], g_KeMdlBmpDbgCaseCABMsg[], g_KeMdlBmpDbgCaseABCMsg[], g_KeMdlBmpDbgNormalFmt[];
void sceVu0InversMatrix(void *, void *);
void pppKeMdlBmpDraw(KeBmpReq *req);

#define FABS287(x) ({ double _d = (x); if (func_002EC198(_d, 0.0) < 0) _d = func_002EBC08(0.0, _d); _d; })
#define VTX287(o, k) { _v = &vtx[k]; buf->i[o] = _v->x; buf->i[o + 1] = _v->y; buf->i[o + 2] = _v->z; }

void pppKeMdlBmpBuild(ScriptWork *base, Ev287058 *arg, T6_PrEnt *ctx)
{
    KeBmpReq req;
    float m[4][4];
    float col[4];
    float v[4];
    float m2[4][4];
    OmdPrimH *p;
    Buf287058 *buf;
    OmdGT3 *ent;
    T6_LtPt *vtx;
    char *dst;
    OmdH *q;
    int i;
    int a, b, c;
    int iz;
    u8 type;
    T6_LtPt *_v;
    int i0, i1, i2;
    int flag;

    if (g_pppUpdatePaused == 0 && base->frameTime == arg->id && base->frameTime == 0) {
        if (arg->shape == 0xFFFF) {
            return;
        }
        if (arg->tri == 0xFFFF) {
            return;
        }
        buf = op_spr_alloc(0x50);
        q = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[arg->shape].shape);
        vtx = omdVertices(q);
        q = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[arg->tri].shape);
        p = omdPrimitives(q);
        do {
            ent = (OmdGT3 *)(p + 1);
            i = p->pc;
            if (p->ptype != OMD_GT3) {
                op_spr_free(0x50);
                return;
            }
            p = (OmdPrimH *)(ent + i);
            for (; i > 0; i--, ent++) {
                /* DEBT(ORDER): the three u coordinates are read again into a, b, c after their first use (the
                 * original has the raw loads plus register copies) */
                buf->f[0] = ent->st[2][0] - ent->st[1][0];
                buf->f[4] = ent->st[0][0] - (a = ent->st[2][0]);
                b = ent->st[1][0];
                c = ent->st[0][0];
                buf->i[0] = (float)(b - c);
                buf->f[1] = func_002EC440(FABS287(func_002ED038(buf->f[0])));
                buf->f[5] = func_002EC440(FABS287(func_002ED038(buf->f[4])));
                iz = buf->i[0];
                buf->i[1] = func_002EC2A0(FABS287(func_002EC1E8(iz)));
                if (buf->f[5] > buf->f[1]) {
                    if (buf->f[5] < buf->i[1]) {
                        goto caseb; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    buf->f[0] = buf->f[4];
                    buf->f[1] = ent->st[0][1] - ent->st[2][1];
                    buf->f[4] = b - a;
                    buf->f[6] = ent->st[1][1] - ent->st[2][1];
                    buf->f[5] = buf->f[4] * buf->f[1] / buf->f[0];
                    VTX287(0, ent->v[1]);
                    VTX287(4, ent->v[0]);
                    VTX287(8, ent->v[2]);
                    if (i == arg->dbg) {
                        func_002EF240(g_KeMdlBmpDbgCaseBCAMsg);
                    }
                } else if (buf->f[1] < buf->i[1]) {
                caseb:
                    buf->f[0] = iz;
                    buf->f[1] = ent->st[1][1] - ent->st[0][1];
                    buf->f[4] = a - c;
                    buf->f[6] = ent->st[2][1] - ent->st[0][1];
                    buf->f[5] = buf->f[4] * buf->f[1] / buf->f[0];
                    VTX287(0, ent->v[2]);
                    VTX287(4, ent->v[1]);
                    VTX287(8, ent->v[0]);
                    if (i == arg->dbg) {
                        func_002EF240(g_KeMdlBmpDbgCaseCABMsg);
                    }
                } else {
                    buf->f[4] = c - b;
                    buf->f[1] = ent->st[2][1] - ent->st[1][1];
                    buf->f[6] = ent->st[0][1] - ent->st[1][1];
                    buf->f[5] = buf->f[4] * buf->f[1] / buf->f[0];
                    VTX287(0, ent->v[0]);
                    VTX287(4, ent->v[2]);
                    VTX287(8, ent->v[1]);
                    if (i == arg->dbg) {
                        func_002EF240(g_KeMdlBmpDbgCaseABCMsg);
                    }
                }
                if (i == arg->dbg) {
                    /* DEBT(FAKE): empty asm statement, emits nothing.  The original leaves the delay slot of the
                     * branch above empty (nop); without a barrier here the compiler moves the first instruction of
                     * the call below into it.  No C construct tried (loops, labels, flags, inline test) kept the nop. */
                    __asm__("");
                    func_002EF240(g_KeMdlBmpDbgTexAFmt, ent->st[0][0], ent->st[0][1]);
                    func_002EF240(g_KeMdlBmpDbgTexBFmt, ent->st[1][0], ent->st[1][1]);
                    func_002EF240(g_KeMdlBmpDbgTexCFmt, ent->st[2][0], ent->st[2][1]);
                }
                pppBuildTextureGradient(buf);
                VU0_CFC2_NI(flag, 17);
                if (flag & 0x40) {
                    pppReverseTextureGradient();
                }
                pppStoreTextureNormal(buf);
                ent->normal[0] = ((float *)buf->i)[0];
                ent->normal[1] = ((float *)buf->i)[1];
                ent->normal[2] = ((float *)buf->i)[2];
                if (i == arg->dbg) {
                    func_002EF240(g_KeMdlBmpDbgNormalFmt, func_002ED038(ent->normal[0]), func_002ED038(ent->normal[1]), func_002ED038(ent->normal[2]));
                }
            }
        } while (p->ptype != -1);
        op_spr_free(0x50);
    }
    if (arg->shape == 0xFFFF) {
        return;
    }
    if (arg->tri == 0xFFFF) {
        return;
    }
    if (arg->target.classIndex != SCRIPT_CLASS_NONE) {
        dst = scriptWorkRef(&arg->target);
    } else {
        dst = g_KeLensDummy.raw;
    }
    if (dst == g_KeLensDummy.raw) {
        return;
    }
    {
        u16 *w = SLOT_WORK(u16, base, ctx, 1);
        col[0] = (s16)w[0] >> 7;
        col[1] = (s16)w[1] >> 7;
        col[2] = (s16)w[2] >> 7;
        col[3] = (s16)w[3] >> 7;
    }
    sceVu0ScaleVector(col, col, 1.0f / 128.0f);
    sceVu0MulMatrix(m, g_pppWorldMatrix, base->m10);
    sceVu0SubVector((Vec4 *)v, (Vec4 *)m[3], (Vec4 *)dst);
    sceVu0Normalize(v, v);
    req.proj = base->m50;
    req.mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[arg->shape].shape);
    req.mdl2 = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[arg->tri].shape);
    req.mtx = m;
    req.col = col;
    req.v1C = col;
    req.out = g_pppPacketPtr;
    sceVu0InversMatrix(m2, m);
    sceVu0ApplyMatrix(v, m2, v);
    sceVu0Normalize(v, v);
    req.dbg = arg->dbg;
    req.light = v;
    pppKeMdlBmpDraw(&req);
    g_pppPacketPtr = req.out;
}

void pppKeMdlBmpCon(void) {
}

void pppKeMdlBmpCon2(void) {
}

typedef struct {
    u64 tag[22];
    s32 pos[3][4];
    float col[3][4];
    s32 tw[4];
    s32 uv[3][4];
    float fn[4];
    s32 nrm[3][4];
    u64 tail[2];
} KeBmpWork;

/* pppKeMdlBmpDraw: bump-mapped model drawer.  Tier 1.5 (docs/ASM_POLICY.md): the VU0 work is written as named
 * straight-line blocks, one per operation; the clip tests between them are C.  VU0 register state shared by the blocks:
 *   $vf16-$vf19 projection matrix      $vf22 = (4096, 4096, 0.5, -1)     $vf23 colour scale
 *   $vf26 = -light direction           $vf4.xy = 1 / work->col[1].xy     $vf28 face vector
 *   $vf5-$vf15 the GS packet constants built in the work area            $vf25 screen z of the three vertices */

/* $vf29 = projection * ($vf31.xyz, 1) */
#define KE_BMP_XFORM_INSNS \
    "vmulax.xyzw ACC, $vf16, $vf31x\n\tvmadday.xyzw ACC, $vf17, $vf31y\n\t" \
    "vmaddaz.xyzw ACC, $vf18, $vf31z\n\tvmaddw.xyzw $vf29, $vf19, $vf0w\n\t"
/* $vf30 = $vf29 / $vf29.w, $vf31 = 28.4 fixed point of it */
#define KE_BMP_PERSP_INSNS \
    "vdiv Q, $vf0w, $vf29w\n\tvwaitq\n\tvmulq.xyz $vf30, $vf29, Q\n\tvftoi4.xyzw $vf31, $vf30\n\t"
/* $vf27 = (normal at off(wk), 4.12 fixed point) * 4096 * 0.5 * 0.5 */
#define KE_BMP_NORMAL_OFS_INSNS(n) \
    "lqc2 $vf27, " #n "(%2)\n\tvitof12.xyzw $vf27, $vf27\n\tvmulx.xyz $vf27, $vf27, $vf22x\n\t" \
    "vmulz.xyz $vf27, $vf27, $vf22z\n\tvmulz.xyz $vf27, $vf27, $vf22z\n\t"

#define KE_BMP_UNIT_ROW_INSNS(vf, off) \
    "lqc2      $vf" #vf ", " #off "(%1)\n\t" \
    "vmul.xyz  $vf31, $vf" #vf ", $vf" #vf "\n\t" \
    "vaddy.x   $vf31, $vf31, $vf31y\n\t" \
    "vaddz.x   $vf31, $vf31, $vf31z\n\t" \
    "vsqrt     Q, $vf31x\n\t" \
    "vwaitq\n\t" \
    "vaddq.x   $vf31, $vf0, Q\n\t" \
    "vdiv      Q, $vf0w, $vf31x\n\t" \
    "vwaitq\n\t" \
    "vmulq.xyz $vf" #vf ", $vf" #vf ", Q\n\t"

static inline void keBmpSetup(const void *wk, const KeBmpReq *req)
{
    const void *matrix = req->mtx;
    const void *projection = req->proj;
    const void *color = req->col;
    const void *v1c = req->v1C;
    const void *light = req->light;

    __asm__ volatile("lui      $2, 0x4580\n\t"
                     "qmtc2.ni $2, $vf31\n\t"
                     "vaddx.xy $vf22, $vf0, $vf31x\n\t"
                     "lui      $2, 0x3f00\n\t"
                     "qmtc2.ni $2, $vf31\n\t"
                     "vaddx.z  $vf22, $vf0, $vf31x\n\t"
                     "vsubw.x  $vf31, $vf0, $vf0w\n\t"
                     "vmr32.w  $vf22, $vf31\n\t"
                     KE_BMP_UNIT_ROW_INSNS(1, 0x0)
                     KE_BMP_UNIT_ROW_INSNS(2, 0x10)
                     KE_BMP_UNIT_ROW_INSNS(3, 0x20)
                     "lqc2     $vf16, 0x0(%2)\n\t"
                     "lqc2     $vf17, 0x10(%2)\n\t"
                     "lqc2     $vf18, 0x20(%2)\n\t"
                     "lqc2     $vf19, 0x30(%2)\n\t"
                     "lqc2     $vf26, 0x0(%5)\n\t"
                     "vmulw.xyzw $vf26, $vf26, $vf22w\n\t"
                     "lqc2     $vf4, 0xF0(%0)\n\t"
                     "vdiv     Q, $vf0w, $vf4x\n\t"
                     "vwaitq\n\t"
                     "vaddq.x  $vf4, $vf0, Q\n\t"
                     "vdiv     Q, $vf0w, $vf4y\n\t"
                     "vwaitq\n\t"
                     "vaddq.y  $vf4, $vf0, Q\n\t"
                     "lqc2     $vf5, 0x0(%0)\n\t"
                     "lqc2     $vf7, 0x20(%0)\n\t"
                     "lqc2     $vf8, 0x30(%0)\n\t"
                     "lqc2     $vf9, 0x40(%0)\n\t"
                     "lqc2     $vf10, 0x50(%0)\n\t"
                     "lqc2     $vf11, 0x60(%0)\n\t"
                     "lqc2     $vf13, 0x80(%0)\n\t"
                     "lqc2     $vf14, 0x90(%0)\n\t"
                     "lqc2     $vf15, 0xA0(%0)\n\t"
                     "lqc2     $vf23, 0x0(%3)\n\t"
                     "lqc2     $vf24, 0x0(%4)"
                     :
                     : "r"(wk), "r"(matrix), "r"(projection), "r"(color), "r"(v1c), "r"(light)
                     : "$2", "memory");
}

/* Stores the fixed part of the packet (GS setup, primitive tags, constants) at o and loads the face vector. */
#define KE_BMP_HEAD_INSNS \
        "sqc2 $vf5, 0x0(%1)\n\tsqc2 $vf12, 0x10(%1)\n\tsqc2 $vf7, 0x20(%1)\n\tsqc2 $vf8, 0x30(%1)\n\t" \
        "sqc2 $vf9, 0x40(%1)\n\tsqc2 $vf10, 0x50(%1)\n\tsqc2 $vf13, 0xF0(%1)\n\tsqc2 $vf6, 0x100(%1)\n\t" \
        "sqc2 $vf11, 0x110(%1)\n\tsqc2 $vf14, 0x1B0(%1)\n\tsqc2 $vf15, 0x1C0(%1)\n\tsqc2 $vf6, 0x1D0(%1)\n\t" \
        "lqc2 $vf31, 0x0(%3)\n\tsqc2 $vf31, 0x270(%1)\n\tlqc2 $vf28, 0x150(%2)\n\t"

/* Project the vertex position and start its perspective divide. Store the scaled
 * vertex colour at oc1 and oc2, and the colour lit by the vertex normal at ol.
 * Operands 3 through 5 address the work area's position, colour and normal. */
#define KE_BMP_VTX_LIGHT_INSNS(oc1, oc2, ol, op, oc, on) \
        "lqc2 $vf31, " #op "(%2)\n\tvitof0.xyzw $vf31, $vf31\n\tvmulz.xyzw $vf31, $vf31, $vf22z\n\t" \
        KE_BMP_XFORM_INSNS \
        "vdiv Q, $vf0w, $vf29w\n\t" \
        "lqc2 $vf31, " #oc "(%2)\n\tvmul.xyzw $vf31, $vf31, $vf23\n\tvftoi0.xyzw $vf30, $vf31\n\t" \
        "sqc2 $vf30, " #oc1 "(%1)\n\tsqc2 $vf30, " #oc2 "(%1)\n\t" \
        "lqc2 $vf27, " #on "(%2)\n\tvitof12.xyzw $vf27, $vf27\n\tvmul.xyz $vf30, $vf27, $vf26\n\t" \
        "vaddy.x $vf30, $vf30, $vf30y\n\tvaddz.x $vf30, $vf30, $vf30z\n\tvmulz.x $vf30, $vf30, $vf22z\n\t" \
        "vaddz.x $vf30, $vf30, $vf22z\n\tvmulx.xyzw $vf31, $vf31, $vf30x\n\tvftoi0.xyzw $vf31, $vf31\n\t" \
        "sqc2 $vf31, " #ol "(%1)"

/* Clip flags become readable five VU cycles after the final subtraction. */
#define KE_BMP_READ_CLIP_INSNS \
    "vmulq.xyz $vf30, $vf29, Q\n\t" \
    "ctc2.ni   $0, $vi16\n\t" \
    "vsub.w    $vf0, $vf29, $vf0\n\t" \
    "vsub.xy   $vf0, $vf30, $vf0\n\t" \
    "vsub.xy   $vf0, $vf22, $vf30\n\t" \
    ".rept 5\n\tvnop\n\t.endr\n\t" \
    "cfc2.ni   %0, $vi16"
/* One vertex, second half (the vertex is on screen): stores the screen position to ox1/ox2/ox3(o), the texture
 * coordinates at u(wk) divided by w to ot1/ot2(o), the bump-shifted ones to otb(o) (z = Z_AXIS: this vertex's field of
 * $vf25), and the three vertices of the normal marker: position + scaled normal to osp(o), the constant (128, 0, 0,
 * 128) to ok1/ok2(o), the position itself to os2(o).  k is the scratch GPR for the 128.0 constant. */
#define KE_BMP_VTX_EMIT_INSNS(z, p, n, u, ox1, ox2, ox3, ot1, ot2, otb, osp, ok1, ok2, os2) \
        "vnop\n\tvaddz." #z " $vf25, $vf0, $vf30z\n\tvftoi4.xyzw $vf31, $vf30\n\t" \
        "sqc2 $vf31, " #ox1 "(%1)\n\tsqc2 $vf31, " #ox2 "(%1)\n\tsqc2 $vf31, " #ox3 "(%1)\n\t" \
        "lqc2 $vf30, " #u "(%2)\n\tvitof12.xyzw $vf30, $vf30\n\tvaddq.z $vf30, $vf0, Q\n\tvmulq.xy $vf30, $vf30, Q\n\t" \
        "sqc2 $vf30, " #ot1 "(%1)\n\tsqc2 $vf30, " #ot2 "(%1)\n\t" \
        "vadd.xyzw $vf21, $vf0, $vf28\n\tvadd.xyzw $vf24, $vf0, $vf27\n\t" \
        "vopmula.xyz ACC, $vf27, $vf28\n\tvopmsub.xyz $vf20, $vf28, $vf27\n\t" \
        "vmulax.xyzw ACC, $vf20, $vf26x\n\tvmadday.xyzw ACC, $vf21, $vf26y\n\tvmaddz.xyzw $vf29, $vf24, $vf26z\n\t" \
        "vmul.xy $vf31, $vf29, $vf4\n\tvmulq.xy $vf31, $vf31, Q\n\tvaddw.w $vf31, $vf0, $vf0w\n\t" \
        "vmulw.xy $vf31, $vf31, $vf31w\n\tvadd.xy $vf30, $vf30, $vf31\n\tsqc2 $vf30, " #otb "(%1)\n\t" \
        "lqc2 $vf31, " #p "(%2)\n\tvitof0.xyzw $vf31, $vf31\n\t" \
        KE_BMP_NORMAL_OFS_INSNS(n) \
        "vadd.xyz $vf31, $vf31, $vf27\n\t" \
        KE_BMP_XFORM_INSNS KE_BMP_PERSP_INSNS \
        "sqc2 $vf31, " #osp "(%1)\n\t" \
        "lui %0, 0x4300\n\tqmtc2.ni %0, $vf31\n\tvaddx.xw $vf31, $vf0, $vf31x\n\tvmove.yz $vf31, $vf0\n\t" \
        "vftoi0.xyzw $vf30, $vf31\n\tsqc2 $vf30, " #ok1 "(%1)\n\tsqc2 $vf30, " #ok2 "(%1)\n\t" \
        "lqc2 $vf31, " #p "(%2)\n\tvitof0.xyzw $vf31, $vf31\n\t" \
        KE_BMP_XFORM_INSNS KE_BMP_PERSP_INSNS \
        "sqc2 $vf31, " #os2 "(%1)"
/* The triangle is built in four stages with a clip test after each of the first three (the tests are C):
 *   KE_BMP_TRI_BEGIN   packet head, first half of vertex 0
 *   KE_BMP_TRI_NEXT    second half of one vertex, first half of the next (used twice)
 *   The final vertex and face marker are emitted separately.
 * o = packet, wk = work area, tl = the packet's last tag; clip receives the clip flags and is the scratch GPR. */
#define KE_BMP_LIGHT_INPUTS(i) \
    "i"(offsetof(KeBmpWork, pos[i])), "i"(offsetof(KeBmpWork, col[i])), "i"(offsetof(KeBmpWork, nrm[i]))
#define KE_BMP_TRI_BEGIN(clip, o, wk, tl) \
    __asm__ volatile(KE_BMP_HEAD_INSNS \
                     KE_BMP_VTX_LIGHT_INSNS(0x130, 0x1F0, 0x70, %4, %5, %6) "\n\t" \
                     KE_BMP_READ_CLIP_INSNS \
                     : "=r"(clip) \
                     : "r"(o), "r"(wk), "r"(tl), KE_BMP_LIGHT_INPUTS(0) \
                     : "memory")
#define KE_BMP_TRI_NEXT(clip, o, wk, emit, light, vertex) \
    __asm__ volatile(emit "\n\t" \
                     light "\n\t" \
                     KE_BMP_READ_CLIP_INSNS \
                     : "=&r"(clip) \
                     : "r"(o), "r"(wk), KE_BMP_LIGHT_INPUTS(vertex) \
                     : "memory")
#define KE_BMP_EMIT0 \
    KE_BMP_VTX_EMIT_INSNS(x, 0xB0, 0x160, 0x120, 0x80, 0x140, 0x200, 0x60, 0x120, 0x1E0, 0x2B0, 0x280, 0x2A0, 0x290)
#define KE_BMP_EMIT1 \
    KE_BMP_VTX_EMIT_INSNS(y, 0xC0, 0x170, 0x130, 0xB0, 0x170, 0x230, 0x90, 0x150, 0x210, 0x2F0, 0x2C0, 0x2E0, 0x2D0)
#define KE_BMP_EMIT2 \
    KE_BMP_VTX_EMIT_INSNS(z, 0xD0, 0x180, 0x140, 0xE0, 0x1A0, 0x260, 0xC0, 0x180, 0x240, 0x330, 0x300, 0x320, 0x310)
#define KE_BMP_LIGHT1 KE_BMP_VTX_LIGHT_INSNS(0x160, 0x220, 0xA0, %3, %4, %5)
#define KE_BMP_LIGHT2 KE_BMP_VTX_LIGHT_INSNS(0x190, 0x250, 0xD0, %3, %4, %5)

/* End of the packet: vertex 2 emission, face-vector marker (last vertex, (0, 128, 0, 128) constant,
 * vertex + scaled face vector) and wk->tw[1..2] = nearest of the three screen z values (28.4 fixed point). */
#define KE_BMP_FACE_MARK_INSNS \
    "sqc2 $vf31, 0x350(%1)\n\t" \
    "lui %0, 0x4300\n\tqmtc2.ni %0, $vf31\n\tvaddx.yw $vf31, $vf0, $vf31x\n\tvmove.xz $vf31, $vf0\n\t" \
    "vftoi0.xyzw $vf30, $vf31\n\tsqc2 $vf30, 0x340(%1)\n\tsqc2 $vf30, 0x360(%1)\n\t" \
    "lqc2 $vf31, 0xD0(%2)\n\tvitof0.xyzw $vf31, $vf31\n\tlqc2 $vf27, 0x150(%2)\n\t" \
    "vmulx.xyz $vf27, $vf27, $vf22x\n\tvmulz.xyz $vf27, $vf27, $vf22z\n\tvmulz.xyz $vf27, $vf27, $vf22z\n\t" \
    "vadd.xyz $vf31, $vf31, $vf27\n\t" \
    KE_BMP_XFORM_INSNS KE_BMP_PERSP_INSNS \
    "sqc2 $vf31, 0x370(%1)\n\t" \
    "vminix.y $vf31, $vf25, $vf25x\n\tvminiy.z $vf31, $vf25, $vf31y\n\tvftoi4.xyzw $vf31, $vf31\n\t" \
    "sqc2 $vf31, 0x110(%2)"
#define KE_BMP_TRI_FINISH(scratch, o, wk) \
    __asm__ volatile(KE_BMP_EMIT2 "\n\t" \
                     KE_BMP_FACE_MARK_INSNS \
                     : "=&r"(scratch) \
                     : "r"(o), "r"(wk) \
                     : "memory")

/* DEBT(ORDER): no instruction.  The original VU0 code of the loop body was one asm statement that branched to an asm
 * label at the end of the body by itself; the compiler scheduled the block in front of that label as a unit and never
 * saw the branches (so it did not fill their delay slots from the loop decrement).  An empty asm statement on each
 * side of the C label gives the same two barriers. */
#define KE_BMP_BARRIER() __asm__("")

extern s32 g_KeMdlBmpLastDbg;
extern char g_KeMdlBmpDbgRuleMsg[], g_KeMdlBmpDbgPosAFmt[], g_KeMdlBmpDbgPosBFmt[], g_KeMdlBmpDbgPosCFmt[], g_KeMdlBmpDbgTexAFmt[], g_KeMdlBmpDbgTexBFmt[], g_KeMdlBmpDbgTexCFmt[];
void op_packet_add_ot_model(void *, s32, s32, s32);

/* Draws the triangles of a bump-mapped model: for each triangle the vertices, colours, texture coordinates and
 * normals are unpacked into the work area, lit and projected on VU0 and written as one GS packet (0x390 bytes).  A
 * triangle with a vertex off screen is dropped (and, as in the original, the triangle and face pointers then stay). */
/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for hand-scheduled VU0 packet stages combine projection, lighting, stores and scalar constant loading. */
void pppKeMdlBmpDraw(KeBmpReq *req)
{
    OmdH *mdl = req->mdl;
    OmdH *mdl2 = req->mdl2;
    OmdTexturedGroup *ph = omdTextureGroup(mdl);
    OmdTexturedGroup *fh = omdTextureGroup(mdl2);
    T6_LtPt *vtx = omdVertices(mdl);
    T6_LtPt *nrm = (T6_LtPt *)((u8 *)mdl + mdl->na);
    u8 *out = req->out;
    KeBmpWork *wk = op_spr_alloc(0x1A0);
    OmdGT3L *tri;
    OmdGT3 *fc;
    T6_LtPt *v;
    s16 n;
    s32 clip;
    u64 tex0;
    u8 *packet;

    wk->tag[0] = 0xE02DC00000000001;
    wk->tag[1] = 0x412412412EEEEE;
    wk->tag[3] = 6;
    wk->tag[4] = 0x53001;
    wk->tag[5] = 0x47;
    wk->tag[6] = 0x8000000064;
    wk->tag[7] = 0x42;
    wk->tag[8] = 0x61;
    wk->tag[9] = 0x14;
    wk->tag[10] = 0;
    wk->tag[11] = 8;
    wk->tag[12] = 0x8000000068;
    wk->tag[13] = 0x42;
    wk->tag[15] = 6;
    wk->tag[16] = 0xB029C00000000001;
    wk->tag[17] = 0x412412412EE;
    wk->tag[18] = 0xB029C00000008001;
    wk->tag[19] = 0x412412412EE;
    wk->tag[20] = 0x8000000062;
    wk->tag[21] = 0x42;
    wk->tail[0] = 0x4C00000008001;
    wk->tail[1] = 0x4141414141414141;
    keBmpSetup(wk, req);
    do {
        tri = (OmdGT3L *)(ph + 1);
        fc = (OmdGT3 *)(fh + 1);
        n = ph->header.pc;
        if (ph->header.ptype != OMD_GT3L || fh->header.ptype != OMD_GT3) {
            op_spr_free(0x1A0);
            return;
        }
        tex0 = ph->texture.tex0.packed;
        wk->tag[14] = tex0;
        ph = (OmdTexturedGroup *)&tri[n];
        wk->tag[2] = fh->texture.tex0.packed;
        fh = (OmdTexturedGroup *)&fc[n];
        wk->tw[0] = 1 << (s32)((tex0 >> 26) & 0xF);
        wk->tw[1] = 1 << (s32)((tex0 >> 30) & 0xF);
        __asm__ volatile("lqc2     $vf6, 0x10(%0)\n"
                         "lqc2     $vf12, 0x70(%0)"
                         :
                         : "r"(wk)
                         : "memory");
        for (; n > 0; n--) {
            v = &vtx[tri->vi[0]];
            wk->pos[0][0] = v->x;
            wk->pos[0][1] = v->y;
            wk->pos[0][2] = v->z;
            v = &vtx[tri->vi[1]];
            wk->pos[1][0] = v->x;
            wk->pos[1][1] = v->y;
            wk->pos[1][2] = v->z;
            v = &vtx[tri->vi[2]];
            wk->pos[2][0] = v->x;
            wk->pos[2][1] = v->y;
            wk->pos[2][2] = v->z;
            /* Keep the debug flag address in the register shared by both tests. */
            if (n == req->dbg && *(s32 *)(packet = (u8 *)&g_KeMdlBmpLastDbg) != n) {
                func_002EF240(g_KeMdlBmpDbgRuleMsg);
                func_002EF240(g_KeMdlBmpDbgPosAFmt, wk->pos[0][0], wk->pos[0][1], wk->pos[0][2]);
                func_002EF240(g_KeMdlBmpDbgPosBFmt, wk->pos[1][0], wk->pos[1][1], wk->pos[1][2]);
                func_002EF240(g_KeMdlBmpDbgPosCFmt, wk->pos[2][0], wk->pos[2][1], wk->pos[2][2]);
            }
            v = &nrm[tri->ni[0]];
            wk->nrm[0][0] = v->x;
            wk->nrm[0][1] = v->y;
            wk->nrm[0][2] = v->z;
            v = &nrm[tri->ni[1]];
            wk->nrm[1][0] = v->x;
            wk->nrm[1][1] = v->y;
            wk->nrm[1][2] = v->z;
            v = &nrm[tri->ni[2]];
            wk->nrm[2][0] = v->x;
            wk->nrm[2][1] = v->y;
            wk->nrm[2][2] = v->z;
            wk->col[0][0] = tri->col[0];
            wk->col[0][1] = tri->col[1];
            wk->col[0][2] = tri->col[2];
            wk->col[0][3] = tri->col[3];
            wk->col[1][0] = tri->col[4];
            wk->col[1][1] = tri->col[5];
            wk->col[1][2] = tri->col[6];
            wk->col[1][3] = tri->col[7];
            wk->col[2][0] = tri->col[8];
            wk->col[2][1] = tri->col[9];
            wk->col[2][2] = tri->col[10];
            wk->col[2][3] = tri->col[11];
            wk->uv[0][0] = tri->uv[0];
            wk->uv[0][1] = tri->uv[1];
            wk->uv[1][0] = tri->uv[2];
            wk->uv[1][1] = tri->uv[3];
            wk->uv[2][0] = tri->uv[4];
            wk->uv[2][1] = tri->uv[5];
            wk->fn[0] = fc->normal[0];
            wk->fn[1] = fc->normal[1];
            wk->fn[2] = fc->normal[2];
            if (n == req->dbg && *(s32 *)(packet = (u8 *)&g_KeMdlBmpLastDbg) != n) {
                func_002EF240(g_KeMdlBmpDbgTexAFmt, wk->uv[0][0], wk->uv[0][1]);
                func_002EF240(g_KeMdlBmpDbgTexBFmt, wk->uv[1][0], wk->uv[1][1]);
                func_002EF240(g_KeMdlBmpDbgTexCFmt, wk->uv[2][0], wk->uv[2][1]);
            }
            KE_BMP_TRI_BEGIN(clip, out + 0x10, wk, wk->tail);
            if (clip & 0xC0) goto next; /* DEBT(GOTO): preserve ee-gcc CFG */
            KE_BMP_TRI_NEXT(clip, out + 0x10, wk, KE_BMP_EMIT0, KE_BMP_LIGHT1, 1);
            if (clip & 0xC0) goto next; /* DEBT(GOTO): preserve ee-gcc CFG */
            KE_BMP_TRI_NEXT(clip, out + 0x10, wk, KE_BMP_EMIT1, KE_BMP_LIGHT2, 2);
            if (clip & 0xC0) goto next; /* DEBT(GOTO): preserve ee-gcc CFG */
            {
                s32 scratch;
                packet = out + 0x10;
                KE_BMP_TRI_FINISH(scratch, packet, wk);
            }
            op_packet_add_ot_model(out, 0x39, wk->tw[2] / 0x3000, 0);
            out += 0x390;
            tri++;
            fc++;
            KE_BMP_BARRIER();
        next:
            KE_BMP_BARRIER();
        }
    } while (ph->header.ptype != -1);
    if (g_KeMdlBmpLastDbg != req->dbg) {
        g_KeMdlBmpLastDbg = req->dbg;
    }
    req->out = out;
    op_spr_free(0x1A0);
}

