/* Vector and matrix helpers and the debug output that retail compiles to nothing (09549, 09685, 09713, 09734 and, through
 * timed_effect_helpers.inc.c, five more). The includer defines DEBUG_STUB_A to DEBUG_STUB_E: five empty functions whose names are
 * not known. */
#include "common.h"
#include "ovl_resident.h"

void mtx_normalize_3x3(float *m)
{
    sceVu0Normalize(m, m);
    sceVu0Normalize(m + 4, m + 4);
    sceVu0Normalize(m + 8, m + 8);
}

void chr_get_elem_mtx_normalized(void *chr, int bone, float *m)
{
    Ch_ElemGetMatrix(chr, bone, m);
    mtx_normalize_3x3(m);
}

#include "vector_helpers.inc.c"

void DEBUG_STUB_A(void)
{
}

void DEBUG_STUB_B(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

void DEBUG_STUB_C(void)
{
}

void DEBUG_STUB_D(void)
{
}

void DEBUG_STUB_E(void)
{
}
