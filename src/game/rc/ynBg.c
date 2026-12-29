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

void Yn_PreBgSetData(void *data)
{
    if (g_pMainWork != 0) {
        if (data != 0) {
            rcbgLoadBin(data);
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

void Yn_SetChadistEnable(int on)
{
    RcbgScene *scene;

    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        scene->farPassOn = on;
    }
}

void Yn_PreBgChangeStage(int stage)
{
    if (g_pMainWork != 0) {
        rcbgPreSetSceneNo(stage);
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
    RcbgScene *scene;
    int n;

    n = 0;
    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            n = scene->count;
        }
    }
    return n;
}

void Yn_PreBgLayerDispOn(int idx)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->flags &= ~1;
    }
}

void Yn_PreBgLayerDispOff(int idx)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->flags |= 1;
    }
}

void Yn_MapPartSetOffset(int idx, int x, int y)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->x = x;
        layer->y = y;
    }
}

int Yn_MapPartGetOffsetX(int idx)
{
    RcbgLayer *layer;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->x;
    }
    return ret;
}

int Yn_MapPartGetOffsetY(int idx)
{
    RcbgLayer *layer;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->y;
    }
    return ret;
}

void Yn_MapPartSetDepth(int idx, float depth)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->depth[0] = depth;
    }
}

float Yn_MapPartGetDepth(int idx)
{
    RcbgLayer *layer;
    float ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->depth[0];
    }
    return ret;
}

void Yn_MapPartSetUv(int idx, int u, int v)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->u = u;
        layer->v = v;
    }
}

int Yn_MapPartGetU(int idx)
{
    RcbgLayer *layer;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->u;
    }
    return ret;
}

int Yn_MapPartGetV(int idx)
{
    RcbgLayer *layer;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->v;
    }
    return ret;
}

void Yn_MapPartSetSize(int idx, int width, int height)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->width = width;
        layer->height = height;
    }
}

int Yn_MapPartGetWidth(int idx)
{
    RcbgLayer *layer;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->width;
    }
    return ret;
}

int Yn_MapPartGetHeight(int idx)
{
    RcbgLayer *layer;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->height;
    }
    return ret;
}

void Yn_MapPartSetAlpha(int idx, int alpha)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->alpha = alpha;
    }
}

int Yn_MapPartGetAlpha(int idx)
{
    RcbgLayer *layer;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->alpha;
    }
    return ret;
}

int Yn_MapPartAnimeGetCount(int idx)
{
    RcbgLayer *layer;
    int ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->anim.n;
    }
    return ret;
}

void Yn_MapPartAnimeSetFrame(int idx, int frame)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->anim.cur = frame;
    }
}

void Yn_MapPartAnimeFlag0On(int idx)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->anim.flags |= 1;
    }
}

void Yn_MapPartAnimeFlag0Off(int idx)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->anim.flags &= ~1;
    }
}

void Yn_MapPartAnimeOn(int idx)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->anim.flags |= 2;
    }
}

void Yn_MapPartAnimeOff(int idx)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->anim.flags &= ~2;
    }
}

void Yn_MapPartAnimeSetMode(int idx, u32 mode)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->anim.flags = (layer->anim.flags & 0xFFFFF0FF) | mode;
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
    RcbgScene *scene;
    float f;

    f = 0;
    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            f = scene->offsetX;
        }
    }
    return f;
}

float Yn_PreBgGetScrOffsetY(void)
{
    RcbgScene *scene;
    float f;

    f = 0;
    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            f = scene->offsetY;
        }
    }
    return f;
}

void Yn_SceneShakeStart(int mode, float speed, int frames, int amount, int random)
{
    RcbgScene *scene;

    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        scene->shakeMode = mode;
        scene->shakeSpeed = speed;
        scene->shakeFrames = frames;
        scene->shakeAmount = amount;
        scene->shakeRandom = random;
        scene->shakePhase = 0;
        scene->shakeFrame = 0;
    }
}

void Yn_SceneShakeStop(void)
{
    RcbgScene *scene;

    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        rcbgSceneShakeStop(scene);
    }
}

void Yn_PreBgSetScrBank(float roll)
{
    RcbgScene *scene;

    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            scene->roll = roll;
            rcbgSceneSetMatrix(scene);
        }
    }
}

float Yn_PreBgGetScrBank(void)
{
    RcbgScene *scene;
    float f;

    f = 0;
    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            f = scene->roll;
        }
    }
    return f;
}

void Yn_SceneRollStart(int mode, float speed, int frames, float amount)
{
    RcbgScene *scene;

    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        scene->rollMode = mode;
        scene->rollSpeed = speed;
        scene->rollFrames = frames;
        scene->rollAmount = amount;
        scene->rollPhase = 0;
        scene->rollFrame = 0;
    }
}

