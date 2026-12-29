/* tu_301 0x278c40-0x279f40: medium; unk_278C40 (config/tu_map.tsv) */
/* Particle callbacks for objects that repeat a part of their life. They draw a model with a scrolling texture, one of
 * them optionally with texture animation and centered on the camera, and add keyed steps and speeds to position,
 * angle and scale. When the object jumps back to its loop start, their loop handlers clear the speeds or take the
 * first step back. The last callback creates child objects at the vertices of a vertex group. */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/particle_key.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_light.h"
#include "ffx/particle_scroll.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"

void pppDrawMdlLoopInit(const ParticleScrollKey *s, ParticleScrollWork *d) {
    PARTICLE_START_SCROLL(d, s);
}

void pppDrawMdlLoopCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleScrollWork *w = SLOT_WORK(ParticleScrollWork, base, ctx, 2);

    w->src = 0;
}

void pppDrawMdlLoopCon2(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleScrollWork *w = SLOT_WORK(ParticleScrollWork, base, ctx, 2);

    PARTICLE_STOP_SCROLL(w);
}

void pppDrawMdlLoopDes(void) {
}



void pppDrawMdlLoopDraw(ScriptWork *base, const ParticleScrollKey *k, T6_PrEnt *ctx)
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
        pppDrawMdlLoopInit(k, w);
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
    draw.matrix = base->screenMatrix;
    draw.lightColors = g_pppLightColors.vectors;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.uv.offset.u = (s32)(w->uv.u * 65536.0f);
    draw.localMatrix = base->matrix;
    draw.uv.offset.v = (s32)(w->uv.v * 65536.0f);
    draw.packet = g_pppPacketPtr;
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.unused0A = 0;
    draw.textureOffsets.packed = 0;
    draw.specular = 0;
    draw.secondMatrix = 0;
    draw.drawParams = 0;
    g_pppPacketPtr = op1_md_draw(mdl, &draw);
}

void pppPointLoopRestart(ParticleFloatVectorKey *key, ParticleFloatVectorWork *v) {
    v->key = key;
    v->x = v->y = v->z = 0.0f;
}

void pppPointLoopCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFloatVectorWork *w = SLOT_WORK(ParticleFloatVectorWork, base, ctx, 0);

    w->key = 0;
}

void pppPointLoopCon2(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFloatVectorWork *w = SLOT_WORK(ParticleFloatVectorWork, base, ctx, 0);

    w->x -= w->key->delta[0];
    w->y -= w->key->delta[1];
    w->z -= w->key->delta[2];
}

void pppPointLoop(ScriptWork *base, ParticleFloatVectorKey *k, T6_PrEnt *ctx)
{
    ParticleFloatVectorWork *v = SLOT_WORK(ParticleFloatVectorWork, base, ctx, 0);

    if (g_pppUpdatePaused == 0) {
        if (v->key == 0) {
            pppPointLoopRestart(k, v);
        }
        if (k->frameTime == base->frameTime) {
            v->x += k->delta[0];
            v->y += k->delta[1];
            v->z += k->delta[2];
        }
    }
}

void pppAngleLoopRestart(ParticleIntVectorKey *key, ParticleIntVectorWork *w) {
    w->key = key;
    w->y = 0;
    w->x = 0;
    w->z = 0;
}

void pppAngleLoopCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleIntVectorWork *w = SLOT_WORK(ParticleIntVectorWork, base, ctx, 0);

    w->key = 0;
}

void pppAngleLoopCon2(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleIntVectorWork *w = SLOT_WORK(ParticleIntVectorWork, base, ctx, 0);

    w->x -= w->key->delta[0];
    w->y -= w->key->delta[1];
    w->z -= w->key->delta[2];
}

void pppAngleLoop(ScriptWork *base, ParticleIntVectorKey *k, T6_PrEnt *ctx)
{
    ParticleIntVectorWork *v = SLOT_WORK(ParticleIntVectorWork, base, ctx, 0);

    if (g_pppUpdatePaused == 0) {
        if (v->key == 0) {
            pppAngleLoopRestart(k, v);
        }
        if (k->frameTime == base->frameTime) {
            v->x += k->delta[0];
            v->y += k->delta[1];
            v->z += k->delta[2];
        }
    }
}

