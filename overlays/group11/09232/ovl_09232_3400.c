/* 2D line wrapper for 09142 (0x01B03DD0..0x01B03E50) and 09395 (0x01B050D8..0x01B05158). */
#include "common.h"

typedef unsigned long u64;

extern void effect_debug_line_pkt_alloc(void);
extern void effect_debug_line_pkt_free(void);
extern void effect_debug_emit_line_xy(u32 x0, u32 y0, u32 x1, u32 y1, u64 rgba);

void effect_debug_draw_line_2d(u32 x0, u32 y0, u32 x1, u32 y1, u64 rgba)
{
    effect_debug_line_pkt_alloc();
    effect_debug_emit_line_xy((x0 << 4) + 0x8000, (y0 << 4) + 0x8000, (x1 << 4) + 0x8000, (y1 << 4) + 0x8000, rgba);
    effect_debug_line_pkt_free();
}
