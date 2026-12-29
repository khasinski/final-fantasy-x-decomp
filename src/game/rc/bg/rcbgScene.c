/* tu_157 0x198f10-0x199e00: medium; rcbgScene (config/tu_map.tsv) */
/* One scene of the pre-rendered background: a list of picture layers, a list of objects with their own update and
 * draw functions, and the fixed camera. Called every frame through rcbgMain.c. It draws the layers in order of depth,
 * some only after the 3D scene, and an extra pass, switched on by the map script, draws only the layers not nearer
 * than the player. It also shakes the screen offset, rocks the camera tilt and sets the camera matrices. */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"

void rcbgPreProc(void)
{
    RcbgScene *pool;

    pool = RCBG_SCENE();
    rcbgSceneProc(pool);
}

void rcbgPreDraw(void)
{
    RcbgScene *pool;

    pool = RCBG_SCENE();
    rcbgSceneDraw(pool);
}

void rcbgPreDrawLayerChadist(void)
{
    RcbgScene *pool;

    pool = RCBG_SCENE();
    rcbgSceneDrawLayerChadist(pool);
}

void rcbgPreSetSceneNo(int i)
{
    RcbgPre *core;
    RcbgScene *pool;

    core = 0;
    if (g_pMainWork != 0) {
        core = g_pMainWork->core;
    }
    if (core != 0 && i >= 0 && i < core->npool) {
        core->pool = &core->pools[i];
        rcbgSceneChkSortLayer(core->pool);
        if (core->npool >= 2) {
            pool = core->pools;
        } else {
            pool = core->pool;
        }
        rcbgGuideSetModelFromIdMap(g_pMainWork->guide, pool->items[pool->curItem]);
    }
}

void rcbgSceneInit(RcbgScene *o) {
    memset(o, 0, 0x120);
    o->flags = 1;
    o->fFC = 10.0f;
}

void rcbgSceneFini(RcbgScene *p)
{
    int i;

    for (i = 0; i < p->count; i++) {
        rcbgLayerFini(&p->layers[i]);
    }
    p->count = 0;
    if (p->layers != 0) {
        _rcFree(p->layers);
        p->layers = 0;
    }
    for (i = 0; i < p->nobj; i++) {
        if (p->objs[i]->dtor != 0) {
            p->objs[i]->dtor(p->objs[i]);
        }
    }
    p->nobj = 0;
    if (p->objs != 0) {
        _rcFree(p->objs);
        p->objs = 0;
    }
    if (p->buf14 != 0) {
        _rcFree(p->buf14);
        p->buf14 = 0;
    }
    for (i = 0; i < p->numItems; i++) {
        if (p->items[i] != 0) {
            rcbgModelDelete(p->items[i]);
            p->items[i] = 0;
        }
    }
    p->numItems = 0;
}

void rcbgSceneAddObject(RcbgScene *p, RcbgObject *o)
{
    p->nobj++;
    p->objs = _rcRealloc(p->objs, p->nobj * 4, g_RcbgSceneSrcFileName, 0x58);
    p->objs[p->nobj - 1] = o;
}

int rcbgSceneCountObjects(RcbgScene *p, int key) {
    int i;
    int n = 0;

    for (i = 0; i < p->nobj; i++) {
        if (p->objs[i]->id == key) {
            n++;
        }
    }
    return n;
}

RcbgObject *rcbgSceneGetObject(RcbgScene *p, int id, int n) {
    int cnt;
    int i;
    RcbgObject *found;

    cnt = 0;
    found = 0;
    for (i = 0; i < p->nobj; i++) {
        if (p->objs[i]->id == id) {
            if (cnt == n) {
                found = p->objs[i];
                break;
            }
            cnt++;
        }
    }
    return found;
}

void rcbgSceneDelObject(RcbgScene *p, RcbgObject *o) {
    RcbgObject *it;
    int i;

    for (i = 0; i < p->nobj; i++) {
        it = p->objs[i];
        if (it == o) {
            if (it->dtor != 0) {
                it->dtor(it);
            }
            for (; i < p->nobj - 1; i++) {
                p->objs[i] = p->objs[i + 1];
            }
            p->nobj--;
            p->objs = _rcRealloc(p->objs, p->nobj * sizeof(RcbgObject *), g_RcbgSceneSrcFileName, 156);
        }
    }
}

void rcbgSceneDelObjects(RcbgScene *p, int id) {
    while (rcbgSceneCountObjects(p, id) > 0) {
        rcbgSceneDelObject(p, rcbgSceneGetObject(p, id, 0));
    }
}

void rcbgSceneProc(RcbgScene *p) {
    RcbgObject *o;
    int i;

    for (i = 0; i < p->nobj; i++) {
        o = p->objs[i];
        if (o->update != 0) {
            o->update(o);
        }
    }
    if (p->count != 0) {
        rcbgSceneSetMatrix(p);
    }
    rcbgSceneWaveC0Update(p);
    rcbgSceneWaveDCProc(p);
    rcbgSceneProcLayer(p);
}