void pppScaleLoopRestart(ParticleFloatVectorKey *key, ParticleFloatVectorWork *v) {
    v->key = key;
    v->x = v->y = v->z = 0.0f;
}

void pppScaleLoopCon(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFloatVectorWork *w = SLOT_WORK(ParticleFloatVectorWork, base, ctx, 0);

    w->key = 0;
}

void pppScaleLoopCon2(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFloatVectorWork *w = SLOT_WORK(ParticleFloatVectorWork, base, ctx, 0);

    w->x -= w->key->delta[0];
    w->y -= w->key->delta[1];
    w->z -= w->key->delta[2];
}

void pppScaleLoop(ScriptWork *base, ParticleFloatVectorKey *k, T6_PrEnt *ctx)
{
    ParticleFloatVectorWork *v = SLOT_WORK(ParticleFloatVectorWork, base, ctx, 0);

    if (g_pppUpdatePaused == 0) {
        if (v->key == 0) {
            pppScaleLoopRestart(k, v);
        }
        if (k->frameTime == base->frameTime) {
            v->x += k->delta[0];
            v->y += k->delta[1];
            v->z += k->delta[2];
        }
    }
}

void pppDrawMatrixLoop(ScriptWork *p) {
    sceVu0MulMatrix(p->screenMatrix, &g_pppWorldScreenMatrix, p->matrix);
}

void pppMoveLoopCon(ScriptWork *base, T6_PrEnt *ctx) {
    float *d = SLOT_WORK(float, base, ctx, 1);

    d[0] = d[1] = d[2] = 0.0f;
}

void pppMoveLoopCon2(ScriptWork *base, T6_PrEnt *ctx) {
    pppMoveLoopCon(base, ctx);
}

void pppMoveLoop(ScriptWork *base, ParticleFloatVectorKey *k, T6_PrEnt *ctx)
{
    float *v = SLOT_WORK(float, base, ctx, 0);
    float *d = SLOT_WORK(float, base, ctx, 1);

    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            d[0] += k->delta[0];
            d[1] += k->delta[1];
            d[2] += k->delta[2];
        }
        v[0] += d[0];
        v[1] += d[1];
        v[2] += d[2];
    }
}

void pppAngMoveLoopCon(ScriptWork *base, T6_PrEnt *ctx) {
    int *d = SLOT_WORK(int, base, ctx, 1);

    d[2] = 0;
    d[1] = 0;
    d[0] = 0;
}

void pppAngMoveLoopCon2(ScriptWork *base, T6_PrEnt *ctx) {
    pppAngMoveLoopCon(base, ctx);
}

void pppAngMoveLoop(ScriptWork *base, ParticleIntVectorKey *k, T6_PrEnt *ctx)
{
    int *v = SLOT_WORK(int, base, ctx, 0);
    int *d = SLOT_WORK(int, base, ctx, 1);

    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            d[0] += k->delta[0];
            d[1] += k->delta[1];
            d[2] += k->delta[2];
        }
        v[0] += d[0];
        v[1] += d[1];
        v[2] += d[2];
    }
}

void pppSclMoveLoopCon(ScriptWork *base, T6_PrEnt *ctx) {
    float *d = SLOT_WORK(float, base, ctx, 1);

    d[0] = d[1] = d[2] = 0.0f;
}

void pppSclMoveLoopCon2(ScriptWork *base, T6_PrEnt *ctx) {
    pppSclMoveLoopCon(base, ctx);
}

void pppSclMoveLoop(ScriptWork *base, ParticleFloatVectorKey *k, T6_PrEnt *ctx)
{
    float *v = SLOT_WORK(float, base, ctx, 0);
    float *d = SLOT_WORK(float, base, ctx, 1);

    if (g_pppUpdatePaused == 0) {
        if (k->frameTime == base->frameTime) {
            d[0] += k->delta[0];
            d[1] += k->delta[1];
            d[2] += k->delta[2];
        }
        v[0] += d[0];
        v[1] += d[1];
        v[2] += d[2];
    }
}

typedef struct TextureMotionKey {
    ParticleModelUv motion;
    u8 billboard, animate, animId, frameDelay;
    u16 alphaBlend;
    u8 mode, flag200, flag100, flag2000;
} TextureMotionKey;

