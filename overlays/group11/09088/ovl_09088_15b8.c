#include "common.h"
#include "ovl_resident.h"

extern void op_oef2_texture_load(void *, int);
extern void op_oef2_clut_load(void *, int);

void func_01B015B8(void *a0, int n1, int n2)
{
    int i;
    for (i = 0; i < n1; i++) {
        op_oef2_texture_load(func_002B49A0(a0, 2, i), 0);
    }
    for (i = 0; i < n2; i++) {
        op_oef2_clut_load(func_002B49A0(a0, 3, i), 0);
    }
}

void func_01B01668(void *a0, int base, int n1, int n2)
{
    int i;
    for (i = 0; i < n1; i++) {
        op_oef2_texture_load(func_002B49A0(a0, 2, base + i), 0);
    }
    for (i = 0; i < n2; i++) {
        op_oef2_clut_load(func_002B49A0(a0, 3, base + i), 0);
    }
}

void func_01B01720(void *a0, s16 *p1, s16 *p2)
{
    if (p1 != 0) {
        while (*p1 != -1) {
            op_oef2_texture_load(func_002B49A0(a0, 2, *p1++), 0);
        }
    }
    if (p2 != 0) {
        while (*p2 != -1) {
            op_oef2_clut_load(func_002B49A0(a0, 3, *p2++), 0);
        }
    }
}
