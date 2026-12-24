#include "common.h"

#include "vector_ops.h"
extern u8 *g_scene_work;

void blitz_ace_ball_trail_track(u8 *a0)
{
    copy_vec(a0 + 0xD0, g_scene_work + 0x1C00);
}
