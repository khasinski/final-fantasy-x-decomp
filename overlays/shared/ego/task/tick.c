#include "shared/ego/objects.h"
#include "shared/ego/node/visit.h"
#include "shared/battle/resident_api.h"

extern int g_ovl_state;
extern u8 *g_ovl_arg0;
extern u8 *g_packet_buf_start;
extern int g_ovl_handle;
extern struct HeapMgr g_ovl_table;
extern struct HeapMgr *g_sys_table_ptr;
extern u8 g_ego_visit_mark;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;

extern void ego_sync_camera_and_pause(void);

int ego_effect_tick(void)
{
    if (g_ovl_state < 4) {
        return 0;
    }
    g_sys_table_ptr = &g_ovl_table;
    g_ovl_arg0 = g_packet_buf_start;
    ego_sync_camera_and_pause();

    g_ego_visit_mark++;
    ego_task_tag_run_tasks(&g_task_tag);
    ego_std_mat_visit(&g_root_mat, g_ego_visit_mark);
    ego_ctrl_visit(&g_scene_root, g_ego_visit_mark);
    ego_ctrl_visit(&g_effect_root, g_ego_visit_mark);

    if ((g_task_tag.flags & 1) && g_effect_root.count == 0) {
        MsEffectTerminate(g_ovl_handle);
    }
    return 0;
}