typedef struct TextureMotionWork {
    const TextureMotionKey *src;
    ParticleUvMotion uv;
    u8 scrolling;
    ParticleTextureCursor animation;
} TextureMotionWork;

void pppDrawMdlCameraLoopInit(const TextureMotionKey *s, TextureMotionWork *d)
{
    OmdH *shape;
    RcbgTrxTex *h;

    shape = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[s->motion.resIdx].shape);
    d->uv.u = s->motion.delta.u;
    d->uv.v = s->motion.delta.v;
    PARTICLE_STOP_SCROLL(d);
    d->scrolling = 0;
    d->src = s;
    if (s->motion.delta.vu != 0.0f || s->motion.delta.au != 0.0f || s->motion.delta.vv != 0.0f || s->motion.delta.av != 0.0f) {
        d->scrolling = 1;
    }
    d->animation.elapsed = s->frameDelay;
    d->animation.frame = d->animation.count = 0;
    if (s->animate != 0) {
        h = Yn_FpTrxTexGet(s->animId);
        if (h != 0) {
            Yn_FpTrxTexSetAddr(h, omdTextureGroup(shape)->texture.tex0.reg);
            d->animation.count = d->animation.frame = Yn_FpTrxTexGetCnt(h);
        }
    }
}

void pppDrawMdlCameraLoopCon(ScriptWork *base, T6_PrEnt *ctx) {
    TextureMotionWork *w = SLOT_WORK(TextureMotionWork, base, ctx, 2);

    w->src = 0;
}

void pppDrawMdlCameraLoopCon2(ScriptWork *base, T6_PrEnt *ctx) {
    TextureMotionWork *w = SLOT_WORK(TextureMotionWork, base, ctx, 2);

    PARTICLE_STOP_SCROLL(w);
}

void pppDrawMdlCameraLoopDes(void) {
}


