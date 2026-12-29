#include "ffx/types.h"
#include "shared/camera/camera_math.h"

/* Motion primitive context reset and keyframe player init (family F11, TU rank 155). */

extern ShapeDrawWork g_shape_draw_work;

void shape_draw_work_reset(void)
{
    memset(&g_shape_draw_work, 0, sizeof(g_shape_draw_work));
    g_shape_draw_work.draw.flags |= 0x80;
}

void shape_player_init(ShapePlayer *head, ShapeAnimation *data)
{
    head->data = data;
    head->playing = 1;
    head->frame = -1;
    head->timer = 0x200;
}
