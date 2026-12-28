/* tu_084 0x14d610-0x14d940: low; ~Atel (config/tu_map.tsv) */
/* Small helpers of the Atel event system. One group converts names between two text codes when the game language is 0
 * and otherwise only copies them; the name entry menu and the character names use it. Another stores which background
 * page or map id page a script asked for; the event frame applies it, and it is set again after a battle. The rest
 * are a debug print and two stored values. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

#ifdef FFX_TARGET_SEP28
#include "ffx/model_work.h"
void MovieDebug_DrawString(s32 x, s32 y, u8 *str, sptr packet, s32 mode);
#define ATEL_TRACE(args...) printf(args)
extern const char g_AtelTraceChangeMapIdPage[];
extern const char g_AtelTraceApplyPreBgPage[];
extern const char g_AtelTraceApplyIDPage[];
#else
#define ATEL_TRACE(args...) ((void)0)
#endif

#ifndef FFX_TARGET_SEP28
void Atel_NameToLang1(u8 *src, u8 *dst)
{
    u16 c;
    u16 *p;
    u16 start;
    u16 count;
    u16 code;

    if (FFXGetLang() == 0) {
        do {
            c = *src++;
            if (c >= 6 && c < 0x30) {
                c <<= 8;
                c |= *src++;
            }
            p = g_AtelNameConvTableWide;
            start = *p;
            while (count = *++p, p++, start != 0) {
                if ((u32)c >= start && c < start + count) {
                    code = p[c - start];
                    if (code >= 0x100) {
                        *dst++ = code >> 8;
                    }
                    *dst++ = code;
                }
                p += count;
                start = *p;
            }
        } while (c != 0);
        *dst++ = 0;
    } else {
        strcpy((char *)dst, (char *)src);
    }
}

void Atel_NameFromLang1(u8 *src, u8 *dst)
{
    u8 c;
    u16 code;

    if (FFXGetLang() == 0) {
        do {
            c = *src++;
            code = g_AtelNameConvTable[c];
            if (code >= 0x100) {
                *dst++ = code >> 8;
            }
            *dst++ = code;
        } while (c != 0);
    } else {
        strcpy((char *)dst, (char *)src);
    }
}
#endif

void AtelPs2DebugStringStub(const char *text, int b) {
#ifdef FFX_TARGET_SEP28
    char line[24];
    int i;

    if (TODebugGetPadPrintFlag()) {
        sceGsSyncPath(0, 0);
        strncpy(line, text, 23);
        for (i = strlen(text); i < 23; i++) {
            line[i] = ' ';
        }
        line[23] = 0;
        MovieDebug_DrawString(48, 48 + b, (u8 *)line, (sptr)Sg_PacketGetPtr(), 1);
    }
#endif
}

void AtelPs2DebugString(const char *a)
{
    AtelPs2DebugStringStub(a, 0);
}

void AtelPs2DebugString2(char *a)
{
    AtelPs2DebugStringStub(a, 0x12);
}

sptr AtelGetExpandFTCAdrs(void)
{
    return g_AtelExpandFTCAdrs;
}

void AtelRegistExpandFTCAdrs(sptr v)
{
    g_AtelExpandFTCAdrs = v;
}

float AtelGetHalfTurnAngle(void)
{
    return g_AtelHalfTurnAngle;
}

void AtelSetHalfTurnAngle(float v)
{
    g_AtelHalfTurnAngle = v;
}

void Atel_JumpToEntrance(int a)
{
    g_AtelPageState = 1;
    g_AtelPreBgPage = a;
    g_AtelIdPage = -1;
    TkSetEventJumpMapNo(TkGetNowEventJumpMapNo(), a);
}

void AtelRecoverPreBgPage(void)
{
    if (g_AtelPreBgPage >= 0) {
        yiSetPreBgPage(g_AtelPreBgPage);
    }
    if (g_AtelIdPage >= 0) {
        yiSetIDPage(g_AtelIdPage);
    }
}

void AtelSetMapIdPage(int v)
{
    g_AtelPageState = 2;
    g_AtelIdPage = v;
    ATEL_TRACE(g_AtelTraceChangeMapIdPage, v);
}

void AtelClearPreBgPage(void)
{
    g_AtelPageState = 0;
    g_AtelPreBgPage = -1;
    g_AtelIdPage = -1;
}

void AtelApplyPendingPage(void)
{
    switch (g_AtelPageState) {
    case 1:
        if (g_AtelPreBgPage >= 0) {
            ATEL_TRACE(g_AtelTraceApplyPreBgPage, g_AtelPreBgPage);
            yiSetPreBgPage(g_AtelPreBgPage);
        }
        break;
    case 2:
        if (g_AtelIdPage >= 0) {
            ATEL_TRACE(g_AtelTraceApplyIDPage, g_AtelIdPage);
            yiSetIDPage(g_AtelIdPage);
        }
        break;
    }
    g_AtelPageState = 0;
}
