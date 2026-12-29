/* tu_086 0x14f3e0-0x14f708: medium; unk_14F3E0 (config/tu_map.tsv) */
/* Script functions 4000 and 4003 to 400d of the Atel scripts: full-screen effects. They start a color flash, fades
 * from and to black or white, motion blur, and a filter that adds or subtracts a color, and they reset fade and
 * filter or wait until a fade is over; 4000 does nothing. The arguments come from the script stack; the work is done
 * by the screen filters in sg_filter.c. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/cd_hdd_install.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/chr_atel_ext.h"

/* Sg_Fade_Common takes direction and background as independent switches. */
enum { FADE_OUT, FADE_IN };
enum { FADE_BLACK, FADE_WHITE };

void func_0014F3E0(void) {
}

int Native_4000_Empty(void)
{
    return 0;
}

int Native_4003_Flash(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int blue = AtelPopStackInteger(a, ctx);
    int green = AtelPopStackInteger(a, ctx);
    int red = AtelPopStackInteger(a, ctx);
    int frames = AtelPopStackInteger(a, ctx);

    Sg_Flash(frames, red, green, blue);
    return 0;
}

int Native_4004_FadeIn(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int frames = AtelPopStackInteger(a, ctx);

    Sg_Fade_Common(frames, FADE_IN, FADE_BLACK);
    return 0;
}

int Native_4005_FadeOut(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int frames = AtelPopStackInteger(a, ctx);

    Sg_Fade_Common(frames, FADE_OUT, FADE_BLACK);
    return 0;
}

int Native_4006_FadeInWhite(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int frames = AtelPopStackInteger(a, ctx);

    Sg_Fade_Common(frames, FADE_IN, FADE_WHITE);
    return 0;
}

int Native_4007_FadeOutWhite(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int frames = AtelPopStackInteger(a, ctx);

    Sg_Fade_Common(frames, FADE_OUT, FADE_WHITE);
    return 0;
}

int Native_400a_MotionBlur(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int alpha = AtelPopStackInteger(a, ctx);

    Sg_Blur(alpha);
    return 0;
}

int Native_400b_FadeReset(void)
{
    Sg_FadeReset();
    return 0;
}

int Native_4008_FilterAdd(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int alpha = AtelPopStackInteger(a, ctx);
    int blue = AtelPopStackInteger(a, ctx);
    int green = AtelPopStackInteger(a, ctx);
    int red = AtelPopStackInteger(a, ctx);

    Sg_FilterAdd(red, green, blue, alpha);
    return 0;
}

int Native_4009_FilterSub(Actor *a, AtelOpState *op, ScriptCtx *ctx)
{
    int alpha = AtelPopStackInteger(a, ctx);
    int blue = AtelPopStackInteger(a, ctx);
    int green = AtelPopStackInteger(a, ctx);
    int red = AtelPopStackInteger(a, ctx);

    Sg_FilterSub(red, green, blue, alpha);
    return 0;
}

int Native_400c_FilterReset(void) {
    Sg_FilterReset();
    return 0;
}

/* Wait for the current fade without starting a new one. */
void Native_400d_FadeWait(void) {
}

int Native_400d_FadeWait_Poll(void)
{
    return Sg_FadeGetCounter() == 0;
}

#ifndef FFX_PARTIAL_EE
#include "native_table.h"

extern AtelIntHandler Native_4001_SetSuimen, Native_4011_LightSetDir, Native_4012_LightSetColor, Native_4013_LightSet;
extern AtelIntHandler Native_401b_AccSetDrawMap, Native_401c_AccEnableBG;
extern int Native_401d_MenuOpen(Actor *, void *, ScriptCtx *);
extern int Native_401d_MenuOpen_Result(void), Native_401f_CacheClear(void), Native_4020_CacheClearFast(void);
extern int Native_4024_PLightDispose(void), Native_4031_GetCameraFollow(void), Native_4038_MemDump(void);
extern AtelIntHandler Native_4025_PLightDefine, Native_4026_PLightSetPos, Native_402c_PLightSetRadius;
extern AtelIntHandler Native_4032_PLightSetAttenuation, Native_4036_GlobalSetWind, Native_403a_AccSetDrawChr;
extern AtelFloatHandler Native_4034_SetMapAlphaFast;
extern float Native_4035_GetMapAlphaDropped(void);
extern AtelIntHandler Native_403c_SetWaterLimit, Native_403d_SgMemSetFast;
extern int Native_403f_CameraGetYaw(void), Native_4041_Empty(void), Native_4042_Empty(void);
extern AtelIntHandler Native_4045_PlayerSetDiving, Native_4046_SetShadowSemi;

