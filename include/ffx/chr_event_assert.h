#ifndef FFX_CHR_EVENT_ASSERT_H
#define FFX_CHR_EVENT_ASSERT_H

/* The OPM script handlers report an unbound character before returning. */
#ifdef FFX_TARGET_OPM
#include "vu0.h"

extern char g_ChrEventHandleExpr[], g_ChrEventSource[], g_ChrEventNotBound[];
extern char g_ChrEventBindExpr[];
extern char g_ChrEventAngleExpr[], g_ChrEventCommonSource[], g_ChrEventAngleFmt[];

void Sg_Assert(int flag, const char *expr, const char *file, int line, char *message, int pc);
void Sg_AssertMsg(int flag, const char *expr, const char *file, int line, char *fmt, int pc, ...);

#define CHR_EVENT_ASSERT(chr, line) { \
    if (!(chr)) { \
        int ra; \
        MIPS_STORE_RA_T7(&ra); \
        Sg_Assert(0, g_ChrEventHandleExpr, g_ChrEventSource, line, g_ChrEventNotBound, ra); \
    } \
}

#define CHR_EVENT_ASSERT_BIND(chr, line) { \
    if (!(chr)) { \
        int ra; \
        MIPS_STORE_RA_T7(&ra); \
        Sg_AssertMsg(1, g_ChrEventBindExpr, g_ChrEventSource, line, 0, ra); \
    } \
}

#define CHR_EVENT_ANGLE(angle) if (!((angle) < 62.83184f && (angle) > -62.83184f)) { \
    int ra; \
    MIPS_STORE_RA_T7(&ra); \
    Sg_AssertMsg(2, g_ChrEventAngleExpr, g_ChrEventCommonSource, 119, g_ChrEventAngleFmt, ra, angle); \
} else
#else
#define CHR_EVENT_ASSERT(chr, line) ((void)0)
#define CHR_EVENT_ASSERT_BIND(chr, line) ((void)0)
#define CHR_EVENT_ANGLE(angle)
#endif

#endif
