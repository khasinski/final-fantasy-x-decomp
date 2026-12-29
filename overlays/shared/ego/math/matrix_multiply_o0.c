/* Shared P6 -O0 helper (137 instances): VU0 4x4 matrix multiply with lock/unlock. */
#include "shared/ego/effect_scheduler.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"


void ego_mtx_mul(register void *out, register void *m0, register void *m1)
{
#if defined(FFX_EFFECT_JP) && VU0_ASM
    /* The original EE driver masks interrupts locally around VU0. */
    int status;
    do {
        DI();
        SYNC_P();
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
#else
    DIntr();
#endif
    OVL_MUL_MATRIX_NR(out, m0, m1);
#if defined(FFX_EFFECT_JP) && VU0_ASM
    EI();
#else
    EIntr();
#endif
}