void pppDrawMdlCameraLoopDraw(ScriptWork *base, const TextureMotionKey *k, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    float mat0[16] __attribute__((aligned(16)));
    float mat1[16] __attribute__((aligned(16)));
    float mat2[16] __attribute__((aligned(16)));
    float mat3[16] __attribute__((aligned(16)));
    float mat4[16] __attribute__((aligned(16)));
    TextureMotionWork *w;
    OmdH *mdl;

    w = SLOT_WORK(TextureMotionWork, base, ctx, 2);
    if (k->motion.resIdx == 0xFFFF) {
        return;
    }
    mdl = DISC_PTR(OmdH, g_PppCurrentHeapMgr->res[k->motion.resIdx].shape);
    if (mdl == 0) {
        return;
    }
    if (w->src == 0) {
        pppDrawMdlCameraLoopInit(k, w);
    }
    if (g_pppUpdatePaused == 0) {
        if (w->scrolling != 0) {
            ADVANCE_PARTICLE_UV(w, &k->motion, base);
        }
        if (k->animate != 0) {
            w->animation.elapsed++;
            if (w->animation.elapsed >= k->frameDelay) {
                RcbgTrxTex *anim = Yn_FpTrxTexGet(k->animId);
                if (anim != 0) {
                    w->animation.elapsed = 0;
                    PARTICLE_ADVANCE_TEXTURE(anim, w->animation);
                }
            }
        }
    }
    MMI_MUL_COLOR(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    if (k->billboard != 0) {
        sceVu0InversMatrix(mat0, g_pppCameraMatrix);
        sceVu0CopyMatrix(mat1, g_pppWorldMatrix);
        sceVu0CopyVectorXYZ(&mat1[12], &mat0[12]);
        sceVu0MulMatrix(mat3, mat1, base->matrix);
        sceVu0MulMatrix(mat2, g_pppCameraMatrix, mat3);
        sceVu0MulMatrix(mat2, g_pppScreenMatrix, mat2);
    } else {
        sceVu0CopyMatrix(mat2, base->screenMatrix);
        sceVu0CopyMatrix(mat3, base->matrix);
    }
    draw.flags = 0;
    if (k->mode & 2) {
        draw.flags = 4;
    } else if (k->mode & 1) {
        draw.flags = 0x80;
    }
    if (!(mdl->flag & 1)) {
        draw.flags |= 8;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    if (k->flag200 != 0) {
        draw.flags |= 0x200;
    }
    if (k->flag100 != 0) {
        draw.flags |= 0x100;
    }
    if (k->flag2000 != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
        draw.viewMatrix = mat4;
        sceVu0MulMatrix(mat4, g_pppWorldViewMatrix, base->matrix);
    } else {
        draw.viewMatrix = 0;
    }
    draw.workBuffer = g_SgPacketPtr;
    if ((u8)k->alphaBlend == 0xFF) {
        draw.alphaBlend = omdAlphaBlend(mdl);
    } else {
        draw.alphaBlend = k->alphaBlend;
    }
    draw.lightColors = g_pppLightColors.vectors;
    draw.matrix = mat2;
    draw.lightPositions = g_pppLightPositions.vectors;
    draw.localMatrix = mat3;
    draw.uv.offset.u = (s32)(w->uv.u * 65536.0f);
    draw.packet = g_pppPacketPtr;
    draw.uv.offset.v = (s32)(w->uv.v * 65536.0f);
    draw.geometry.points = base->pts;
    draw.geometry.normals = base->normals;
    draw.unused0A = 0;
    draw.textureOffsets.packed = 0;
    draw.specular = 0;
    draw.secondMatrix = 0;
    draw.drawParams = 0;
    g_pppPacketPtr = op1_md_draw((OmdH *)mdl, &draw);
}

void pppVertexApDisPosCon(ScriptWork *base, T6_PrEnt *ctx) {
    PointSpawnState *w = SLOT_WORK(PointSpawnState, base, ctx, 0);

    w->index = 0;
    w->delay = 0;
}

void pppBornVertexRel(ScriptWork *base, EvPointSpawn *ev, T6_LtPt *pt)
{
    T6_PrCls *e;
    ScriptWork *m;
    R6Vec3 *dst;
    Vec4 v;

    if (ev->destination.classIndex != SCRIPT_CLASS_NONE) {
        e = SCRIPT_WORK_CLASS(&ev->destination);
        if (e == 0) {
            m = 0;
        } else {
            m = pppCreatePObject(ppvMng, e);
            if (m == 0) {
                return;
            }
            m->user = base;
        }
        v.x = pt->x;
        v.y = pt->y;
        v.z = pt->z;
        v.w = 1.0f;
        sceVu0ApplyMatrix(&v, base->matrix, &v);
        dst = SCRIPT_WORK_FIELD(m, &ev->destination);
        dst->x = v.x - g_pppWorldMatrix->x;
        dst->y = v.y - g_pppWorldMatrix->y;
        dst->z = v.z - g_pppWorldMatrix->z;
    }
}

void pppVertexApDisPos(ScriptWork *base, EvPointSpawn *ev, T6_PrEnt *ctx)
{
    PointSpawnState *w = SLOT_WORK(PointSpawnState, base, ctx, 0);
    T6_LtGrp *grp;
    T6_LtPt *pts;
    T6_LtPt pt;
    int i;

    if (g_pppUpdatePaused != 0) {
        return;
    }
    if (ev->groupIndex < 0) {
        return;
    }
    if (w->delay == 0) {
        grp = &g_PppCurrentHeapMgr->grp[ev->groupIndex];
        pts = base->pts;
        if (pts == 0) {
            pts = DISC_PTR(T6_LtPt, g_PppCurrentHeapMgr->res[grp->res].pts);
        }
        i = ev->burst.count;
        switch (ev->burst.randomOrder) {
        case 0:
            while (i-- != 0) {
                if (w->index >= grp->n) {
                    w->index = 0;
                }
                pt = pts[DISC_PTR(u16, grp->idx)[w->index++]];
                pppBornVertexRel(base, ev, &pt);
            }
            break;
        case 1:
            while (i-- != 0) {
                pt = pts[DISC_PTR(u16, grp->idx)[(int)(particleKeyRandom() * (float)grp->n)]];
                pppBornVertexRel(base, ev, &pt);
            }
            break;
        }
        w->delay = ev->burst.gate.interval;
    }
    w->delay--;
}