void Yn_SceneRollStop(void)
{
    RcbgScene *scene;

    if (g_pMainWork != 0) {
        scene = RCBG_SCENE();
        rcbgSceneRollStop(scene);
    }
}

void YnMapChain_setBit0(void)
{
    RcbgScene *scene;

    if (g_pMainWork != 0) {
        scene = g_pMainWork->core ? g_pMainWork->core->pool : 0;
        if (scene != 0) {
            scene->flags |= 1;
        }
    }
}

void YnMapChain_clearBit0(void)
{
    RcbgScene *scene;

    if (g_pMainWork != 0)
    {
                scene = RCBG_SCENE();
        if (scene != 0)
        {
            scene->flags &= ~1U;
        }
    }
}

void Yn_MapPartAnimeSetRate(int idx, int val)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->anim.speed = val;
    }
}

void Yn_MapPartAnimeSetLastFrame(int idx)
{
    RcbgLayer *layer;
    R2Anim *sub;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        sub = &layer->anim;
        sub->cur = (u16)sub->n - 1;
    }
}

void Yn_MapPartSetScale(int idx, float x, float y)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        if (x != 0) {
            layer->scaleX = x;
        }
        if (y != 0) {
            layer->scaleY = y;
        }
        layer->scaleFrame = 0;
        layer->scaleFrames = 0;
    }
}

void Yn_MapPartScaleTo(int idx, float x, float y, int frames)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        if (x != 0) {
            layer->scaleToX = x;
            layer->scaleFromX = layer->scaleX;
        } else {
            layer->scaleFromX = layer->scaleToX = layer->scaleX;
        }
        if (y != 0) {
            layer->scaleToY = y;
            layer->scaleFromY = layer->scaleY;
        } else {
            layer->scaleFromY = layer->scaleToY = layer->scaleY;
        }
        layer->scaleFrames = frames;
        layer->scaleFrame = 0;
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

void Yn_MapPartSetPos(int idx, float x, float y)
{
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        layer = RCBG_SCENE()->layers + idx;
        layer->centerX = x;
        layer->centerY = y;
        layer->moveFrame = 0;
        layer->moveFrames = 0;
    }
}

void Yn_MapPartMoveTo(int idx, float x, float y, int frames)
{
    RcbgScene *scene;
    RcbgLayer *layer;

    if (idx < Yn_MapPartCount()) {
        scene = RCBG_SCENE();
        layer = scene->layers + idx;
        layer->moveFromX = layer->centerX;
        layer->moveToX = x;
        layer->moveFromY = layer->centerY;
        layer->moveToY = y;
        layer->moveFrames = frames;
        layer->moveFrame = 0;
    }
}

float Yn_MapPartGetPosX(int idx)
{
    RcbgLayer *layer;
    float ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->centerX;
    }
    return ret;
}

float Yn_MapPartGetPosY(int idx)
{
    RcbgLayer *layer;
    float ret;
    int count;

    count = Yn_MapPartCount();
    ret = 0;
    if (idx < count) {
        layer = RCBG_SCENE()->layers + idx;
        ret = layer->centerY;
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

void Yn_GuideMapSetData(void *data)
{
    Yn_PreBgSetData(data);
}

void Yn_GuideMapSetMode(int mode)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetTarget(g_pMainWork->guide, mode);
    }
}

void Yn_GuideMapSetSize(int size)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetSize(g_pMainWork->guide, size);
    }
}

void Yn_GuideMapSetPos(int x, int y)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetPos(g_pMainWork->guide, x, y);
    }
}

void Yn_GuideMapSetFlag3(int on)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetFlag3(g_pMainWork->guide, on);
    }
}

void Yn_GuideMapSetDispProg(int on)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetDispProg(g_pMainWork->guide, on);
    }
}

void Yn_GuideMapSetFlags(int flags)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetFlags(g_pMainWork->guide, flags);
    }
}

void Yn_GuideMapClearFlags(int flags)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideClearFlags(g_pMainWork->guide, flags);
    }
}

void Yn_GuideMapSetLimit(float height)
{
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        rcbgGuideSetLimit(g_pMainWork->guide, height);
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
    RcbgScene *scene;
    int n;

    n = -1;
    if (g_pMainWork != 0 && g_pMainWork->guide != 0) {
        scene = RCBG_SCENE();
        if (scene != 0) {
            n = scene->curItem;
        }
    }
    return n;
}

void Yn_FpSetData(void *data) {
    Yn_PreBgSetData(data);
}
