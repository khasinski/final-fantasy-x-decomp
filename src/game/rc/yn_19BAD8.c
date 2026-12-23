/* tu_161 0x19bad8-0x19cfe0: low; ~Yn (config/tu_map.tsv) */
#include "common.h"
#include "ffx/yi_scene_ext.h"
#include "ffx/yi_map.h"
#include "ffx/rc_bg_ext.h"
#include "ffx/field_particle.h"
#include "ffx/yi_snd_req.h"
#include "ffx/battle_fx_ext.h"

void Yn_BgInit(void) {
    rcbgInit();
}

void Yn_BgEnd(void) {
    if (g_pMainWork != 0) {
        rcbgFini();
    }
}

void Yn_PreBgSetData(void *a)
{
    if (g_pMainWork != 0) {
        if (a != 0) {
            rcbgLoadBin(a);
            rcbgPreSetSceneNo(0);
        }
    }
}

void Yn_FieldProc(void) {
    if (g_pMainWork != 0) {
        rcbgProc();
    }
}

void Yn_DrawScene(void) {
    if (g_pMainWork != 0) {
        rcbgDraw();
    }
}

void Yn_SetChadist(void) {
    if (g_pMainWork != 0) {
        rcbgDrawLayerChadist();
    }
}

void Yn_SetChadistEnable(int v)
{
    RcbgPre *core;
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        pool->i10C = v;
    }
}

void Yn_PreBgChangeStage(int a)
{
    if (g_pMainWork != 0) {
        rcbgPreSetSceneNo(a);
    }
}

int func_0019BBF0(void)
{
    return 0;
}

void func_0019BBF8(void)
{
}

void func_0019BC00(void)
{
}

int Yn_MapPartCount(void)
{
    RcbgPre *core;
    RcbgScene *pool;
    int n;

    n = 0;
    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        if (pool != 0) {
            n = pool->count;
        }
    }
    return n;
}

void Yn_PreBgLayerDispOn(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->flags &= ~1;
    }
}

void Yn_PreBgLayerDispOff(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->flags |= 1;
    }
}

void Yn_MapPartSetOffset(int idx, int a, int b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->i0C = a;
        voice->i10 = b;
    }
}

int Yn_MapPartGet0C(int idx)
{
    RcbgLayer *voice;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->i0C;
    }
    return ret;
}

int Yn_MapPartGet10(int idx)
{
    RcbgLayer *voice;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->i10;
    }
    return ret;
}

void Yn_MapPartSet14(int idx, float f)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->f14 = f;
    }
}

float Yn_MapPartGet14(int idx)
{
    RcbgLayer *voice;
    float ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->f14;
    }
    return ret;
}

void Yn_MapPartSet24(int idx, int a, int b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->i24 = a;
        voice->i28 = b;
    }
}

int Yn_MapPartGet24(int idx)
{
    RcbgLayer *voice;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->i24;
    }
    return ret;
}

int Yn_MapPartGet28(int idx)
{
    RcbgLayer *voice;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->i28;
    }
    return ret;
}

void Yn_MapPartSetSize(int idx, int a, int b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->i04 = a;
        voice->i08 = b;
    }
}

int Yn_MapPartGetWidth(int idx)
{
    RcbgLayer *voice;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->i04;
    }
    return ret;
}

int Yn_MapPartGetHeight(int idx)
{
    RcbgLayer *voice;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->i08;
    }
    return ret;
}

void Yn_MapPartSetAlpha(int idx, int v)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->b43 = v;
    }
}

int Yn_MapPartGetAlpha(int idx)
{
    RcbgLayer *voice;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->b43;
    }
    return ret;
}

int Yn_MapPartAnimeGetCount(int idx)
{
    RcbgLayer *voice;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->sub90.n;
    }
    return ret;
}

void Yn_MapPartAnimeSetFrame(int idx, int v)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->sub90.cur = v;
    }
}

void Yn_MapPartAnimeFlag0On(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->sub90.flags |= 1;
    }
}

void Yn_MapPartAnimeFlag0Off(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->sub90.flags &= ~1;
    }
}

