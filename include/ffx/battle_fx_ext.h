#ifndef FFX_G2_H
#define FFX_G2_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* Declarations for Gemini batch slice 2 (#44..#61). */

static inline RcbgPre *G2_GetCore(void) {
    return g_pMainWork != 0 ? g_pMainWork->core : 0;
}

static inline RcbgScene *G2_GetPool(void) {
    RcbgPre *c;
    RcbgScene *p;

    if (g_pMainWork != 0) {
        if (g_pMainWork->core) {
            c = g_pMainWork->core;
            p = c ? c->pool : (RcbgScene *)c;
        } else {
            c = g_pMainWork->core;
            p = c ? c->pool : (RcbgScene *)c;
        }
    } else {
        p = 0;
    }
    return p;
}

void rcbgDelObjects(int id);

typedef struct G2Sub90 {
    u32 flags;
    s16 h4;
    s16 h6;
    s32 n;
    s16 hC, hE, h10, h12;
} G2Sub90;

int MsScreenMoveCheck(u32 idx, int b);
int MsBattleStartReady(void);
#ifndef FFX_R3_H
int MsBattleLabelExe(int a, int b, int c);
#endif

int MsGetChrEventFlag(int a, int b);
int MsGetChrCommandFlag(int id, int n);
int MsSetSaveCommandUse(int id, int cmd, int on);
int MsEffectFileNumber(int a, int b);
int MsEffectMotionLevel(int arg);
void MsEffectForceFree(int a);
int MsImportantGet(int i);
#ifndef FFX_U2_H
int MsSystemMessageOpen(int a);
#endif

#endif
