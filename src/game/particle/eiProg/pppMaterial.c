/* tu_307 0x2856f0-0x288570: low; ~ppp (config/tu_map.tsv) */
/* Particle programs for spawning, palette fades and two special model draws. An object can spawn others at the points
 * of a model or evenly spaced along its own path, and a direction can become rotation angles. The fade programs draw
 * a model with a 256 color palette blended between two colors. The other two draw a model that refracts the picture
 * in the frame buffer, and a bump-mapped model lit from one point. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"
#include "vu0.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "../particle_angle.h"

void KeBornPtOriTimed_Step(ScriptWork *base, const ParticlePointEvent *event, T6_PrEnt *ctx) {
    const ParticleOrientationKey *key = &event->orientation;
    ParticleTimedPoints *work;
    int interval;

    if (g_pppUpdatePaused == 0) {
        interval = key->burst.gate.interval;
        if (interval != 0) {
            work = SLOT_WORK(ParticleTimedPoints, base, ctx, 0);
            if (work->remaining != 0) {
                work->remaining--;
            } else {
                work->remaining = interval;
                if (key->position.classIndex != SCRIPT_CLASS_NONE && key->orientation.classIndex != SCRIPT_CLASS_NONE) {
                    if (KeBornPtBurst(base, event, KeBornPtOriTimed_Spawn, &work->nextPoint,
                                    key->groupIndex, key->burst.randomOrder, key->burst.count)) {
                        work->remaining--;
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

void KeBornPtCmlp(ScriptWork *base, const ParticleInterpolateKey *key, T6_PrEnt *ctx, ScriptWork **out) {
    T6_PrCls *cls = SCRIPT_WORK_CLASS(&key->position);
    ScriptWork *child;
    Vec4 *position;
    ParticleInterpolationWork *work;
    float remaining, step;
    Vec4 previous, delta, offset;

    if (cls == 0) {
        *out = 0;
    } else {
        child = pppCreatePObject(ppvMng, cls);
        *out = child;
        if (child == 0) {
            return;
        }
        child->user = base;
    }
    position = SCRIPT_WORK_FIELD(*out, &key->position);
    KeVu0CopyVecXYZ(position, SLOT_WORK(Vec4, base, ctx, 1));
    work = SLOT_WORK(ParticleInterpolationWork, base, ctx, 0);
    if (work->previous == 0) {
        work->step = 1.0f / (float)(key->count + 1);
    } else {
        sceVu0CopyVector(&previous, work->previous);
        sceVu0SubVector(&delta, position, &previous);
        remaining = key->count;
        step = work->step;
        while (remaining > 0.0f) {
            Vec4 *sample;
            float t;

            cls = SCRIPT_WORK_CLASS(&key->position);
            if (cls == 0) {
                *out = 0;
            } else {
                child = pppCreatePObject(ppvMng, cls);
                *out = child;
                if (child == 0) {
                    return;
                }
                child->user = base;
            }
            t = step * remaining;
            sample = SCRIPT_WORK_FIELD(*out, &key->position);
            remaining -= 1.0f;
            sceVu0ScaleVector(&offset, &delta, t);
            KeVu0AddVecXYZ(sample, &previous, &offset);
        }
    }
    work->previous = position;
}

void pppKeBornPtCmpl(ScriptWork *base, const ParticleInterpolateKey *key, T6_PrEnt *ctx) {
    ScriptWork *child;

    if (g_pppUpdatePaused == 0) {
        if (key->position.classIndex != SCRIPT_CLASS_NONE && key->secondClassIndex != SCRIPT_CLASS_NONE) {
            KeBornPtCmlp(base, key, ctx, &child);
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

void KeDirAngle_Step(ScriptWork *base, PropertyEvent *unused, T6_PrEnt *ctx) {
    Vec4 *direction;
    s32 *angles;
    float y, x;
    Vec4 side;
    float angle;

    if (g_pppUpdatePaused == 0) {
        direction = SLOT_WORK(Vec4, base, ctx, 1);
        y = direction->y;
        x = direction->x;
        if (y != 0.0f || x != 0.0f || direction->z != 0.0f) {
            angles = SLOT_WORK(s32, base, ctx, 0);
            side.x = -y;
            side.y = x;
            if (KeDirAtan2(&side, &angle) != 0) {
                angles[2] = angle * 32768.0f / 3.141592654;
            }
            side.x = KeVu0Sqrt(y * y + x * x);
            side.y = -direction->z;
            if (KeDirAtan2(&side, &angle) != 0) {
                angles[0] = angle * 32768.0f / 3.141592654;
            }
        }
    }
}


/* Uploads a palette of 16 by 16 colors over the CLUT of a texture; tex is the high word of its TEX0. */
#define SET_FADE_PALETTE_IMAGE(image, tex, clutOffset) { \
    (image) = &((ParticleFadePacket *)g_pppPacketPtr)->image; \
    sceGsSetDefLoadImage(image, (((tex) >> 5) & 0x3FFF) + (clutOffset), 4, ((tex) >> 19) & 0xF, 0, 0, 16, 16); \
}