void Yn_MapPartAnimeOn(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->sub90.flags |= 2;
    }
}

void Yn_MapPartAnimeOff(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->sub90.flags &= ~2;
    }
}

void Yn_MapPartAnimeSetMode(int idx, u32 v)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->sub90.flags = (voice->sub90.flags & 0xFFFFF0FF) | v;
    }
}

void Yn_PreBgSetScrOffset(float a, float b) {
    RcbgPre *temp_4;
    RcbgScene *var_2;

    if (g_pMainWork != 0) {
        V2_POOL(temp_4, var_2);
        if (var_2 != 0) {
            var_2->fC0 = a;
            var_2->fC4 = b;
            rcbgSceneSetMatrix(var_2);
        }
    }
}

float Yn_PreBgGetScrOffsetX(void)
{
    RcbgPre *core;
    RcbgScene *pool;
    float f;

    f = 0;
    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        if (pool != 0) {
            f = pool->fC0;
        }
    }
    return f;
}

float Yn_PreBgGetScrOffsetY(void)
{
    RcbgPre *core;
    RcbgScene *pool;
    float f;

    f = 0;
    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        if (pool != 0) {
            f = pool->fC4;
        }
    }
    return f;
}

void Yn_SceneWaveC0Start(int a, float f, int b, int c, int d)
{
    RcbgPre *core;
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        pool->iC8 = a;
        pool->fCC = f;
        pool->iD0 = b;
        pool->iD4 = c;
        pool->iD8 = d;
        pool->iDC = 0;
        pool->iE0 = 0;
    }
}

void Yn_SceneWaveC0Stop(void)
{
    RcbgPre *core;
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        rcbgSceneWaveC0Stop(pool);
    }
}

void Yn_PreBgSetScrBank(float f)
{
    RcbgPre *core;
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        if (pool != 0) {
            pool->fB4 = f;
            rcbgSceneSetMatrix(pool);
        }
    }
}

float Yn_PreBgGetScrBank(void)
{
    RcbgPre *core;
    RcbgScene *pool;
    float f;

    f = 0;
    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        if (pool != 0) {
            f = pool->fB4;
        }
    }
    return f;
}

void Yn_SceneSetDC(int a, float f, int b, float g)
{
    RcbgPre *core;
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        pool->iE4 = a;
        pool->fE8 = f;
        pool->iEC = b;
        pool->fF0 = g;
        pool->iF4 = 0;
        pool->iF8 = 0;
    }
}

void Yn_SceneWaveDCStop(void)
{
    RcbgPre *core;
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        V2_POOL(core, pool);
        rcbgSceneWaveDCStop(pool);
    }
}

void YnMapChain_setBit0(void)
{
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        pool = g_pMainWork->core ? g_pMainWork->core->pool : 0;
        if (pool != 0) {
            pool->flags |= 1;
        }
    }
}

void YnMapChain_clearBit0(void)
{
    RcbgPre *core;
    RcbgScene *pool;

    if (g_pMainWork != 0)
    {
        /* DEBT(ORDER): shared pool expansion retains the original null fallback and register lifetimes. */
        V2_POOL(core, pool);
        if (pool != 0)
        {
            pool->flags &= ~1U;
        }
    }
}

void Yn_MapPartAnimeSetRate(int idx, int val)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->sub90.speed = val;
    }
}

void Yn_MapPartAnimeSetLastFrame(int idx)
{
    RcbgLayer *voice;
    R2Anim *sub;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        sub = &voice->sub90;
        sub->cur = (u16)sub->n - 1;
    }
}

void Yn_MapPartSet44(int idx, float a, float b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        if (a != 0) {
            voice->f44 = a;
        }
        if (b != 0) {
            voice->f48 = b;
        }
        voice->i78 = 0;
        voice->i74 = 0;
    }
}

