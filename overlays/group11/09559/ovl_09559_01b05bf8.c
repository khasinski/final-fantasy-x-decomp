#include "scene.h"

static inline LineTrail *allocLineTrail(void)
{
    LineTrail *e = &g_line_trail_pool[g_line_trail_next_index];
    g_line_trail_next_index++;
    if (g_line_trail_next_index >= 512) {
        g_line_trail_next_index = g_line_trail_wrap_index;
    }
    return e;
}

LineTrail *scene_line_trail_pool_add(u_long128 *end, u_long128 *start, int duration, ShapeAnimation *shape, int color,
                                     int count, float scale)
{
    LineTrail *trail = allocLineTrail();
    OpShapePacket *packet = shapePacketAt(shape, shape->frames[0].offset);

    trail->end.quad = *end;
    trail->count = count;
    trail->shape = packet;
    trail->start.quad = *start;
    trail->duration = duration;
    trail->scale = scale;
    trail->color = color;
    trail->frame = 0;
    return trail;
}