void pppTexFade_Step(ScriptWork *base, PppTexFadeParam *key, T6_PrEnt *ctx) {
    float value;
    float velocity;
    float acceleration;
    s32 id;
    s32 clutOffset;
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
    if (id != PARTICLE_NO_RESOURCE) {
        clutOffset = key->palette * 4;
        tex = PARTICLE_RESOURCE(id)->tex0Hi;
        SET_FADE_PALETTE_IMAGE(image, tex, clutOffset);
        PARTICLE_SET_FADE_TAG(image);
        packet = (ParticleFadePacket *)g_pppPacketPtr;
        KeMdl_MkTkClut(key->gradient.startColor, key->gradient.endColor, packet->colors, w->value);
        op_packet_add_wot((OpChain10 *)g_pppPacketPtr, PARTICLE_FADE_QWC, 0, 0);
        g_pppPacketPtr = (u8 *)(packet + 1);
        KeMdl_Draw(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), clutOffset, 0, 0, 1, 0, ppvMng->scale, ppvMng->specular);
    }
}

void pppTexFade_Con(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFadeWork *w = SLOT_WORK(ParticleFadeWork, base, ctx, 2);

    w->value = 0.0f;
    w->velocity = 0.0f;
    w->acceleration = 0.0f;
}

enum { FADE_UPLOAD_NOW = 2 }; /* load the palette at once, not with the draw list */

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
    s32 clutOffset;
    u32 tex;
    GsLoadImage *image;
    ParticleFadePacket *packet;

    w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);
    if (g_pppUpdatePaused == 0) {
        STEP_FADE_UV(w, key, base);
    }
    id = key->gradient.resIdx;
    if (id != PARTICLE_NO_RESOURCE) {
        clutOffset = key->palette * 4;
        tex = PARTICLE_RESOURCE(id)->tex0Hi;
        SET_FADE_PALETTE_IMAGE(image, tex, clutOffset);
        PARTICLE_SET_FADE_TAG(image);
        packet = (ParticleFadePacket *)g_pppPacketPtr;
        KeMdl_MkTkClut(key->gradient.startColor, key->gradient.endColor, packet->colors, w->fade.value);
        op_packet_add_wot((OpChain10 *)g_pppPacketPtr, PARTICLE_FADE_QWC, 0, 0);
        g_pppPacketPtr = (u8 *)(packet + 1);
        KeMdl_Draw(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), clutOffset, (s32)w->uv.u, (s32)w->uv.v, 1, 0, ppvMng->scale, ppvMng->specular);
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
    s32 clutOffset;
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
    if (id != PARTICLE_NO_RESOURCE) {
        clutOffset = key->palette * 4;
        tex = PARTICLE_RESOURCE(id)->tex0Hi;
        SET_FADE_PALETTE_IMAGE(image, tex, clutOffset);
        PARTICLE_SET_FADE_TAG(image);
        packet = (ParticleFadePacket *)g_pppPacketPtr;
        colors = packet->colors;
        KeMdl_MkTkClut(key->gradient.startColor, key->gradient.endColor, colors, w->value);
        if (key->flags[0] & FADE_UPLOAD_NOW) {
            FlushCache(0);
            sceGsExecLoadImage(image, colors);
        } else {
            PARTICLE_SET_FADE_TAG(image);
            op_packet_add_wot((OpChain10 *)g_pppPacketPtr, PARTICLE_FADE_QWC, 0, 0);
            g_pppPacketPtr = (u8 *)(packet + 1);
        }
        KeMdl_Draw(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), clutOffset, 0, 0, key->flags[0], 0, ppvMng->scale, ppvMng->specular);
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
    s32 clutOffset;
    u32 tex;
    GsLoadImage *image;
    ParticleFadePacket *packet;
    u32 *colors;

    w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);
    if (g_pppUpdatePaused == 0) {
        STEP_FADE_UV(w, key, base);
    }
    id = key->gradient.resIdx;
    if (id != PARTICLE_NO_RESOURCE) {
        clutOffset = key->palette * 4;
        tex = PARTICLE_RESOURCE(id)->tex0Hi;
        SET_FADE_PALETTE_IMAGE(image, tex, clutOffset);
        PARTICLE_SET_FADE_TAG(image);
        packet = (ParticleFadePacket *)g_pppPacketPtr;
        colors = packet->colors;
        KeMdl_MkTkClut(key->gradient.startColor, key->gradient.endColor, colors, w->fade.value);
        if (key->flags[0] & FADE_UPLOAD_NOW) {
            FlushCache(0);
            sceGsExecLoadImage(image, colors);
        } else {
            PARTICLE_SET_FADE_TAG(image);
            op_packet_add_wot((OpChain10 *)g_pppPacketPtr, PARTICLE_FADE_QWC, 0, 0);
            g_pppPacketPtr = (u8 *)(packet + 1);
        }
        KeMdl_Draw(base, key->gradient.resIdx, SLOT_WORK(ParticleColor16, base, ctx, 0), clutOffset, (s32)w->uv.u, (s32)w->uv.v, key->flags[0], 0, ppvMng->scale, ppvMng->specular);
    }
}

