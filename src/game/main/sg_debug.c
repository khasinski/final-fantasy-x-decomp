/* tu_037 0x11fc58-0x1201b0: low; ~Sg (config/tu_map.tsv) */
/* Three groups of helpers. The first sets the display registers of the GS so that both read circuits show the same
 * picture, one line apart and blended; the main loop calls it at each buffer swap. The second converts Shift-JIS text
 * to EUC. The third is debug output: printing, and assert messages with file, line and the names of the calling
 * functions. */
#include "common.h"
#include "vu0.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/atel_actor_table.h"
#include "ffx/chr_motion_names.h"
#include "ffx/globals.h"

void Sg_SetDispTkAnti(SgDispEnv *env)
{
    u64 display = env->display;
    u64 pmode = env->pmode;

    if (g_SgTkAntiEnable != 0) {
        pmode |= (g_SgTkAntiB << 8) | 0x21;
        *(volatile u64 *)0x12000000 = pmode; /* volatile: GS PMODE (HW MMIO) */
        *(volatile u64 *)0x12000070 = env->dispfb.value; /* volatile: GS DISPFB1 (HW MMIO) */
        *(volatile u64 *)0x12000090 = env->dispfb.value; /* volatile: GS DISPFB2 (HW MMIO) */
        *(volatile u64 *)0x120000A0 = display; /* volatile: GS DISPLAY2 (HW MMIO) */
        display -= (g_SgTkAntiY << 12) | g_SgTkAntiX;
        *(volatile u64 *)0x12000080 = display; /* volatile: GS DISPLAY1 (HW MMIO) */
    }
}

void Sg_ToggleEnableTkAnti(void)
{
    g_SgTkAntiEnable = ((u8)g_SgTkAntiEnable + 1) & 1;
}

s8 Sg_SetTkAntiEnable(s32 v)
{
    s8 old = g_SgTkAntiEnable;

    g_SgTkAntiEnable = v & 1;
    return old;
}

void Sg_SetTkAntiXYB(int a, int b, int c)
{
    g_SgTkAntiX = a;
    g_SgTkAntiY = b;
    g_SgTkAntiB = c;
}

void Sg_GetTkAntiXYB(int *a, int *b, int *c)
{
    if (a != 0) {
        *a = g_SgTkAntiX;
    }
    if (b != 0) {
        *b = g_SgTkAntiY;
    }
    if (c != 0) {
        *c = g_SgTkAntiB;
    }
}

u16 Sg_SjisToJis(u16 c)
{
    int hi = c >> 8;
    int lo = c & 0xFF;

    if (hi < 0xF0 && (g_SgSjisCharClass[hi] & 4) && (g_SgSjisCharClass[lo] & 8)) {
        if (hi >= 0xE0) {
            hi -= 0x40;
        }
        hi -= 0x70;
        hi <<= 1;
        if (lo < 0x9F) {
            lo -= 0x1F;
            hi--;
            if (lo >= 0x61) {
                lo--;
            }
        } else {
            lo -= 0x7E;
        }
        return (hi << 8) | lo;
    }
    return 0;
}

void Sg_SjisToEucStr(const char *src, char *dst)
{
    u8 *d = (u8 *)dst;
    u8 *s = (u8 *)src;

    while (*s != 0) {
        u8 b = *s;
        u8 f = g_SgSjisCharClass[b];

        if (!(f & 3)) {
            if (!(f & 4) || !(g_SgSjisCharClass[s[1]] & 8)) {
                *d = b;
                s++;
            } else {
                u16 c = s[1] | (b << 8);
                s += 2;
                c = Sg_SjisToJis(c) + 0x8080;
                *d++ = c >> 8;
                *d = c;
            }
        } else {
            *d = 0x20;
        }
        d++;
    }
    *d = 0;
}

void Sg_SjisToEucStr_thunk(const char *src, char *dst)
{
    Sg_SjisToEucStr(src, dst);
}

#ifdef FFX_TARGET_OPM
extern char g_SgAssertEmptyStr[];
#else
#define g_SgAssertEmptyStr g_SgEmptyStr
#endif
extern char g_SgAssertConsoleFmt[];
extern char g_SgAssertDetailFmt[];
extern char g_SgAssertTitleFmt[];
extern void *g_SgAssertCurFunc;
char *Sg_GetFuncName(uptr a);

void Sg_Assert(int flag, const char *msg, const char *file, int line, char *expr, int pc)
{
    char buf1[0x400];
    char buf2[0x400];
    u32 ra;
    char *s_pc;
    const char *s_cur;
    char *s_ra;

    MIPS_STORE_RA_T7(&ra);
    s_pc = Sg_GetFuncName(pc);
    if (g_SgAssertCurFunc != 0) {
        s_cur = Sg_GetFuncName((uptr)g_SgAssertCurFunc);
    } else {
        s_cur = g_SgAssertEmptyStr;
    }
    s_ra = Sg_GetFuncName(ra);
    sprintf(buf1, g_SgAssertConsoleFmt, s_ra, msg, file, line, s_pc, pc, s_cur, g_SgAssertCurFunc, expr != 0 ? expr : g_SgAssertEmptyStr);
    Sg_SjisToEucStr_thunk(buf1, buf2);
#ifdef FFX_TARGET_OPM
    DebugPrintf(buf2);
#endif
    if (flag != 0) {
        Ch_FunctionHistoryDump();
        Sg_MemDump(0);
#ifdef FFX_TARGET_OPM
        DebugPrintf(buf2);
#endif
        sprintf(buf1, g_SgAssertDetailFmt, file, line, s_pc, pc, s_cur, g_SgAssertCurFunc, expr != 0 ? expr : g_SgAssertEmptyStr);
        Sg_SjisToEucStr_thunk(buf1, buf2);
        sprintf(buf1, g_SgAssertTitleFmt, s_ra, msg);
        yiAssert(flag == 2, buf1, buf2);
    }
}

void Sg_AssertMsg(int a, const char *b, const char *c, int d, char *fmt, int f, ...)
{
    char buf[0x400];
    va_list ap;

#if defined(_R5900) || defined(__R5900__)
    ap = (char *)__builtin_next_arg(f) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
#else
    va_start(ap, f);
#endif
    vsprintf(buf, fmt, ap);
    va_end(ap);
    Sg_Assert(a, b, c, d, buf, f);
}

void DebugPrintf(char *fmt, ...)
{
    char buf[0x400];
    va_list ap;

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    printf(buf);
}

void DebugPrintfEuc(char *fmt, ...)
{
    char buf[0x400];
    char out[0x400];
    va_list ap;

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    Sg_SjisToEucStr(buf, out);
    printf(out);
}

#ifndef FFX_PARTIAL_EE
/* Sg_SjisToJis and Sg_SjisToEucStr test bit 2 for a lead byte and bit 3
 * for a trail byte. A code can belong to both classes. */
u8 g_SgSjisCharClass[256] PAL_DATA("sg_sjis_classes") = {
    [0x40] = 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    [0x50] = 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    [0x60] = 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    [0x70] = 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 0,
    [0x80] = 8, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    [0x90] = 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    [0xa0] = 8, 10, 10, 10, 10, 10, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    [0xb0] = 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    [0xc0] = 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    [0xd0] = 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9,
    [0xe0] = 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    [0xf0] = 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12
};
#endif