AtelOperation g_AtelNativeTableId4[71] PAL_DATA("atel4") = {
    ATEL_INT(Native_4000_Empty),
    ATEL_INT(Native_4001_SetSuimen),
    { 0 }, /* 4002 */
    ATEL_INT(Native_4003_Flash),
    ATEL_INT(Native_4004_FadeIn),
    ATEL_INT(Native_4005_FadeOut),
    ATEL_INT(Native_4006_FadeInWhite),
    ATEL_INT(Native_4007_FadeOutWhite),
    ATEL_INT(Native_4008_FilterAdd),
    ATEL_INT(Native_4009_FilterSub),
    ATEL_INT(Native_400a_MotionBlur),
    ATEL_INT(Native_400b_FadeReset),
    ATEL_INT(Native_400c_FilterReset),
    ATEL_WAIT(Native_400d_FadeWait),
    ATEL_INT(Native_400e_EnableCalcMap),
    ATEL_INT(Native_400f_EnableDrawMap),
    ATEL_INT(Native_4010_DropArgs),
    ATEL_INT(Native_4011_LightSetDir),
    ATEL_INT(Native_4012_LightSetColor),
    ATEL_INT(Native_4013_LightSet),
    ATEL_INT(Native_4014_EnFocus),
    ATEL_INT(Native_4015_SetFocus),
    ATEL_INT(Native_4016_PlayerSetSpeed),
    ATEL_INT(Native_4017_IdSetMapTable),
    ATEL_INT(Native_4018_IdGetMapTable),
    ATEL_INT(Native_4019_AccRequestCurrent),
    ATEL_INT(Native_401a_AccSetAlpha),
    ATEL_INT(Native_401b_AccSetDrawMap),
    ATEL_INT(Native_401c_AccEnableBG),
    ATEL_WAIT_RESULT(Native_401d_MenuOpen),
    ATEL_INT(Native_401e_SgTest),
    ATEL_INT(Native_401f_CacheClear),
    ATEL_INT(Native_4020_CacheClearFast),
    ATEL_INT(Native_4021_CacheDisposeChr),
    ATEL_INT(Native_4022_SetKeepFps),
    ATEL_INT(Native_4023_PLightAllocate),
    ATEL_INT(Native_4024_PLightDispose),
    ATEL_INT(Native_4025_PLightDefine),
    ATEL_INT(Native_4026_PLightSetPos),
    ATEL_INT(Native_4027_PLightGetPos),
    ATEL_INT(Native_4028_PLightSetColor),
    ATEL_INT(Native_4029_PLightGetColor),
    ATEL_INT(Native_402a_PLightSetEnable),
    ATEL_INT(Native_402b_PLightGetEnable),
    ATEL_INT(Native_402c_PLightSetRadius),
    ATEL_FLOAT(Native_402d_PLightGetRadius),
    ATEL_INT(Native_402e_PLightSetLight),
    ATEL_INT(Native_402f_PLightGetLight),
    ATEL_INT(Native_4030_SetCameraFollow),
    ATEL_INT(Native_4031_GetCameraFollow),
    ATEL_INT(Native_4032_PLightSetAttenuation),
    ATEL_FLOAT(Native_4033_PLightGetAttenuation),
    ATEL_FLOAT(Native_4034_SetMapAlphaFast),
    ATEL_FLOAT(Native_4035_GetMapAlphaDropped),
    ATEL_INT(Native_4036_GlobalSetWind),
    ATEL_INT(Native_4037_GlobalGetWind),
    ATEL_INT(Native_4038_MemDump),
    ATEL_FLOAT(Native_4039_AccSetClear),
    ATEL_INT(Native_403a_AccSetDrawChr),
    ATEL_INT(Native_403b_FootSetMaterial),
    ATEL_INT(Native_403c_SetWaterLimit),
    ATEL_INT(Native_403d_SgMemSetFast),
    ATEL_INT(Native_403e_PlayerSetDirFix),
    ATEL_INT(Native_403f_CameraGetYaw),
    ATEL_INT(Native_4040_SetControlAngle),
    ATEL_INT(Native_4041_Empty),
    ATEL_INT(Native_4042_Empty),
    ATEL_INT(Native_4043_SetShadowDir),
    ATEL_INT(Native_4044_DropThree),
    ATEL_INT(Native_4045_PlayerSetDiving),
    ATEL_INT(Native_4046_SetShadowSemi),
};
#endif
