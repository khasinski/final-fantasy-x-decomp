/* Shared P6 -O0 helper (137 instances): VU0 4x4 matrix multiply with lock/unlock. */
#include "p6_overlay.h"
#include "ovl_resident.h"
#include "vu0_overlay.h"


void ego_mtx_mul(register void *out, register void *m0, register void *m1)
{
    DIntr();
    OVL_MUL_MATRIX_NR(out, m0, m1);
    EIntr();
}