void pppTexFadeFlagUv_Con(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleFadeUvWork *w = SLOT_WORK(ParticleFadeUvWork, base, ctx, 2);

    RESET_FADE_UV(w);
}

/* RefractEvent.flags. The cache keeps the texture coordinates that were written for another object. */
enum {
    REFRACT_OTHER_BUFFER = 1,
    REFRACT_CACHE = 4,          /* this or a higher value: RefractWork.u is the cache position */
    REFRACT_READ_CACHE = 8
};

typedef struct {
    u64 xyoffset;
    u64 tex0;                   /* the frame buffer as a texture */
    void *projection;
    void *view;
    u8 *packet;
    OmdH *model;
    float strength;
    int scaleByDepth;
    u64 scissor;
    float *color;
    float *color2;
    int cache;
    int readCache;
    int useCache;
    void *points;               /* replaces the vertices of the model */
    int pad48[2];
} RefractRequest;

typedef struct RefractEvent {
    int triggerTime;
    int shape;
    float strength;
    float velocity;
    float acceleration;
    u8 flags;
    u8 scaleByDepth;
} RefractEvent;

typedef struct {
    float strength;
    float velocity;
    union {
        float acceleration;
        int *cache;
    } u;
} RefractWork;

/* Scratch memory of pppRefract_BuildPackets; the VU0 code reads it by offset. */
typedef struct {
    u64 regs[12];
    s32 pos[3][4];
    float color[3][4];
    s32 origin[2];
    s32 sortZ;
    s32 padCC;
    u32 cache;
    s32 padD4[3];
} RefractScratch;

void pppRefract_BuildPackets(RefractRequest *req);

