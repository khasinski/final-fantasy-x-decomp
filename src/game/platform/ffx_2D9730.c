/* tu_347 0x2d9730-0x2dba00: low; libgraph (config/tu_map.tsv) */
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

u8 FFXGetAsiaMode(void)
{
    return g_FFXAsiaMode;
}

void FFXSetAsiaMode(int v)
{
    g_FFXAsiaMode = v;
}

int FFXGetDefaultEventMode(void)
{
    return 1;
}
