#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/visit.h"
#include "precamera_nodes.h"

extern s32 g_start_state;
extern u8 g_particle_heap_mgr[];
extern void *g_refract_cache_start;
extern void *g_refract_cache_ptr;
extern s32 g_debris_particle_index;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;     /* root of the effects */
extern s32 g_precam_task_tag_flags;
extern int g_effect_id;

extern void ego_sync_camera_and_pause(void);
extern void MsEffectTerminate(int);

s32 aerospark_uw_update(void)
{
    if (g_start_state < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    ego_sync_camera_and_pause();

    g_debris_particle_index = 0;
    g_refract_cache_ptr = g_refract_cache_start;

    ego_std_mat_visit(&g_root_mat, g_ego_visit_mark);
    ego_task_tag_run_tasks(&g_task_tag);
    ego_ctrl_visit(&g_scene_root, g_ego_visit_mark);
    ego_ctrl_visit(&g_effect_root, g_ego_visit_mark);

    {
        s32 finished = g_task_tag.flags & 1;
        if (finished & g_precam_task_tag_flags) {
            if (g_effect_root.count == 0) {
                MsEffectTerminate(g_effect_id);
            }
        }
    }
    return 0;
}