void pppRefract_Step(ScriptWork *base, RefractEvent *event, T6_PrEnt *ctx) {
    T6_ColMgr *mgr = ppvMng;
    int *slot = PROPERTY_SLOTS(ctx);
    void *view = base->data + slot[2];
    RefractWork *work = (RefractWork *)(base->data + slot[0]);
    s16 *rgba;
    int alpha;
    RefractRequest req;
    float color[4];
    int buffer;
    SgDBuffDc *db;
    SgDrawEnv *draw;

    if (g_pppUpdatePaused == 0) {
        work->velocity += work->u.acceleration;
        work->strength += work->velocity;
        if (base->frameTime == event->triggerTime) {
            work->strength += event->strength;
            work->velocity += event->velocity;
            if (event->flags < REFRACT_CACHE) {
                work->u.acceleration += event->acceleration;
            }
        }
    }
    if (event->shape == PARTICLE_NO_RESOURCE) {
        return;
    }
    rgba = (s16 *)(base->data + slot[1]);
    alpha = rgba[3] * ppvMng->scale[3];
    if (alpha == 0) {
        return;
    }
    color[3] = (float)alpha * 1.4901161e-8f;
    color[0] = (float)(rgba[0] * ppvMng->scale[0]) * 1.4901161e-8f;
    color[1] = (float)(rgba[1] * ppvMng->scale[1]) * 1.4901161e-8f;
    color[2] = (float)(rgba[2] * ppvMng->scale[2]) * 1.4901161e-8f;
    req.projection = g_pppScreenMatrix;
    req.view = view;
    req.color = color;
    req.color2 = color;
    req.packet = g_pppPacketPtr;
    req.model = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[event->shape].shape);
    req.strength = work->strength * mgr->pose.scale[0];
    req.scaleByDepth = event->scaleByDepth;
    req.points = base->pts;
    if (event->flags >= REFRACT_CACHE && work->u.cache != 0) {
        int cache = *work->u.cache;
        req.readCache = event->flags & REFRACT_READ_CACHE;
        req.useCache = 1;
        req.cache = cache;
    } else {
        req.useCache = 0;
    }
    db = Sg_GetDBuffDC(&buffer);
    draw = (SgDrawEnv *)((u8 *)db + SG_DRAW_OFFSET((buffer + event->flags) & 1));
    if (event->flags < 2) {
        req.tex0 = SCE_GS_SET_TEX0((draw->ad.frame.data & 0xFF) << 5, (draw->ad.frame.data >> 16) & 0x3F, (draw->ad.frame.data >> 24) & 0x3F, 10, 10, 0, 0, 0, 0, 0, 0, 0);
    } else {
        req.tex0 = (((draw->ad.frame.data >> 16) & 0x3F) << 14) | 0x2A8201A00ULL;
    }
    req.scissor = draw->ad.scissor.data;
    req.xyoffset = draw->ad.xyoffset.data;
    pppRefract_BuildPackets(&req);
    g_pppPacketPtr = req.packet;
    if (event->flags >= REFRACT_CACHE && work->u.cache != 0) {
        *work->u.cache = req.cache;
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

#define REFRACT_PACKET_QWC 14

void pppRefract_BuildPackets(RefractRequest *req)
{
    int useCache = req->useCache;
    int readCache = req->readCache;
    OmdH *omd = req->model;
    T6_LtPt *pts = req->points;
    OmdPrimH *group = omdPrimitives(omd);
    u8 *pkt = req->packet;
    RefractScratch *spr;
    u32 cachePtr;
    int scaleByDepth;

    spr = op_spr_alloc(sizeof(RefractScratch));
    if (pts == 0) {
        pts = omdVertices(req->model);
    }

    spr->regs[0] = 0xC02DC00000008001ULL;
    spr->regs[1] = 0x412412412EEEULL;
    spr->regs[2] = req->tex0;
    spr->regs[3] = GS_REG_TEX0_1;
    spr->regs[6] = 0x44ULL;
    spr->regs[7] = GS_REG_ALPHA_1;
    cachePtr = (u32)req->cache;
    {
        u64 scissor = req->scissor;
        u64 maxv = ((scissor >> 48) & 0x7FFULL) - 1;
        u64 maxu = ((scissor >> 16) & 0x7FFULL) - 1;
        u64 minu = scissor & 0x7FFULL;
        spr->regs[11] = GS_REG_CLAMP_1;
        spr->cache = cachePtr;
        spr->regs[10] = 0xAULL | (minu << 4) | (maxu << 14) | (((scissor >> 32) & 0x7FFULL) << 24) | (maxv << 34);
    }
    {
        u64 xyoffset = req->xyoffset;
        spr->origin[0] = (s32)((xyoffset & 0xFFFF) - 8);
        spr->origin[1] = (s32)(((xyoffset >> 32) & 0xFFFF) - 8);
    }
    scaleByDepth = req->scaleByDepth;
    PPP_REFRACT_INIT_VU0(req->projection, req->view, req, spr, req->color, req->color2);

    do {
        OmdG3 *tri = (OmdG3 *)(group + 1);
        s16 count = group->pc;

        if (group->ptype != OMD_G3) {
            break;
        }
        group = (OmdPrimH *)&tri[count];
        if (count > 0) {
            do {
                u16 i0 = tri->v[0];
                u16 i1 = tri->v[1];
                u16 i2 = tri->v[2];
                T6_LtPt *p;
                const u8 *rgba;
                u32 clipped;

                p = &pts[i0];
                spr->pos[0][0] = p->x;
                spr->pos[0][1] = p->y;
                spr->pos[0][2] = p->z;
                p = &pts[i1];
                spr->pos[1][0] = p->x;
                spr->pos[1][1] = p->y;
                spr->pos[1][2] = p->z;
                p = &pts[i2];
                spr->pos[2][0] = p->x;
                spr->pos[2][1] = p->y;
                spr->pos[2][2] = p->z;

                rgba = (const u8 *)tri->col;

                spr->color[0][0] = (float)rgba[0];
                spr->color[0][1] = (float)rgba[1];
                spr->color[0][2] = (float)rgba[2];
                spr->color[0][3] = (float)rgba[3];
                spr->color[1][0] = (float)rgba[4];
                spr->color[1][1] = (float)rgba[5];
                spr->color[1][2] = (float)rgba[6];
                spr->color[1][3] = (float)rgba[7];
                spr->color[2][0] = (float)rgba[8];
                spr->color[2][1] = (float)rgba[9];
                spr->color[2][2] = (float)rgba[10];
                spr->color[2][3] = (float)rgba[11];

                PPP_REFRACT_DRAW_TRI(spr, pkt, useCache, readCache, scaleByDepth, cachePtr, clipped);
                if (clipped == 0) {
                    op_packet_add_ot_model(pkt, REFRACT_PACKET_QWC, spr->sortZ / 0x3000, 0);
                    pkt += REFRACT_PACKET_QWC * 16;
                }
                cachePtr = spr->cache + 0x30;
                spr->cache = cachePtr;
                tri++;
                count--;
            } while (count > 0);
        }
    } while (group->ptype != -1);

    req->packet = pkt;
    req->cache = (int)cachePtr;
    op_spr_free(sizeof(RefractScratch));
}

#include "ppp_bmp_vu0.h"

typedef struct KeBumpEvent {
    int triggerTime;
    u8 pad4[0x20];
    int shape;
    int faceShape;              /* the same triangles with the texture that gives the bumps */
    ScriptWorkRef light;
    u8 pad34[8];
    int debugTriangle;          /* counted down from the last one; printed */
} KeBumpEvent;

/* Two texture edges and the three corners of a triangle; the VU0 code writes the face normal over the first corner. */
typedef struct KeBumpGradient {
    float edge[2][4];
    int points[3][4];
} KeBumpGradient;

extern char g_KeMdlBmpDbgTexAFmt[], g_KeMdlBmpDbgTexBFmt[], g_KeMdlBmpDbgTexCFmt[], g_KeMdlBmpDbgCaseBCAMsg[], g_KeMdlBmpDbgCaseCABMsg[], g_KeMdlBmpDbgCaseABCMsg[], g_KeMdlBmpDbgNormalFmt[];
void pppKeMdlBmpDraw(KeBmpReq *req);

#define SOFT_FABS(x) ({ double _d = (x); if (dpcmp(_d, 0.0) < 0) _d = dpsub(0.0, _d); _d; })
#define SET_CORNER(row, k) { \
    corner = &vtx[k]; \
    buf->points[row][0] = corner->x; \
    buf->points[row][1] = corner->y; \
    buf->points[row][2] = corner->z; \
}

