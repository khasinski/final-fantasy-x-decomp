/* tu_337 0x2d3d68-0x2d41a8: low; ~Tk (config/tu_map.tsv) */
/* Frame timing. VsyncHandler, the vertical blank interrupt handler, counts the blanks and wakes the three threads of
 * tk_thread.c; the first one reads the pads. TkSyncV waits until a given number of blanks has passed since its last
 * call, then resets the counter and sets the flags that let the sound updates run once more. Sg_MainLoop calls it
 * with 2 at the end of each frame. */
#include "common.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/platform_cd.h"
#include "ffx/sif_rpc.h"

s32 func_002D3D68(void) {
    return 12;
}

s32 func_002D3D70(void) {
    return 12;
}

void TkClearSoundSyncVFlag(void) {
    g_TkSoundSyncVFlag = 0;
}

void TkSetSoundSyncVFlag(void) {
    g_TkSoundSyncVFlag = 1;
}

s32 TkGetSoundSyncVFlag(void) {
    return g_TkSoundSyncVFlag;
}

void TkClearSoundSyncVFlag2(void) {
    g_TkSoundSyncVFlag2 = 0;
}

void TkSetSoundSyncVFlag2(void) {
    g_TkSoundSyncVFlag2 = 1;
}

s32 TkGetSoundSyncVFlag2(void) {
    return g_TkSoundSyncVFlag2;
}

void TkClearSoundSyncVFlag3(void) {
    g_TkSoundSyncVFlag3 = 0;
}

void TkSetSoundSyncVFlag3(void) {
    g_TkSoundSyncVFlag3 = 1;
}

s32 TkGetSoundSyncVFlag3(void) {
    return g_TkSoundSyncVFlag3;
}

void TkIncSyncVCounter(void) {
    g_TkTotalSyncVCounter++;
    g_TkSyncVCounter++;
}

s32 TkGetSyncVCounter(void) {
    return g_TkSyncVCounter;
}

void TkSyncVCallback(void) {
#ifndef FFX_TARGET_JP
    g_TkGsCsrLatest = (s32)GS_CSR;
#endif
    TkSignalSyncVSemaIfWaiting();
    TkUpdateScanControler();
}

void VsyncHandler(void)
{
    int i;
    int flag;

    SYNC();
    flag = g_TkSyncVActive;
    TkIncSyncVCounter();
    if (flag != 0) {
        if (TkGetThreadId(0) >= 0) {
            TkSignalThreadSema(0);
        }
        if (g_TkSyncVDICount == 0) {
            for (i = 1; i < 3; i++) {
                if (TkGetThreadId(i) >= 0) {
                    TkSignalThreadSema(i);
                }
            }
        }
    }
    SYNC();
    EI();
}

int TkSetSyncVActive(int value)
{
    SYNC();
    SYNC_P();
    /* Read the shared value before replacing it, between the synchronization barriers. */
    (void)g_TkSyncVActive;
    g_TkSyncVActive = value;
    SYNC();
    SYNC_P();
    return g_TkSyncVActive;
}

void TkSetSyncVCallback(s32 a, void (*fn)(void)) {
    TkSetSyncVActive(0);
    TkGetThreadId(a);
    TkSetThreadFunc(a, fn);
    TkSetSyncVActive(1);
}

s32 TkSyncVDI(void) {
    g_TkSyncVDICount++;
    return TkSetSyncVActive(0);
}

s32 TkSyncVEI(void) {
    if (g_TkSyncVDICount > 0) {
        g_TkSyncVDICount = g_TkSyncVDICount - 1;
    } else {
        g_TkSyncVDICount = 0;
    }
    return TkSetSyncVActive(1);
}

s32 TkSyncV(s32 a)
{
    s32 s1 = 1;
    s32 s0;
    s32 zero = 0;

    if (a > zero) {
        s1 = a;
    }
    s0 = g_TkSyncVCounter;

    while (s0 < s1) {
        WaitSema(TkGetSyncVSema());
        s0 = g_TkSyncVCounter;
    }
    s1 = s0;
    do {
        WaitSema(TkGetSyncVSema());
        s0 = g_TkSyncVCounter;
    } while (s1 == s0);
    s0--;
#ifndef FFX_TARGET_JP
    g_TkGsCsrSaved = g_TkGsCsrLatest;
#endif
    TkSyncVStub();
    TkSyncVDI();
    g_TkSyncVCounter = 1;
    TkSyncVEI();
    g_TkLastSyncVCounter = s0;
    TkSetSoundSyncVFlag();
    TkSetSoundSyncVFlag2();
    TkSetSoundSyncVFlag3();
    TkSndClearKickFlag();
    return s0;
}

#ifndef FFX_TARGET_JP
s32 TkGetGsRegisterCSR(void) {
    return g_TkGsCsrSaved;
}
#endif

s32 TkGetLastSyncVCounter(void) {
    return g_TkLastSyncVCounter;
}

s64 TkGetTotalSyncVCounter(void) {
    return g_TkTotalSyncVCounter;
}

void TkInitSyncV(void) {
    g_TkLastSyncVCounter = 0;
    g_TkSyncVCounter = 0;
    g_TkTotalSyncVCounter = 0;
    g_TkSyncVActive = 0;
    g_TkSyncVDICount = 0;
    TkSetSyncVCallback(0, TkSyncVCallback);
    TkSetSoundSyncVFlag();
    TkSetSoundSyncVFlag2();
    TkSetSoundSyncVFlag3();
}
