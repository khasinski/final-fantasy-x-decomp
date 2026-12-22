/* tu_084 0x14d610-0x14d940: low; ~Atel (config/tu_map.tsv) */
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
            p = D_0030BAD8;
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
        func_002F072C((char *)dst, (char *)src);
    }
}

void Atel_NameFromLang1(u8 *src, u8 *dst)
{
    u8 c;
    u16 code;

    if (FFXGetLang() == 0) {
        do {
            c = *src++;
            code = D_0030BBB0[c];
            if (code >= 0x100) {
                *dst++ = code >> 8;
            }
            *dst++ = code;
        } while (c != 0);
    } else {
        func_002F072C((char *)dst, (char *)src);
    }
}

void func_0014D7A8(int a, int b) {
}

void AtelPs2DebugString(const char *a)
{
    func_0014D7A8((int)a, 0);
}

void AtelPs2DebugString2(char *a)
{
    func_0014D7A8((int)a, 0x12);
}

s32 AtelGetExpandFTCAdrs(void)
{
    return D_0058F934;
}

void AtelRegistExpandFTCAdrs(s32 v)
{
    D_0058F934 = v;
}

float AtelGetHalfTurnAngle(void)
{
    return D_0058F938;
}

void AtelSetHalfTurnAngle(float v)
{
    D_0058F938 = v;
}

void Atel_JumpToEntrance(int a)
{
    D_0058F930 = 1;
    D_0058F931 = a;
    D_0058F932 = -1;
    TkSetEventJumpMapNo(TkGetNowEventJumpMapNo(), a);
}

void AtelRecoverPreBgPage(void)
{
    if (D_0058F931 >= 0) {
        yiSetPreBgPage(D_0058F931);
    }
    if (D_0058F932 >= 0) {
        yiSetIDPage(D_0058F932);
    }
}

void AtelSetMapIdPage(int v)
{
    D_0058F930 = 2;
    D_0058F932 = v;
}

void AtelClearPreBgPage(void)
{
    D_0058F930 = 0;
    D_0058F931 = -1;
    D_0058F932 = -1;
}

void AtelApplyPendingPage(void)
{
    switch (D_0058F930) {
    case 1:
        if (D_0058F931 >= 0) {
            yiSetPreBgPage(D_0058F931);
        }
        break;
    case 2:
        if (D_0058F932 >= 0) {
            yiSetIDPage(D_0058F932);
        }
        break;
    }
    D_0058F930 = 0;
}
