#include "shared/battle/effect_api.h"
/* 09286 buffer swap helper (44 B). */

extern void *g_shape_packet_buf;
extern void *g_shape_packet_ptr;

void shape_draw_work_reset_packet(P8Task *task)
{
    shape_draw_work_reset();
    g_shape_packet_ptr = g_shape_packet_buf;
}
