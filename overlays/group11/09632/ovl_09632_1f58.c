#include "common.h"
#include "ffx/op_timed.h"

#include "../../types/Ovl09632State_1de8.h"

extern Ovl09632State_1de8 *g_scene_work;
extern int g_warp_grid_hook_id;

extern void yojimbo_summon_warp_grid_cb(void *arg0, void *arg1);

void yojimbo_summon_warp_grid_start(void)
{
    Ovl09632State_1de8 *s = g_scene_work;

    g_warp_grid_hook_id = op_func_after_ot3d_set(yojimbo_summon_warp_grid_cb, 0, 0, 0);
    s->wE0C = 0x32;
    s->wE10 = 0;
}
