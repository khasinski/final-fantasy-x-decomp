#include "vu0.h"
#include "ovl_resident.h"
#include "vu0_overlay.h"


void func_01B03DA8(void *dst, void *m1, void *m2)
{
    void *b = m2;
    void *a = m1;
    void *d = dst;
    DIntr();
    OVL_MUL_MATRIX(dst, m1, m2);
    EIntr();
}