void rcbgSceneDrawLayerChadist(RcbgScene *p) {
    rcbgSceneSetChadist(p);
    rcbgSceneDrawLayerSorted(p, 0, 1);
}

void rcbgSceneDraw(RcbgScene *p) {
    RcbgObject *o;
    int i;

    for (i = 0; i < p->nobj; i++) {
        o = p->objs[i];
        if (o->draw != 0) {
            o->draw(o);
        }
    }
    rcbgSceneDrawLayer(p);
}

void rcbgSceneProcLayer(RcbgScene *p) {
    RcbgLayer *v = p->layers;
    int i;

    for (i = 0; i < p->count; i++) {
        rcbgLayerProc(v);
        v++;
    }
}

void rcbgSceneDrawLayer(RcbgScene *p) {
    rcbgSceneDrawLayerSorted(p, 0, 0);
    op_func_after_ot3d_set(rcbgSceneDrawLayerAfterOt3d, p, 0, 1);
}

void rcbgSceneDrawLayerAfterOt3d(void *pool, void *unused) {
    rcbgSceneDrawLayerSorted(pool, 1, 0);
}

extern Blk64 g_RcbgSceneLayerGsRegsInit;
void rcPacketDataSetAdr(sptr *p, sptr v);
void rcbgLayerDraw(void *, int);
void rcbgRestoreReg(void);

typedef struct RcbgVoice {
    s32 flags;
    u8 pad4[0x10];
    float z;
    u8 pad18[0xA8];
} RcbgVoice;

enum { LAYER_LATE = 0x40, LAYER_DRAWN = 0x8000 };

/* Draws the layers from the farthest to the nearest. lateOnly: those with LAYER_LATE, else the others. farOnly: also
 * leaves out the layers in front of the split depth. */
void rcbgSceneDrawLayerSorted(RcbgScene *scene, int lateOnly, int farOnly)
{
    Blk64 tag = g_RcbgSceneLayerGsRegsInit;
    int i;
    int j;
    RcbgVoice *layer;

    if (lateOnly != 0 || farOnly != 0) {
        rcPacketDataSetAdr((sptr *)&scene->w110, (sptr)RCBG_PRE()->buf0C);
    }
    if (scene->count == 0) {
        return;
    }
    if ((scene->flags & 1) == 0) {
        return;
    }
    if (farOnly != 0 && scene->splitDepth == 0.0f) {
        return;
    }
    ((u64 *)&tag)[0] = 0x60ULL;
    ((u64 *)&tag)[2] = 0x5000FULL;
    ((u64 *)&tag)[4] = 0x8000008080ULL;
    rcbgSetReg((void *)&tag);
    layer = (RcbgVoice *)scene->layers;
    for (i = 0; i < scene->count; i++, layer++) {
        layer->flags &= ~LAYER_DRAWN;
    }
    for (i = 0; i < scene->count; i++) {
        int best = -1;
        float bestZ = -1.0f;
        RcbgVoice *layers = (RcbgVoice *)scene->layers;

        layer = layers;
        for (j = 0; j < scene->count; j++, layer++) {
            if ((layer->flags & LAYER_DRAWN) == 0 && layer->z > bestZ) {
                bestZ = layer->z;
                best = j;
            }
        }
        if (best == -1) {
            break;
        }
        {
            int doDraw;
            int mode;

            layer = &layers[best];
            if (farOnly != 0) {
                if (scene->splitDepth > layer->z) {
                    mode = 0;
                    doDraw = 0;
                } else {
                    doDraw = !((layer->flags >> 6) & 1);
                    mode = layer->flags >> 4;
                    mode &= 1;
                }
            } else if (lateOnly != 0) {
                mode = 0;
                doDraw = layer->flags >> 6;
                doDraw &= 1;
            } else {
                doDraw = !((layer->flags >> 6) & 1);
                mode = layer->flags >> 4;
                mode &= 1;
            }
            if (doDraw != 0) {
                rcbgLayerDraw(layer, mode);
            }
            layer->flags |= LAYER_DRAWN;
        }
    }
    rcbgRestoreReg();
    {
        RcbgPre *core = RCBG_PRE();
        s32 diff = (sptr)scene->pktCur - (sptr)scene->w110;
        if (core->w10 < diff) {
            core->w10 = diff;
        }
    }
}

int rcbgSceneForceChadistStub(void);

void rcbgSceneSetChadist(RcbgScene *p)
{
    float v[4];
    Chr *chr;
    RcbgPre *core;

    if (p->i10C != 0 || rcbgSceneForceChadistStub() != 0) {
        chr = Sg_GetPlayer();
        if (chr != 0) {
            Ch_GetPos(chr, &v[0], &v[1], &v[2]);
            v[3] = 1.0f;
            sceVu0ApplyMatrix(v, ms_camera_matrix, v);
            p->splitDepth = (v[2] / v[3]) * 0.1f;
        } else {
            p->splitDepth = 98.0f;
        }
    } else {
        p->splitDepth = 0.0f;
    }
    core = RCBG_PRE();
    core->w10 = 0;
}

