#include "shared/ego/node/node.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/visit.h"

extern int g_start_state;
extern u8 g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;
extern u8 g_ego_visit_mark;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u32 g_precam_task_tag_flags;
extern int g_effect_id;


int thors_hammer_update(void)
{
    if (g_start_state < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    ego_std_mat_visit(&g_root_mat, (u8)++g_ego_visit_mark);
    ego_task_tag_run_tasks(&g_task_tag);
    ego_ctrl_visit(&g_scene_root, g_ego_visit_mark);
    ego_ctrl_visit(&g_effect_root, g_ego_visit_mark);

    {
        u32 empty = g_task_tag.flags & 1;
        if (empty & g_precam_task_tag_flags) {
            if (g_effect_root.count == 0) {
                MsEffectTerminate(g_effect_id);
            }
        }
    }
    return 0;
}
