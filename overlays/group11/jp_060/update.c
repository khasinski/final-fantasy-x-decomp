#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/visit.h"
#include "shared/battle/resident_api.h"

extern int g_effect_id;
extern u8 *g_packet_buf_start;
extern void *g_ego_packet_ptr;
extern struct HeapMgr g_particle_heap_mgr;
extern struct HeapMgr *g_PppCurrentHeapMgr;
extern u8 g_ego_visit_mark;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;

extern void ego_sync_camera_and_pause(void);

int ego_effect_tick(void)
{
    g_ego_visit_mark++;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    ego_task_tag_run_tasks(&g_task_tag);
    ego_std_mat_visit(&g_root_mat, g_ego_visit_mark);
    ego_ctrl_visit(&g_scene_root, g_ego_visit_mark);

    g_ego_packet_ptr = g_packet_buf_start;
    ego_sync_camera_and_pause();
    ego_ctrl_visit(&g_effect_root, g_ego_visit_mark);
    if ((g_task_tag.flags & 1) && g_effect_root.count == 0) {
        MsEffectTerminate(g_effect_id);
    }
    return 0;
}
