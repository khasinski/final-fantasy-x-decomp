/* tu_084 0x14d610-0x14d940: low; ~Atel (config/tu_map.tsv) */
/* Small helpers of the Atel event system. One group converts names between two text codes when the game language is 0
 * and otherwise only copies them; the name entry menu and the character names use it. Another stores which background
 * page or map id page a script asked for; the event frame applies it, and it is set again after a battle. The rest
 * are an empty debug print and two stored values. */
#include "common.h"
#include "ffx/atel_rumble.h"
#include "ffx/atel_movie.h"
#include "ffx/chr_atel_ext.h"
#include "ffx/cd_hdd_install.h"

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

void AtelPs2DebugStringStub(const char *text, int b) {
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
            yiSetPreBgPage(g_AtelPreBgPage);
        }
        break;
    case 2:
        if (g_AtelIdPage >= 0) {
            yiSetIDPage(g_AtelIdPage);
        }
        break;
    }
    g_AtelPageState = 0;
}