int rcbgSceneForceChadistStub(void)
{
    return 0;
}

typedef struct {
    u8 pad00[0x64];
    int i64;
    u8 pad68[8];
    float v70[4];
    float v80[4];
    float v90[4];
    u8 padA0[0x10];
    float fB0;
    float fB4;
    float fB8;
    float fBC;
    float fC0;
    float fC4;
    int iC8;
    float fCC;
    int iD0;
    int iD4;
    int iD8;
    float fDC;
    int iE0;
    int iE4;
    float fE8;
    int iEC;
    float fF0;
    float fF4;
    int iF8;
    float fFC;
} RcbgScenePool;

float rcbgSetProjectionMatrixSub(void *out, int unused, float fov, float *out_f, float ox, float oy);
void rcbgSetClipMatrix(float a, float b, float c, float d, float e);
void rcbgSetViewMatrix(float *out, float *eye, float *tgt, float *up, float ang);

void rcbgSceneWaveC0Update(RcbgScene *pool)
{
    RcbgScenePool *p = (RcbgScenePool *)pool;
    float s;
    float f;
    int odd;

    if (p->iC8 != 0) {
        odd = p->iC8 & 1;
        s = eff_sin_t[(((u32)(int)(p->fDC * 65536.0f / 6.2831855f) + 0x4000) >> 4) & 0xFFF];
        switch ((p->iC8 - 1) / 2) {
        case 0:
            break;
        case 1:
            if (p->iD0 > 0) {
                s *= (float)(p->iD0 - p->iE0) / (float)p->iD0;
            }
            break;
        }
        if (p->iD8 > 0) {
            f = (float)(p->iD4 + rand() % p->iD8);
        } else {
            f = (float)p->iD4;
        }
        if (odd != 0) {
            p->fC0 = s * f;
        } else {
            p->fC4 = s * f;
        }
        p->fDC += p->fCC;
        p->iE0++;
        if (p->iD0 > 0 && p->iE0 >= p->iD0) {
            rcbgSceneWaveC0Stop(pool);
        }
        rcbgSceneSetMatrix(pool);
    }
}

void rcbgSceneWaveC0Stop(RcbgScene *pool)
{
    pool->iC8 = 0;
    pool->fC0 = pool->fC4 = 0;
}

void rcbgSceneWaveDCProc(RcbgScene *pool)
{
    RcbgScenePool *p = (RcbgScenePool *)pool;
    float s;

    if (p->iE4 != 0) {
        s = eff_sin_t[((u32)(int)(p->fF4 * 65536.0f / 6.2831855f) >> 4) & 0xFFF];
        switch (p->iE4) {
        case 1:
            break;
        case 2:
            if (p->iEC > 0) {
                s *= (float)(p->iEC - p->iF8) / (float)p->iEC;
            }
            break;
        }
        p->fB4 = s * p->fF0;
        p->fF4 += p->fE8;
        p->iF8++;
        if (p->iEC > 0 && p->iF8 >= p->iEC) {
            rcbgSceneWaveDCStop(pool);
        }
        rcbgSceneSetMatrix(pool);
    }
}

void rcbgSceneWaveDCStop(RcbgScene *pool)
{
    pool->fB4 = 0;
    pool->iE4 = 0;
}

void rcbgSceneSetPal(RcbgScene *pool)
{
    RcbgLayer *voice;
    int i;

    for (i = 0, voice = pool->layers; i < pool->count; i++, voice++) {
        rcbgPalSetNo(&voice->palette, 0);
    }
}

void rcbgSceneSetMatrix(RcbgScene *pool)
{
    RcbgScenePool *p = (RcbgScenePool *)pool;
    float m0[16];
    float m1[16];
    float fov;
    Chr *chr;
    MsScreen *scr = ms_screen;

    if (p->fB0 != 0.0f) {
        chr = Sg_GetPlayer();
        if (chr != 0) {
            Ch_SetClipZ(chr, 1000.0f);
        }
        p->fB8 = rcbgSetProjectionMatrixSub(m0, 1, p->fB0, &fov, p->fC0, p->fC4 + (float)p->i64);
        p->fBC = p->fB8 * (7.0f / 6.0f);
        rcbgSetClipMatrix(512.0f / p->fB8, 416.0f / p->fBC, scr->screenDepth, scr->nearPlane, scr->farPlane);
        rcbgSetViewMatrix(m1, p->v70, p->v80, p->v90, p->fB4);
        fov += 256.0f;
        MsSetCameraMatrix(fov, 1, m0, m1, p->v80, p->v70);
    }
}
