/* tu_087 0x14f708-0x150200: medium; ~Sg (config/tu_map.tsv) */
/* Script functions 400e to 402d of the event scripts, native table 4. They switch the drawing of map and characters,
 * set the scene lights and the point lights, control the focus filter, the player speed, the map table of surface
 * ids, the accumulation effect and the character cache, and open a menu. The arguments come from the script stack;
 * the work is done by the Sg functions of the graphics code. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

int Native_400e_EnableCalcMap(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_EnableDrawMap(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_400f_EnableDrawMap(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_EnableDrawChr(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_4010_DropArgs(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    AtelPopStackFloat(a, ctx);
    AtelPopStackFloat(a, ctx);
    AtelPopStackInteger(a, ctx);
    return 0;
}

int Native_4011_LightSetDir(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    float r2;
    float r3;
    int r4;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelPopStackFloat(a, ctx);
    r3 = AtelPopStackFloat(a, ctx);
    r4 = AtelPopStackInteger(a, ctx);
    Sg_LightSetDirXYZ(r4, r3, r2, r1);
    return 0;
}

int Native_4012_LightSetColor(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    float r2;
    float r3;
    int r4;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelPopStackFloat(a, ctx);
    r3 = AtelPopStackFloat(a, ctx);
    r4 = AtelPopStackInteger(a, ctx);
    Sg_LightSetColorRGB(r4, r3, r2, r1);
    return 0;
}

int Native_4013_LightSet(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;
    int v3;
    int v4;
    int v5;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    v3 = AtelPopStackInteger(a, ctx);
    v4 = AtelPopStackInteger(a, ctx);
    v5 = AtelPopStackInteger(a, ctx);
    Light_Set(AtelPopStackInteger(a, ctx), v5, v4, v3, v2, v1);
    return 0;
}

int Native_4014_EnFocus(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Sg_EnFocus(AtelPopStackInteger(a, ctx));
}

int Native_4015_SetFocus(Actor *a, void *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    return Sg_SetFocus(AtelPopStackInteger(a, ctx), v1);
}

int Native_4016_PlayerSetSpeed(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float v1;

    v1 = AtelPopStackFloat(a, ctx);
    Sg_PlayerSetSpeed(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_4017_IdSetMapTable(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    Sg_IdSetMapTable(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_4018_IdGetMapTable(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Sg_IdGetMapTable(AtelPopStackInteger(a, ctx));
}

int Native_4019_AccRequestCurrent(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_AccRequestCurrent(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_401a_AccSetAlpha(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    Sg_AccSetAlpha(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_401b_AccSetDrawMap(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_AccSetDrawMap(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_401c_AccEnableBG(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_AccSetDrawChr(AtelPopStackInteger(a, ctx));
    return 0;
}

#ifdef FFX_TARGET_OPM
extern s32 g_SgFrameCount;
extern char g_SgMenuInitFmt[], g_SgMenuExecFmt[], g_SgMenuResultFmt[], g_SgPLightDefineFmt[];
#endif

int Native_401d_MenuOpen(Actor *a, void *op, ScriptCtx *ctx)
{
    int menu = AtelPopStackInteger(a, ctx);

#ifdef FFX_TARGET_OPM
    DebugPrintf(g_SgMenuInitFmt, g_SgFrameCount);
#endif
    Sg_MenuSetReserve(menu);
    g_AtelMenuOpenPollCount = 1;
    return 1;
}

int Native_401d_MenuOpen_Poll(void)
{
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_SgMenuExecFmt, g_SgFrameCount);
#endif
    return --g_AtelMenuOpenPollCount == -1;
}

int Native_401d_MenuOpen_Result(void) {
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_SgMenuResultFmt, g_SgFrameCount, Sg_MenuGetResult());
#endif
    return Sg_MenuGetResult();
}

int Native_401e_SgTest(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Sg_Test(AtelPopStackInteger(a, ctx));
}

int Native_401f_CacheClear(void) {
    Sg_CacheClear();
    return 0;
}

int Native_4020_CacheClearFast(void) {
    Sg_CacheClearFast();
    return 0;
}

int Native_4021_CacheDisposeChr(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Sg_CacheDisposeChr(AtelPopStackInteger(a, ctx));
}

int Native_4022_SetKeepFps(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Sg_SetKeepFps(AtelPopStackInteger(a, ctx));
}

int Native_4023_PLightAllocate(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    Sg_PLightAllocate(AtelPopStackInteger(a, ctx));
    return 0;
}

int Native_4024_PLightDispose(void) {
    Sg_PLightDispose();
    return 0;
}

int Native_4025_PLightDefine(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;
    int v3;
    int v4;
    float f1;
    float f2;
    float f3;
    float f4;
    int idx;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    v3 = AtelPopStackInteger(a, ctx);
    v4 = AtelPopStackInteger(a, ctx);
    f1 = AtelPopStackFloat(a, ctx);
    f2 = AtelPopStackFloat(a, ctx);
    f3 = AtelPopStackFloat(a, ctx);
    f4 = AtelPopStackFloat(a, ctx);
    idx = AtelPopStackInteger(a, ctx);
#ifdef FFX_TARGET_OPM
    DebugPrintf(g_SgPLightDefineFmt, idx, f4, f3, f2, f1, v4, v3, v2, v1);
#endif
    Sg_PLightDefine(idx, f4, f3, f2, f1, v4, v3, v2, v1);
    return 0;
}

int Native_4026_PLightSetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    float r2;
    float r3;
    int r4;
    int r5;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelPopStackFloat(a, ctx);
    r3 = AtelPopStackFloat(a, ctx);
    r4 = AtelPopStackInteger(a, ctx);
    r5 = AtelPopStackInteger(a, ctx);
    Sg_PLightSetPos(r5, r4, r3, r2, r1);
    return 0;
}

int Native_4027_PLightGetPos(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float *z;
    float *y;
    float *x;

    z = DISC_PTR(float, AtelPopStackInteger(a, ctx));
    y = DISC_PTR(float, AtelPopStackInteger(a, ctx));
    x = DISC_PTR(float, AtelPopStackInteger(a, ctx));
    Sg_PLightGetPos(AtelPopStackInteger(a, ctx), x, y, z);
    return 0;
}

int Native_4028_PLightSetColor(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;
    int v2;
    int v3;

    v1 = AtelPopStackInteger(a, ctx);
    v2 = AtelPopStackInteger(a, ctx);
    v3 = AtelPopStackInteger(a, ctx);
    Sg_PLightSetColor(AtelPopStackInteger(a, ctx), v3, v2, v1);
    return 0;
}

int Native_4029_PLightGetColor(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    s32 *blue;
    s32 *green;
    s32 *red;

    blue = DISC_PTR(s32, AtelPopStackInteger(a, ctx));
    green = DISC_PTR(s32, AtelPopStackInteger(a, ctx));
    red = DISC_PTR(s32, AtelPopStackInteger(a, ctx));
    Sg_PLightGetColor(AtelPopStackInteger(a, ctx), red, green, blue);
    return 0;
}

int Native_402a_PLightSetEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int v1;

    v1 = AtelPopStackInteger(a, ctx);
    Sg_PLightSetEnable(AtelPopStackInteger(a, ctx), v1);
    return 0;
}

int Native_402b_PLightGetEnable(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Sg_PLightGetEnable(AtelPopStackInteger(a, ctx));
}

int Native_402c_PLightSetRadius(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    float r1;
    int r2;

    r1 = AtelPopStackFloat(a, ctx);
    r2 = AtelPopStackInteger(a, ctx);
    Sg_PLightSetRadius(r2, r1);
    return 0;
}

float Native_402d_PLightGetRadius(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    return Sg_PLightGetRadius(AtelPopStackInteger(a, ctx));
}
