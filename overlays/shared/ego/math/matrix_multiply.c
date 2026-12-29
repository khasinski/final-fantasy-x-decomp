#include "common.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"


void ego_mtx_mul(void *dst, void *m1, void *m2) {
    void *r_dst = dst;
    void *r_m1 = m1;
    void *r_m2 = m2;

    DIntr();
    OVL_MUL_MATRIX_DST_LAST(r_dst, r_m1, r_m2);
    EIntr();
}