void pppKeMdlBmpBuild(ScriptWork *base, KeBumpEvent *event, T6_PrEnt *ctx)
{
    KeBmpReq req;
    float world[4][4];
    float col[4];
    float direction[4];
    float inverse[4][4];
    OmdPrimH *group;
    KeBumpGradient *buf;
    OmdGT3 *face;
    T6_LtPt *vtx;
    char *light;
    OmdH *model;
    int i;
    int a, b, c;
    int iz;
    T6_LtPt *corner;
    int macFlags;

    if (g_pppUpdatePaused == 0 && base->frameTime == event->triggerTime && base->frameTime == 0) {
        if (event->shape == PARTICLE_NO_RESOURCE) {
            return;
        }
        if (event->faceShape == PARTICLE_NO_RESOURCE) {
            return;
        }
        buf = op_spr_alloc(sizeof(KeBumpGradient));
        model = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[event->shape].shape);
        vtx = omdVertices(model);
        model = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[event->faceShape].shape);
        group = omdPrimitives(model);
        do {
            face = (OmdGT3 *)(group + 1);
            i = group->pc;
            if (group->ptype != OMD_GT3) {
                op_spr_free(sizeof(KeBumpGradient));
                return;
            }
            group = (OmdPrimH *)(face + i);
            for (; i > 0; i--, face++) {
                /* DEBT(ORDER): a is set inside the expression, after st[0][0] is read; as a statement of its own 2 clutOffset */
                buf->edge[0][0] = face->st[2][0] - face->st[1][0];
                buf->edge[1][0] = face->st[0][0] - (a = face->st[2][0]);
                b = face->st[1][0];
                c = face->st[0][0];
                buf->points[0][0] = (float)(b - c);
                buf->edge[0][1] = dptofp(SOFT_FABS(fptodp(buf->edge[0][0])));
                buf->edge[1][1] = dptofp(SOFT_FABS(fptodp(buf->edge[1][0])));
                iz = buf->points[0][0];
                buf->points[0][1] = dptoli(SOFT_FABS(litodp(iz)));
                if (buf->edge[1][1] > buf->edge[0][1]) {
                    if (buf->edge[1][1] < buf->points[0][1]) {
                        goto caseb; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    buf->edge[0][0] = buf->edge[1][0];
                    buf->edge[0][1] = face->st[0][1] - face->st[2][1];
                    buf->edge[1][0] = b - a;
                    buf->edge[1][2] = face->st[1][1] - face->st[2][1];
                    buf->edge[1][1] = buf->edge[1][0] * buf->edge[0][1] / buf->edge[0][0];
                    SET_CORNER(0, face->v[1]);
                    SET_CORNER(1, face->v[0]);
                    SET_CORNER(2, face->v[2]);
                    if (i == event->debugTriangle) {
                        printf(g_KeMdlBmpDbgCaseBCAMsg);
                    }
                } else if (buf->edge[0][1] < buf->points[0][1]) {
                caseb:
                    buf->edge[0][0] = iz;
                    buf->edge[0][1] = face->st[1][1] - face->st[0][1];
                    buf->edge[1][0] = a - c;
                    buf->edge[1][2] = face->st[2][1] - face->st[0][1];
                    buf->edge[1][1] = buf->edge[1][0] * buf->edge[0][1] / buf->edge[0][0];
                    SET_CORNER(0, face->v[2]);
                    SET_CORNER(1, face->v[1]);
                    SET_CORNER(2, face->v[0]);
                    if (i == event->debugTriangle) {
                        printf(g_KeMdlBmpDbgCaseCABMsg);
                    }
                } else {
                    buf->edge[1][0] = c - b;
                    buf->edge[0][1] = face->st[2][1] - face->st[1][1];
                    buf->edge[1][2] = face->st[0][1] - face->st[1][1];
                    buf->edge[1][1] = buf->edge[1][0] * buf->edge[0][1] / buf->edge[0][0];
                    SET_CORNER(0, face->v[0]);
                    SET_CORNER(1, face->v[2]);
                    SET_CORNER(2, face->v[1]);
                    if (i == event->debugTriangle) {
                        printf(g_KeMdlBmpDbgCaseABCMsg);
                    }
                }
                if (i == event->debugTriangle) {
                    /* DEBT(FAKE): empty asm statement, emits nothing.  The original leaves the delay slot of the
                     * branch above empty (nop); without a barrier here the compiler moves the first instruction of
                     * the call below into it.  No C construct tried (loops, labels, flags, inline test) kept the nop. */
                    __asm__("");
                    printf(g_KeMdlBmpDbgTexAFmt, face->st[0][0], face->st[0][1]);
                    printf(g_KeMdlBmpDbgTexBFmt, face->st[1][0], face->st[1][1]);
                    printf(g_KeMdlBmpDbgTexCFmt, face->st[2][0], face->st[2][1]);
                }
                pppBuildTextureGradient(buf);
                VU0_GET_MAC_FLAGS(macFlags);
                if (macFlags & 0x40) {
                    pppReverseTextureGradient();
                }
                pppStoreTextureNormal(buf);
                face->normal[0] = ((float *)buf->points)[0];
                face->normal[1] = ((float *)buf->points)[1];
                face->normal[2] = ((float *)buf->points)[2];
                if (i == event->debugTriangle) {
                    printf(g_KeMdlBmpDbgNormalFmt, fptodp(face->normal[0]), fptodp(face->normal[1]), fptodp(face->normal[2]));
                }
            }
        } while (group->ptype != -1);
        op_spr_free(sizeof(KeBumpGradient));
    }
    if (event->shape == PARTICLE_NO_RESOURCE) {
        return;
    }
    if (event->faceShape == PARTICLE_NO_RESOURCE) {
        return;
    }
    if (event->light.classIndex != SCRIPT_CLASS_NONE) {
        light = scriptWorkRef(&event->light);
    } else {
        light = g_KeLensDummy.raw;
    }
    if (light == g_KeLensDummy.raw) {
        return;
    }
    {
        u16 *rgba = SLOT_WORK(u16, base, ctx, 1);
        col[0] = (s16)rgba[0] >> 7;
        col[1] = (s16)rgba[1] >> 7;
        col[2] = (s16)rgba[2] >> 7;
        col[3] = (s16)rgba[3] >> 7;
    }
    sceVu0ScaleVector(col, col, 1.0f / 128.0f);
    sceVu0MulMatrix(world, g_pppWorldMatrix, base->matrix);
    sceVu0SubVector((Vec4 *)direction, (Vec4 *)world[3], (Vec4 *)light);
    sceVu0Normalize(direction, direction);
    req.proj = base->screenMatrix;
    req.mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[event->shape].shape);
    req.mdl2 = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[event->faceShape].shape);
    req.mtx = world;
    req.col = col;
    req.color2 = col;
    req.out = g_pppPacketPtr;
    sceVu0InversMatrix(inverse, world);
    sceVu0ApplyMatrix(direction, inverse, direction);
    sceVu0Normalize(direction, direction);
    req.dbg = event->debugTriangle;
    req.light = direction;
    pppKeMdlBmpDraw(&req);
    g_pppPacketPtr = req.out;
}

