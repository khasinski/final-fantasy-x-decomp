#include "scene_objects.h"

extern LineTrail g_line_trail_pool[512];
extern int g_line_trail_next_index;
extern int g_line_trail_wrap_index;

static inline LineTrail *alloc_line_trail(void)
{
    LineTrail *trail = &g_line_trail_pool[g_line_trail_next_index];
    g_line_trail_next_index++;
    if (g_line_trail_next_index >= 512) {
        g_line_trail_next_index = g_line_trail_wrap_index;
    }
    return trail;
}

LineTrail *scene_line_trail_pool_add(u_long128 *end, u_long128 *start, int duration, ShapeAnimation *shape, int color,
                                     int count, float scale)
{
    LineTrail *trail = alloc_line_trail();
    void *packet = (u8 *)shape + shape->frames[0].offset;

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
