#include "common.h"
#include "ffx/particle_slot.h"
#include "externs.h"

extern u8 D_01B009D8[];
extern Slot80 D_01B00C90[];

extern void _pppAllFreePObject(Slot80 *);

s32 mega_death_soul_spline_close(Slot80 *a0) {
    s32 idx = a0 - D_01B00C90;

    if (idx > D_01B00F58 - 1) {
        return 1;
    }
    if (D_01B00F60[idx] == 0) {
        return 1;
    }
    g_PppCurrentHeapMgr = D_01B009D8;
    _pppAllFreePObject(a0);
    return 1;
}
