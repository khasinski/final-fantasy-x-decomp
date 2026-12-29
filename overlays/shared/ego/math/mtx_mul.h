#ifndef EGO_MTX_MUL_H
#define EGO_MTX_MUL_H

#ifdef FFX_TARGET_JP
#include "ffx/ee_intr.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

static inline void ego_mtx_mul(void *dst, void *m1, void *m2)
{
    SDK_DISABLE_INTERRUPTS();
    OVL_MUL_MATRIX_DST_LAST_NM(dst, m1, m2);
    SDK_ENABLE_INTERRUPTS();
}
#else
extern void ego_mtx_mul(void *dst, void *m1, void *m2);
#endif

#endif
