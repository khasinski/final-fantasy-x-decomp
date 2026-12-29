#include "shot_work.h"
#include "shared/battle/resident_api.h"

extern s32 g_start_state;                  /* state of the loading, 4: ready */
extern void *g_ego_packet_ptr;                /* next packet */
extern void *g_packet_buf_start;                /* packet buffer of this frame */
extern int g_effect_id;                  /* the command */
extern EgoTaskTag g_task_tag;
extern EgoTaskTag g_precam_task_tag;
extern struct HeapMgr *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);

s32 jecht_shot_update(void)
{
    u32 finished;

    if (g_start_state < 4) {
        return 0;
    }

    g_ego_visit_mark++;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    g_ego_packet_ptr = g_packet_buf_start;
    ego_sync_camera_and_pause();
    ego_task_tag_run_tasks(&g_task_tag);
    ego_std_mat_visit(&g_root_mat, g_ego_visit_mark);
    ego_ctrl_visit(&g_scene_root, g_ego_visit_mark);
    ego_ctrl_visit(&g_effect_root, g_ego_visit_mark);

    finished = g_task_tag.flags & 1;
    if (finished & g_precam_task_tag.flags) {
        if (g_effect_root.count == 0) {
            MsEffectTerminate(g_effect_id);
        }
    }
    return 0;
}
