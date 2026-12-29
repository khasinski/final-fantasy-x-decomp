/* tu_161 0x19bad8-0x19cfe0: low; ~Yn (config/tu_map.tsv) */
/* Entry points of the rcbg background module for the rest of the game; without its main work they do nothing. The
 * main loop in sg_main.c calls them to update and draw the scene. Event script commands in yi/ use them for the
 * layers (show, size, scale, alpha, frame animation) and for scrolling, tilting or shaking the whole picture. The
 * last part controls the guide map in the same way. */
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
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
        pool->farPassOn = v;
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
    RcbgScene *pool;
    int n;

    n = 0;
    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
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
        voice = RCBG_SCENE()->layers + idx;
        voice->flags &= ~1;
    }
}

void Yn_PreBgLayerDispOff(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->flags |= 1;
    }
}

void Yn_MapPartSetOffset(int idx, int a, int b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->x = a;
        voice->y = b;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->x;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->y;
    }
    return ret;
}

void Yn_MapPartSet14(int idx, float f)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->depth[0] = f;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->depth[0];
    }
    return ret;
}

void Yn_MapPartSet24(int idx, int a, int b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->u = a;
        voice->v = b;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->u;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->v;
    }
    return ret;
}

void Yn_MapPartSetSize(int idx, int a, int b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->width = a;
        voice->height = b;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->width;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->height;
    }
    return ret;
}

void Yn_MapPartSetAlpha(int idx, int v)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->alpha = v;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->alpha;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->anim.n;
    }
    return ret;
}

void Yn_MapPartAnimeSetFrame(int idx, int v)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->anim.cur = v;
    }
}

void Yn_MapPartAnimeFlag0On(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->anim.flags |= 1;
    }
}

void Yn_MapPartAnimeFlag0Off(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->anim.flags &= ~1;
    }
}

void Yn_MapPartAnimeOn(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->anim.flags |= 2;
    }
}

void Yn_MapPartAnimeOff(int idx)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->anim.flags &= ~2;
    }
}

void Yn_MapPartAnimeSetMode(int idx, u32 v)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->anim.flags = (voice->anim.flags & 0xFFFFF0FF) | v;
    }
}

void Yn_PreBgSetScrOffset(float x, float y) {
    RcbgScene *scene;

    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            scene->offsetX = x;
            scene->offsetY = y;
            rcbgSceneSetMatrix(scene);
        }
    }
}

float Yn_PreBgGetScrOffsetX(void)
{
    RcbgScene *pool;
    float f;

    f = 0;
    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
        if (pool != 0) {
            f = pool->offsetX;
        }
    }
    return f;
}

float Yn_PreBgGetScrOffsetY(void)
{
    RcbgScene *pool;
    float f;

    f = 0;
    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
        if (pool != 0) {
            f = pool->offsetY;
        }
    }
    return f;
}

void Yn_SceneWaveC0Start(int a, float f, int b, int c, int d)
{
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
        pool->shakeMode = a;
        pool->shakeSpeed = f;
        pool->shakeFrames = b;
        pool->shakeAmount = c;
        pool->shakeRandom = d;
        pool->shakePhase = 0;
        pool->shakeFrame = 0;
    }
}

void Yn_SceneWaveC0Stop(void)
{
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
        rcbgSceneWaveC0Stop(pool);
    }
}

void Yn_PreBgSetScrBank(float f)
{
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
        if (pool != 0) {
            pool->roll = f;
            rcbgSceneSetMatrix(pool);
        }
    }
}

float Yn_PreBgGetScrBank(void)
{
    RcbgScene *pool;
    float f;

    f = 0;
    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
        if (pool != 0) {
            f = pool->roll;
        }
    }
    return f;
}

void Yn_SceneSetDC(int a, float f, int b, float g)
{
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
        pool->rollMode = a;
        pool->rollSpeed = f;
        pool->rollFrames = b;
        pool->rollAmount = g;
        pool->rollPhase = 0;
        pool->rollFrame = 0;
    }
}

void Yn_SceneWaveDCStop(void)
{
    RcbgScene *pool;

    if (g_pMainWork != 0) {
        pool = RCBG_SCENE();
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
    RcbgScene *pool;

    if (g_pMainWork != 0)
    {
                pool = RCBG_SCENE();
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
        voice = RCBG_SCENE()->layers + idx;
        voice->anim.speed = val;
    }
}

void Yn_MapPartAnimeSetLastFrame(int idx)
{
    RcbgLayer *voice;
    R2Anim *sub;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        sub = &voice->anim;
        sub->cur = (u16)sub->n - 1;
    }
}

void Yn_MapPartSet44(int idx, float a, float b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        if (a != 0) {
            voice->scaleX = a;
        }
        if (b != 0) {
            voice->scaleY = b;
        }
        voice->scaleFrame = 0;
        voice->scaleFrames = 0;
    }
}

void Yn_MapPartScaleTo(int idx, float a, float b, int n)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        if (a != 0) {
            voice->scaleToX = a;
            voice->scaleFromX = voice->scaleX;
        } else {
            voice->scaleFromX = voice->scaleToX = voice->scaleX;
        }
        if (b != 0) {
            voice->scaleToY = b;
            voice->scaleFromY = voice->scaleY;
        } else {
            voice->scaleFromY = voice->scaleToY = voice->scaleY;
        }
        voice->scaleFrames = n;
        voice->scaleFrame = 0;
    }
}

float Yn_MapPartGetScaleX(int idx)
{
    float ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        ret = RCBG_SCENE()->layers[idx].scaleX;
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
        ret = RCBG_SCENE()->layers[idx].scaleY;
    }
    return ret;
}

void Yn_MapPartSetPos(int idx, float a, float b)
{
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        voice = RCBG_SCENE()->layers + idx;
        voice->centerX = a;
        voice->centerY = b;
        voice->moveFrame = 0;
        voice->moveFrames = 0;
    }
}

void Yn_MapPartMoveTo(int idx, float a, float b, int n)
{
    RcbgScene *pool;
    RcbgLayer *voice;

    if (idx < Yn_MapPartCount()) {
        pool = RCBG_SCENE();
        voice = pool->layers + idx;
        voice->moveFromX = voice->centerX;
        voice->moveToX = a;
        voice->moveFromY = voice->centerY;
        voice->moveToY = b;
        voice->moveFrames = n;
        voice->moveFrame = 0;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->centerX;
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
        voice = RCBG_SCENE()->layers + idx;
        ret = voice->centerY;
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

void Yn_GuideMapSetMapNo(s32 mapNo) {
    RcbgScene *scene;

    if ((g_pMainWork != 0) && (g_pMainWork->guide != 0)) {
        scene = RCBG_SCENE();
        if ((scene != 0) && (mapNo >= 0) && (mapNo < scene->numItems)) {
            scene->curItem = (s16) mapNo;
            rcbgGuideSetModelFromIdMap(g_pMainWork->guide, scene->items[mapNo]);
        }
    }
}

int Yn_GuideMapGetMapNo(void)
{
    RcbgScene *pool;
    int n;

    n = -1;
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        pool = RCBG_SCENE();
        if (pool != 0) {
            n = pool->curItem;
        }
    }
    return n;
}

void Yn_FpSetData(void *a) {
    Yn_PreBgSetData(a);
}
