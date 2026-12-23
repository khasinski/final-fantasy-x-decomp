#include "ovl_resident.h"
/* Overlay 09395: allocate and release paired sprite resources. */
extern void *D_01B06B90[2];
void effect_debug_line_pkt_alloc(void)
{
    D_01B06B90[0] = op_spr_alloc(0x90);
    D_01B06B90[1] = op_spr_alloc(0x90);
}
void effect_debug_line_pkt_free(void)
{
    op_spr_free(0x90);
    op_spr_free(0x90);
}
