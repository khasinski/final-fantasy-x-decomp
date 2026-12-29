#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"


void ego_mtx_mul(void *dst, void *m1, void *m2)
{
    void *b = m2;
    void *a = m1;
    void *d = dst;
    DIntr();
    OVL_MUL_MATRIX(dst, m1, m2);
    EIntr();
}
