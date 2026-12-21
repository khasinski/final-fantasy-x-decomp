#include "ovl_resident.h"
/* Overlay 09395: allocate and release paired sprite resources. */
extern void *D_01B06B90[2];
void func_01B04E30(void)
{
    D_01B06B90[0] = op_spr_alloc(0x90);
    D_01B06B90[1] = op_spr_alloc(0x90);
}
void func_01B04E70(void)
{
    op_spr_free(0x90);
    op_spr_free(0x90);
}
