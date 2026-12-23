#include "common.h"
#include "ovl_resident.h"

extern void op_oef2_texture_load(void *, int);
extern void op_oef2_clut_load(void *, int);

void effect_load_tex_clut_counts(void *a0, int n1, int n2)
{
    int i;
    for (i = 0; i < n1; i++) {
        op_oef2_texture_load(op_oef2_a_get(a0, 2, i), 0);
    }
    for (i = 0; i < n2; i++) {
        op_oef2_clut_load(op_oef2_a_get(a0, 3, i), 0);
    }
}

void effect_load_tex_clut_offset(void *a0, int base, int n1, int n2)
{
    int i;
    for (i = 0; i < n1; i++) {
        op_oef2_texture_load(op_oef2_a_get(a0, 2, base + i), 0);
    }
    for (i = 0; i < n2; i++) {
        op_oef2_clut_load(op_oef2_a_get(a0, 3, base + i), 0);
    }
}

void effect_load_tex_clut_lists(void *a0, s16 *p1, s16 *p2)
{
    if (p1 != 0) {
        while (*p1 != -1) {
            op_oef2_texture_load(op_oef2_a_get(a0, 2, *p1++), 0);
        }
    }
    if (p2 != 0) {
        while (*p2 != -1) {
            op_oef2_clut_load(op_oef2_a_get(a0, 3, *p2++), 0);
        }
    }
}
