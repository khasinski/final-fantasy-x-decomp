#include "common.h"
#include "ffx/op_timed.h"

#include "scene_work.h"

extern int g_warp_grid_hook_id;

extern void yojimbo_summon_warp_grid_cb(void *unused0, void *unused1);

void yojimbo_summon_warp_grid_start(void)
{
    YojimboScene *scene = g_scene_work;

    g_warp_grid_hook_id = op_func_after_ot3d_set(yojimbo_summon_warp_grid_cb, 0, 0, 0);
    scene->warpGridFramesLeft = 0x32;
    scene->warpGridPhase = 0;
}
