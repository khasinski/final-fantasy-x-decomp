#ifndef CH_FUNC_CHECK_H
#define CH_FUNC_CHECK_H

/* The magazine demo records the caller of every checked ch_func accessor.
 * These strings are local to ch_func.c, distinct from the copies in chr.c. */
#ifdef FFX_TARGET_OPM
#include "vu0.h"

extern int g_ChrDisposeCaller;
#define CH_CHECK_STRINGS(unit) \
    extern char unit##Source[], unit##HandleExpr[], unit##Invalid[], unit##ModelsExpr[]
CH_CHECK_STRINGS(g_ChFunc);
CH_CHECK_STRINGS(g_ChCalc);
extern char g_ChCalcAngleExpr[], g_ChCalcCommonSource[], g_ChCalcAngleFmt[];
#define CH_RETURN_IF_INVALID_ANGLE(angle) if (!((angle) < 62.83184f && (angle) > -62.83184f)) { \
    int caller; \
    MIPS_STORE_RA_T7(&caller); \
    Sg_AssertMsg(2, g_ChCalcAngleExpr, g_ChCalcCommonSource, 119, g_ChCalcAngleFmt, caller, angle); \
    return angle; \
}
CH_CHECK_STRINGS(g_ChDraw);
CH_CHECK_STRINGS(g_ChTexture);
void Sg_AssertMsg(int flag, const char *expr, const char *file, int line, char *fmt, int pc, ...);
void Ch_FunctionHistoryPush(s32 *chr);

#define CH_ASSERT(unit, test, expr, line, msg) { \
    if (!(test)) { \
        int caller; \
        MIPS_STORE_RA_T7(&caller); \
        Sg_AssertMsg(1, expr, unit##Source, line, msg, caller); \
    } \
}

#if VU0_ASM
#define CH_FUNC_CALLER() { \
    /* DEBT(REG): keep the caller address store in the branch delay slot. */ \
    register int *pc __asm__("$15"); \
    register int ra __asm__("$31"); \
    register int *dest __asm__("$2") = &g_ChrDisposeCaller; \
    __asm__ volatile("" : "+r"(dest)); \
    pc = dest; \
    __asm__("" : "+r"(pc), "=r"(ra)); \
    *pc = ra; \
}
#else
#define CH_FUNC_CALLER() MIPS_STORE_RA_T7(&g_ChrDisposeCaller)
#endif

/* With a local buffer, the stack address calculation takes the branch delay slot. */
#define CH_CHECK(unit, ch, line) CH_CHECK_WITH(unit, ch, line, CH_FUNC_CALLER())
#define CH_CHECK_LOCAL(unit, ch, line) CH_CHECK_WITH(unit, ch, line, MIPS_STORE_RA_T7(&g_ChrDisposeCaller))
#define CH_CHECK_WITH(unit, ch, line, store) { \
    store; \
    CH_ASSERT(unit, ch, unit##HandleExpr, line, unit##Invalid); \
    Ch_FunctionHistoryPush((s32 *)(ch)); \
    CH_ASSERT(unit, ((Chr *)(ch))->hdr->modelCount, unit##ModelsExpr, line, 0); \
}
#else
#define CH_RETURN_IF_INVALID_ANGLE(angle) ((void)0)
#define CH_CHECK(unit, ch, line) ((void)0)
#define CH_CHECK_LOCAL(unit, ch, line) ((void)0)
#endif

#define CH_FUNC_CHECK(ch, line) CH_CHECK(g_ChFunc, ch, line)
#define CH_FUNC_ASSERT(test, expr, line, msg) CH_ASSERT(g_ChFunc, test, expr, line, msg)
#endif
