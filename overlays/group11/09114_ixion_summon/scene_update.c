#include "common.h"
#include "ffx/op_timed.h"

#include "ixion_summon_scene.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/visit.h"
#include "ixion_summon_scene_globals.h"

extern int g_start_state;
extern EgoNode g_effect_root;
extern u32 g_precam_task_tag_flags;
extern u32 g_before_wot_hook_id;
extern int g_effect_id;

extern void ego_sync_camera_and_pause(void);
extern void MsEffectTerminate(int);
void ixion_summon_update(void *first, void *second)
{
    u32 empty;

    if (g_start_state < 4) {
        return;
    }

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    ego_std_mat_visit(&g_root_mat, g_tick_0964);
    ego_task_tag_run_tasks(&g_task_tag);
    ego_ctrl_visit(&g_scene_root, g_tick_0964);
    ego_ctrl_visit(&g_effect_root, g_tick_0964);

    empty = g_task_tag.flags & 1;
    if (empty & g_precam_task_tag_flags) {
        if (g_effect_root.count == 0) {
            op_func_before_wot_free(g_before_wot_hook_id);
            MsEffectTerminate(g_effect_id);
        }
    }
}