void Yn_MapPartScaleTo(int idx, float a, float b, int n)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        if (a != 0) {
            voice->f58 = a;
            voice->f54 = voice->f44;
        } else {
            voice->f54 = voice->f58 = voice->f44;
        }
        if (b != 0) {
            voice->f60 = b;
            voice->f5C = voice->f48;
        } else {
            voice->f5C = voice->f60 = voice->f48;
        }
        voice->i74 = n;
        voice->i78 = 0;
    }
}

float Yn_MapPartGetScaleX(int idx)
{
    float ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        ret = W3_GetPool()->layers[idx].f44;
    }
    return ret;
}

float Yn_MapPartGetScaleY(int idx)
{
    float ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        ret = W3_GetPool()->layers[idx].f48;
    }
    return ret;
}

void Yn_MapPartSetPos(int idx, float a, float b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = W3_GetPool()->layers + idx;
        voice->f4C = a;
        voice->f50 = b;
        voice->i80 = 0;
        voice->i7C = 0;
    }
}

void Yn_MapPartMoveTo(int idx, float a, float b, int n)
{
    RcbgPre *core;
    RcbgScene *pool;
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        if (g_pMainWork != 0) {
            V2_POOL(core, pool);
        } else {
            pool = 0;
        }
        voice = pool->layers + idx;
        voice->f64 = voice->f4C;
        voice->f68 = a;
        voice->f6C = voice->f50;
        voice->f70 = b;
        voice->i7C = n;
        voice->i80 = 0;
    }
}

float Yn_MapPartGetPosX(int idx)
{
    RcbgLayer *voice;
    float ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->f4C;
    }
    return ret;
}

float Yn_MapPartGetPosY(int idx)
{
    RcbgLayer *voice;
    float ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        voice = W3_GetPool()->layers + idx;
        ret = voice->f50;
    }
    return ret;
}

void Yn_GuideMapSetupStub(void) {
}

void Yn_GuideMapRemoveStub(void)
{
}

void Yn_GuideMapProc(void)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideUpdate(g_pMainWork->guide);
    }
}

void Yn_GuideMapProcEx(int a)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideUpdateEx(g_pMainWork->guide, a);
    }
}

void Yn_GuideMapSetData(void *a)
{
    Yn_PreBgSetData(a);
}

void Yn_GuideMapSetMode(int a)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetTarget(g_pMainWork->guide, a);
    }
}

void Yn_GuideMapSetSize(int a)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetSize(g_pMainWork->guide, a);
    }
}

void Yn_GuideMapSetPos(int a, int b)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetPos(g_pMainWork->guide, a, b);
    }
}

void Yn_GuideMapSetFlag3(int a)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetFlag3(g_pMainWork->guide, a);
    }
}

void Yn_GuideMapSetDispProg(int a)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetDispProg(g_pMainWork->guide, a);
    }
}

void Yn_GuideMapSetFlags(int a)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetFlags(g_pMainWork->guide, a);
    }
}

void Yn_GuideMapClearFlags(int a)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideClearFlags(g_pMainWork->guide, a);
    }
}

void Yn_GuideMapSetLimit(float f)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetLimit(g_pMainWork->guide, f);
    }
}

float Yn_GuideMapGetLimit(void)
{
    float ret;

    ret = 0;
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        ret = rcbgGuideGetLimit(g_pMainWork->guide);
    }
    return ret;
}

void Yn_GuideMapSetMapNo(s32 v) {
    RcbgPre *temp_2;
    RcbgScene *var_5;

    if ((g_pMainWork != 0) && (g_pMainWork->guide != 0)) {
        V2_POOL(temp_2, var_5);
        if ((var_5 != 0) && (v >= 0) && (v < var_5->numItems)) {
            var_5->curItem = (s16) v;
            rcbgGuideSetModelFromIdMap(g_pMainWork->guide, var_5->items[v]);
        }
    }
}

int Yn_GuideMapGetMapNo(void)
{
    RcbgPre *core;
    RcbgScene *pool;
    int n;

    n = -1;
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        V2_POOL(core, pool);
        if (pool != 0) {
            n = pool->curItem;
        }
    }
    return n;
}

void Yn_FpSetData(void *a) {
    Yn_PreBgSetData(a);
}
