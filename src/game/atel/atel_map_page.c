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

#ifndef FFX_PARTIAL_EE
/* Atel_NameToLang1 reads a start code, a count, and that many replacement
 * codes. The last range covers both alphabets. The loop reads both words
 * of the zero terminator. */
u16 g_AtelNameConvTableWide[] PAL_DATA("atel_names_wide") = {
    0x30, 12, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b,
    0x3e, 1, 0xe9,
    0x3f, 2, 0x3f, 0x40,
    0x42, 9, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a,
    0x4b, 1, 0x4b,
    0x4c, 1, 0x6a,
    0x4d, 1, 0x4d,
    0x4e, 1, 0x6c,
    0x59, 1, 0x3c,
    0x4f, 1, 0x4f,
    0x2c30, 52,
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c,
    0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
    0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c,
    0x7d, 0x7e, 0x7f, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
    0, 0
};

/* Atel_NameFromLang1 indexes the inverse mapping by byte. An unmapped
 * nonzero code falls back to 0x44. */
#define NAME_FALLBACK_8 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44
u16 g_AtelNameConvTable[256] PAL_DATA("atel_names_inverse") = {
    [0x00] = 0, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, NAME_FALLBACK_8,
    [0x10] = NAME_FALLBACK_8, NAME_FALLBACK_8,
    [0x20] = NAME_FALLBACK_8, NAME_FALLBACK_8,
    [0x30] = 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
             0x38, 0x39, 0x3a, 0x3b, 0x59, 0x44, 0x44, 0x3f,
    [0x40] = 0x40, 0x44, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
             0x48, 0x49, 0x4a, 0x4b, 0x44, 0x4d, 0x44, 0x4f,
    [0x50] = 0x2c30, 0x2c31, 0x2c32, 0x2c33, 0x2c34, 0x2c35, 0x2c36, 0x2c37,
             0x2c38, 0x2c39, 0x2c3a, 0x2c3b, 0x2c3c, 0x2c3d, 0x2c3e, 0x2c3f,
    [0x60] = 0x2c40, 0x2c41, 0x2c42, 0x2c43, 0x2c44, 0x2c45, 0x2c46, 0x2c47,
             0x2c48, 0x2c49, 0x4c, 0x44, 0x4e, 0x44, 0x44, 0x44,
    [0x70] = 0x2c4a, 0x2c4b, 0x2c4c, 0x2c4d, 0x2c4e, 0x2c4f, 0x2c50, 0x2c51,
             0x2c52, 0x2c53, 0x2c54, 0x2c55, 0x2c56, 0x2c57, 0x2c58, 0x2c59,
    [0x80] = 0x2c5a, 0x2c5b, 0x2c5c, 0x2c5d, 0x2c5e, 0x2c5f, 0x2c60, 0x2c61,
             0x2c62, 0x2c63, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
    [0x90] = NAME_FALLBACK_8, NAME_FALLBACK_8,
    [0xa0] = NAME_FALLBACK_8, NAME_FALLBACK_8,
    [0xb0] = NAME_FALLBACK_8, NAME_FALLBACK_8,
    [0xc0] = NAME_FALLBACK_8, NAME_FALLBACK_8,
    [0xd0] = NAME_FALLBACK_8, NAME_FALLBACK_8,
    [0xe0] = NAME_FALLBACK_8, 0x44, 0x3e, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44,
    [0xf0] = NAME_FALLBACK_8, NAME_FALLBACK_8
};
#undef NAME_FALLBACK_8
#endif
