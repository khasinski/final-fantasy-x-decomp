#include "shared/battle/resident_api.h"
/* Overlay 09395: allocate and release paired sprite resources. */
extern void *g_debug_line_pkts[2];
void effect_debug_line_pkt_alloc(void)
{
    g_debug_line_pkts[0] = op_spr_alloc(0x90);
    g_debug_line_pkts[1] = op_spr_alloc(0x90);
}
void effect_debug_line_pkt_free(void)
{
    op_spr_free(0x90);
    op_spr_free(0x90);
}