void pppKeMdlBmpCon(void) {
}

void pppKeMdlBmpCon2(void) {
}

/* DEBT(ORDER): emits no instruction.  In retail the delay slots of the three clip branches hold a nop, not the loop
 * decrement from the end of the body.  Distances: without the outer barrier 17 (the decrement goes into the slots),
 * without the inner one 2 (the first argument of the call is set two places too early), without both 19; `continue` and
 * a while loop with n-- at its end give the same 19.  Assumption, not proven: the original clip branches were part of
 * the asm text, where the compiler does not see them; our trial of that form did not match retail either. */
#define KE_BMP_BARRIER() __asm__("") /* see above */

#define KE_BMP_PACKET_QWC 0x39

extern s32 g_KeMdlBmpLastDbg;
extern char g_KeMdlBmpDbgRuleMsg[], g_KeMdlBmpDbgPosAFmt[], g_KeMdlBmpDbgPosBFmt[], g_KeMdlBmpDbgPosCFmt[], g_KeMdlBmpDbgTexAFmt[], g_KeMdlBmpDbgTexBFmt[], g_KeMdlBmpDbgTexCFmt[];
void op_packet_add_ot_model(void *, s32, s32, s32);

/* Draws the triangles of a bump-mapped model: for each triangle the vertices, colours, texture coordinates and
 * normals are unpacked into the work area, lit and projected on VU0 and written as one GS packet (0x390 bytes).  A
 * triangle with a vertex clutOffset screen is dropped (and, as in the original, the triangle and face pointers then stay). */
