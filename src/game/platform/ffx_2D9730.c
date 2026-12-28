/* tu_347 0x2d9730-0x2dba00: low; libgraph (config/tu_map.tsv) */
/* Global settings of the program: debug mode, language, video mode and the Asia flag, each with get and set
 * functions, the PC flag, which can only be read here, and a fixed default event mode. Debug mode can be changed only
 * while the PC flag is set. Setting the video mode also sets the cycle mode of the sound driver, and Sg_MainInit
 * picks the display mode from it. The atel, battle, movie, sound and tk modules read these settings. */
#include "common.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/op_sif_ext.h"
#include "ffx/platform_cd.h"
#include "ffx/platform_libc_ext.h"

int TkIsDebug(void)
{
    int ret = 0;

    if (g_FFXPcFlag != 0) {
        ret = ffx_debugmode != 0;
    }
    return ret;
}

s8 FFXIsPC(void)
{
    return g_FFXPcFlag;
}

s8 FFXIsDebug(void)
{
    return ffx_debugmode;
}

void FFXSetDebug(int on)
{
    if (g_FFXPcFlag != 0) {
        if (on) {
            on = 1;
        }
        ffx_debugmode = on;
    }
}

#ifdef FFX_TARGET_JP
/* No callers were found for this zero-returning stub in the JP executable. */
int func_002CC1D0(void)
{
    return 0;
}
#else
void TkSetLang(int v)
{
    g_TkLang = v;
}

s8 TkGetLang(void)
{
    return g_TkLang;
}

void FFXSetLang(int v)
{
    TkSetLang(v);
}

int FFXGetLang(void)
{
    return TkGetLang();
}


void FFXSetVideoMode(int a)
{
    if ((u32)a >= 2) {
        a = 0;
    }
    g_FFXVideoMode = a;
    switch (a) {
    case 0:
        SndSetCycleMode(0);
        break;
    case 1:
        SndSetCycleMode(1);
        break;
    }
    printf(g_FfxVideoModeFmt, (s8)g_FFXVideoMode);
}

int FFXGetVideoMode(void)
{
    return (s8)g_FFXVideoMode;
}

/* The US builds and both demos predate these two accessors. */
#ifndef FFX_NO_ASIA_MODE
u8 FFXGetAsiaMode(void)
{
    return g_FFXAsiaMode;
}

void FFXSetAsiaMode(int v)
{
    g_FFXAsiaMode = v;
}
#endif
#endif

int FFXGetDefaultEventMode(void)
{
    return 1;
}

#ifndef FFX_PARTIAL_EE
/* TkGetLang and FFXGetVideoMode read these bytes independently. */
volatile u8 g_TkLang PAL_DATA("tk_language") = 6;
volatile u8 g_FFXVideoMode PAL_DATA("ffx_video_mode") = 1;
#endif
