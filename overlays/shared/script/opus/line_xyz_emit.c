#include "shared/draw/packet/line_packet.h"

void effect_debug_emit_line_xyz(u32 x0, u32 y0, u32 z0, u32 x1, u32 y1, u32 z1, u64 rgba)
{
    emitLine(x0, y0, z0, x1, y1, z1, rgba);
}
