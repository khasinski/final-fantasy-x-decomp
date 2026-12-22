/* tu_157 0x198f10-0x199e00: medium; rcbgScene (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/field_particle.h"
#include "ffx/yi_image.h"
#include "ffx/yi_snd_req.h"
#include "ffx/rc_bg_ext.h"

void rcbgPreProc(void)
{
    W3Core *core;
    W3Pool *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
    } else {
        pool = 0;
    }
    rcbgSceneProc(pool);
}

void rcbgPreDraw(void)
{
    W3Core *core;
    W3Pool *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
    } else {
        pool = 0;
    }
    rcbgSceneDraw(pool);
}

void rcbgPreDrawLayerChadist(void)
{
    W3Core *core;
    W3Pool *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
    } else {
        pool = 0;
    }
    rcbgSceneDrawLayerChadist(pool);
}

void rcbgPreSetSceneNo(int i)
{
    W3Core *core;
    W3Pool *pool;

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
        rcbgGuideSetModelFromIdMap(g_pMainWork->sub, pool->items[pool->curItem]);
    }
}

void rcbgSceneInit(W3Pool *o) {
    func_002EF0D0(o, 0, 0x120);
    o->flags = 1;
    o->fFC = 10.0f;
}

void rcbgSceneFini(W3Pool *p)
{
    int i;

    for (i = 0; i < p->count; i++) {
        rcbgLayerFini(&p->voices[i]);
    }
    p->count = 0;
    if (p->voices != 0) {
        _rcFree(p->voices);
        p->voices = 0;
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

void rcbgSceneAddObject(W3Pool *p, W3Item *o)
{
    p->nobj++;
    p->objs = _rcRealloc(p->objs, p->nobj * 4, g_RcbgSceneSrcFileName, 0x58);
    p->objs[p->nobj - 1] = o;
}

int rcbgSceneCountObjects(W3Pool *p, int key) {
    int i;
    int n = 0;

    for (i = 0; i < p->nobj; i++) {
        if (p->objs[i]->id == key) {
            n++;
        }
    }
    return n;
}

W3Item *rcbgSceneGetObject(W3Pool *p, int id, int n) {
    int cnt;
    int i;
    W3Item *found;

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

void rcbgSceneDelObject(W3Pool *p, W3Item *o) {
    W3Item *it;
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
            p->objs = _rcRealloc(p->objs, p->nobj * sizeof(W3Item *), g_RcbgSceneSrcFileName, 156);
        }
    }
}

void rcbgSceneDelObjects(W3Pool *p, int id) {
    while (rcbgSceneCountObjects(p, id) > 0) {
        rcbgSceneDelObject(p, rcbgSceneGetObject(p, id, 0));
    }
}

void rcbgSceneProc(W3Pool *p) {
    W3Item *o;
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

void rcbgSceneDrawLayerChadist(W3Pool *p) {
    rcbgSceneSetChadist(p);
    rcbgSceneDrawLayerSorted(p, 0, 1);
}

void rcbgSceneDraw(W3Pool *p) {
    W3Item *o;
    int i;

    for (i = 0; i < p->nobj; i++) {
        o = p->objs[i];
        if (o->draw != 0) {
            o->draw(o);
        }
    }
    rcbgSceneDrawLayer(p);
}

void rcbgSceneProcLayer(W3Pool *p) {
    W3Voice *v = p->voices;
    int i;

    for (i = 0; i < p->count; i++) {
        rcbgLayerProc(v);
        v++;
    }
}

void rcbgSceneDrawLayer(W3Pool *p) {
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

void rcbgSceneDrawLayerSorted(W3Pool *p, int a1, int a2)
{
    Blk64 tag = g_RcbgSceneLayerGsRegsInit;
    int i;
    int j;
    RcbgVoice *v;

    if (a1 != 0 || a2 != 0) {
        rcPacketDataSetAdr((sptr *)((u8 *)p + 0x110), (sptr)W3_CORE()->buf0C);
    }
    if (p->count == 0) {
        return;
    }
    if ((p->flags & 1) == 0) {
        return;
    }
    if (a2 != 0 && p->f108 == 0.0f) {
        return;
    }
    ((u64 *)&tag)[0] = 0x60ULL;
    ((u64 *)&tag)[2] = 0x5000FULL;
    ((u64 *)&tag)[4] = 0x8000008080ULL;
    rcbgSetReg((void *)&tag);
    v = (RcbgVoice *)p->voices;
    for (i = 0; i < p->count; i++, v++) {
        v->flags &= ~0x8000;
    }
    for (i = 0; i < p->count; i++) {
        int best = -1;
        float bestZ = -1.0f;
        RcbgVoice *voices = (RcbgVoice *)p->voices;

        v = voices;
        for (j = 0; j < p->count; j++, v++) {
            if ((v->flags & 0x8000) == 0 && v->z > bestZ) {
                bestZ = v->z;
                best = j;
            }
        }
        if (best == -1) {
            break;
        }
        {
            int doDraw;
            int mode;

            v = &voices[best];
            if (a2 != 0) {
                if (p->f108 > v->z) {
                    mode = 0;
                    doDraw = 0;
                } else {
                    doDraw = !((v->flags >> 6) & 1);
                    mode = v->flags >> 4;
                    mode &= 1;
                }
            } else if (a1 != 0) {
                mode = 0;
                doDraw = v->flags >> 6;
                doDraw &= 1;
            } else {
                doDraw = !((v->flags >> 6) & 1);
                mode = v->flags >> 4;
                mode &= 1;
            }
            if (doDraw != 0) {
                rcbgLayerDraw(v, mode);
            }
            v->flags |= 0x8000;
        }
    }
    rcbgRestoreReg();
    {
        W3Core *core = W3_CORE();
        s32 diff = (sptr)p->pktCur - (sptr)p->w110;
        if (core->w10 < diff) {
            core->w10 = diff;
        }
    }
}

int func_001999A0(void);

void rcbgSceneSetChadist(W3Pool *p)
{
    float v[4];
    Chr *chr;
    W3Core *core;

    if (p->i10C != 0 || func_001999A0() != 0) {
        chr = Sg_GetPlayer();
        if (chr != 0) {
            Ch_GetPos(chr, &v[0], &v[1], &v[2]);
            v[3] = 1.0f;
            sceVu0ApplyMatrix(v, D_003142A0, v);
            p->f108 = (v[2] / v[3]) * 0.1f;
        } else {
            p->f108 = 98.0f;
        }
    } else {
        p->f108 = 0.0f;
    }
    core = W3_CORE();
    core->w10 = 0;
}

int func_001999A0(void)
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

float rcbgSetProjectionMatrixSub(void *out, int a1, float fov, float *out_f, float ox, float oy);
void rcbgSetClipMatrix(float a, float b, float c, float d, float e);
void rcbgSetViewMatrix(float *out, float *eye, float *tgt, float *up, float ang);

void rcbgSceneWaveC0Update(W3Pool *pool)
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
            f = (float)(p->iD4 + func_002EFD78() % p->iD8);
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

void rcbgSceneWaveC0Stop(W3Pool *pool)
{
    pool->iC8 = 0;
    pool->fC0 = pool->fC4 = 0;
}

void rcbgSceneWaveDCProc(W3Pool *pool)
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

void rcbgSceneWaveDCStop(W3Pool *pool)
{
    pool->fB4 = 0;
    pool->iE4 = 0;
}

void rcbgSceneSetPal(W3Pool *pool)
{
    W3Voice *voice;
    int i;

    for (i = 0, voice = pool->voices; i < pool->count; i++, voice++) {
        rcbgPalSetNo(&voice->palette, 0);
    }
}

void rcbgSceneSetMatrix(W3Pool *pool)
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
        rcbgSetClipMatrix(512.0f / p->fB8, 416.0f / p->fBC, scr->f1C, scr->f08, scr->f0C);
        rcbgSetViewMatrix(m1, p->v70, p->v80, p->v90, p->fB4);
        fov += 256.0f;
        MsSetCameraMatrix(fov, 1, (sptr)m0, (sptr)m1, (sptr)p->v80, (sptr)p->v70);
    }
}