void pppKeMdlBmpDraw(KeBmpReq *req)
{
    OmdH *mdl = req->mdl;
    OmdH *mdl2 = req->mdl2;
    OmdTexturedGroup *ph = omdTextureGroup(mdl);
    OmdTexturedGroup *fh = omdTextureGroup(mdl2);
    T6_LtPt *vtx = omdVertices(mdl);
    T6_LtPt *nrm = (T6_LtPt *)((u8 *)mdl + mdl->na);
    u8 *out = req->out;
    KeBmpWork *wk = op_spr_alloc(sizeof(KeBmpWork));
    OmdGT3L *tri;
    OmdGT3 *fc;
    T6_LtPt *v;
    s16 n;
    s32 clip;
    u64 tex0;
    s32 *lastDebug;

    wk->tag[0] = 0xE02DC00000000001;
    wk->tag[1] = 0x412412412EEEEE;
    wk->tag[3] = GS_REG_TEX0_1;
    wk->tag[4] = 0x53001;
    wk->tag[5] = GS_REG_TEST_1;
    wk->tag[6] = 0x8000000064;
    wk->tag[7] = GS_REG_ALPHA_1;
    wk->tag[8] = 0x61;
    wk->tag[9] = GS_REG_TEX1_1;
    wk->tag[10] = 0;
    wk->tag[11] = GS_REG_CLAMP_1;
    wk->tag[12] = 0x8000000068;
    wk->tag[13] = GS_REG_ALPHA_1;
    wk->tag[15] = GS_REG_TEX0_1;
    wk->tag[16] = 0xB029C00000000001;
    wk->tag[17] = 0x412412412EE;
    wk->tag[18] = 0xB029C00000008001;
    wk->tag[19] = 0x412412412EE;
    wk->tag[20] = 0x8000000062;
    wk->tag[21] = GS_REG_ALPHA_1;
    wk->tail[0] = 0x4C00000008001;
    wk->tail[1] = 0x4141414141414141;
    keBmpSetup(wk, req);
    do {
        tri = (OmdGT3L *)(ph + 1);
        fc = (OmdGT3 *)(fh + 1);
        n = ph->header.pc;
        if (ph->header.ptype != OMD_GT3L || fh->header.ptype != OMD_GT3) {
            op_spr_free(sizeof(KeBmpWork));
            return;
        }
        tex0 = ph->texture.tex0.packed;
        wk->tag[14] = tex0;
        ph = (OmdTexturedGroup *)&tri[n];
        wk->tag[2] = fh->texture.tex0.packed;
        fh = (OmdTexturedGroup *)&fc[n];
        wk->tw[0] = 1 << (s32)((tex0 >> 26) & 0xF);
        wk->tw[1] = 1 << (s32)((tex0 >> 30) & 0xF);
        keBmpLoadTextureTags(wk);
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
            /* DEBT(FAKE): pointer to the debug flag only for the registers; with a plain read here 6 instructions differ. */
            lastDebug = &g_KeMdlBmpLastDbg;
            if (n == req->dbg && *lastDebug != n) {
                printf(g_KeMdlBmpDbgRuleMsg);
                printf(g_KeMdlBmpDbgPosAFmt, wk->pos[0][0], wk->pos[0][1], wk->pos[0][2]);
                printf(g_KeMdlBmpDbgPosBFmt, wk->pos[1][0], wk->pos[1][1], wk->pos[1][2]);
                printf(g_KeMdlBmpDbgPosCFmt, wk->pos[2][0], wk->pos[2][1], wk->pos[2][2]);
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
            if (n == req->dbg && g_KeMdlBmpLastDbg != n) {
                printf(g_KeMdlBmpDbgTexAFmt, wk->uv[0][0], wk->uv[0][1]);
                printf(g_KeMdlBmpDbgTexBFmt, wk->uv[1][0], wk->uv[1][1]);
                printf(g_KeMdlBmpDbgTexCFmt, wk->uv[2][0], wk->uv[2][1]);
            }
            KE_BMP_TRI_BEGIN(clip, out + 0x10, wk, wk->tail);
            if (!(clip & 0xC0)) {
                KE_BMP_TRI_NEXT(clip, out + 0x10, wk, KE_BMP_EMIT0, KE_BMP_LIGHT1, 1);
                if (!(clip & 0xC0)) {
                    KE_BMP_TRI_NEXT(clip, out + 0x10, wk, KE_BMP_EMIT1, KE_BMP_LIGHT2, 2);
                    if (!(clip & 0xC0)) {
                        s32 scratch;
                        KE_BMP_TRI_FINISH(scratch, out + 0x10, wk);
                        op_packet_add_ot_model(out, KE_BMP_PACKET_QWC, wk->tw[2] / 0x3000, 0);
                        out += KE_BMP_PACKET_QWC * 16;
                        tri++;
                        fc++;
                        KE_BMP_BARRIER();
                    }
                }
            }
            KE_BMP_BARRIER();
        }
    } while (ph->header.ptype != -1);
    if (g_KeMdlBmpLastDbg != req->dbg) {
        g_KeMdlBmpLastDbg = req->dbg;
    }
    req->out = out;
    op_spr_free(sizeof(KeBmpWork));
}

