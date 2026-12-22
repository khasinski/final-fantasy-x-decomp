/* tu_337 0x2d3d68-0x2d41a8: low; ~Tk (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: pad module (ports/slots) (see w10.h). */
#define TkSyncV _hdr_TkSyncV
#include "common.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/platform_cd.h"
#include "ffx/sif_rpc.h"
#undef TkSyncV

s32 func_002D3D68(void) {
    return 12;
}

s32 func_002D3D70(void) {
    return 12;
}

void TkClearSoundSyncVFlag(void) {
    D_0078B124 = 0;
}

void TkSetSoundSyncVFlag(void) {
    D_0078B124 = 1;
}

s32 TkGetSoundSyncVFlag(void) {
    return D_0078B124;
}

void TkClearSoundSyncVFlag2(void) {
    D_0078B128 = 0;
}

void TkSetSoundSyncVFlag2(void) {
    D_0078B128 = 1;
}

s32 TkGetSoundSyncVFlag2(void) {
    return D_0078B128;
}

void TkClearSoundSyncVFlag3(void) {
    D_0078B12C = 0;
}

void TkSetSoundSyncVFlag3(void) {
    D_0078B12C = 1;
}

s32 TkGetSoundSyncVFlag3(void) {
    return D_0078B12C;
}

void TkIncSyncVCounter(void) {
    D_0078B110++;
    D_0078B100++;
}

s32 TkGetSyncVCounter(void) {
    return D_0078B100;
}

void func_002D3E40(void) {
    D_0078B134 = (s32)GS_CSR;
    func_002D2010();
    TkUpdateScanControler();
}

void VsyncHandler(void)
{
    int i;
    int flag;

    SYNC();
    flag = D_0078B0F0;
    TkIncSyncVCounter();
    if (flag != 0) {
        if (TkGetThreadId(0) >= 0) {
            TkSignalThreadSema(0);
        }
        if (D_0078B0E0 == 0) {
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
    (void)D_0078B0F0;
    D_0078B0F0 = value;
    SYNC();
    SYNC_P();
    return D_0078B0F0;
}

void TkSetSyncVCallback(s32 a, void (*fn)(void)) {
    TkSetSyncVActive(0);
    TkGetThreadId(a);
    TkSetThreadFunc(a, fn);
    TkSetSyncVActive(1);
}

s32 TkSyncVDI(void) {
    D_0078B0E0++;
    return TkSetSyncVActive(0);
}

s32 TkSyncVEI(void) {
    if (D_0078B0E0 > 0) {
        D_0078B0E0 = D_0078B0E0 - 1;
    } else {
        D_0078B0E0 = 0;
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
    s0 = D_0078B100;

    while (s0 < s1) {
        WaitSema(func_002D2050());
        s0 = D_0078B100;
    }
    s1 = s0;
    do {
        WaitSema(func_002D2050());
        s0 = D_0078B100;
    } while (s1 == s0);
    s0--;
    D_0078B130 = D_0078B134;
    func_002D41E0();
    TkSyncVDI();
    D_0078B100 = 1;
    TkSyncVEI();
    D_0078B120 = s0;
    TkSetSoundSyncVFlag();
    TkSetSoundSyncVFlag2();
    TkSetSoundSyncVFlag3();
    TkSndClearKickFlag();
    return s0;
}

s32 TkGetGsRegisterCSR(void) {
    return D_0078B130;
}

s32 TkGetLastSyncVCounter(void) {
    return D_0078B120;
}

s64 TkGetTotalSyncVCounter(void) {
    return D_0078B110;
}

void TkInitSyncV(void) {
    D_0078B120 = 0;
    D_0078B100 = 0;
    D_0078B110 = 0;
    D_0078B0F0 = 0;
    D_0078B0E0 = 0;
    TkSetSyncVCallback(0, func_002D3E40);
    TkSetSoundSyncVFlag();
    TkSetSoundSyncVFlag2();
    TkSetSoundSyncVFlag3();
}
