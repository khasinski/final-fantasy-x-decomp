#include "shared/ego/effect_scheduler.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/packet_globals.h"
#include "shared/ego/api.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/ego/node/visit.h"

extern void *g_ego_packet_ptr;
extern u8 g_ego_visit_mark;
extern EgoTaskTag g_task_tag;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;

int elemental_shift_update(void) {
    if (g_start_state < 4) {
        return 0;
    }
    g_ego_packet_ptr = g_packet_buf_start;
    ego_sync_camera_and_pause();
    g_ego_visit_mark += 1;
    ego_task_tag_run_tasks(&g_task_tag);
    ego_std_mat_visit(&g_root_mat, g_ego_visit_mark);
    ego_ctrl_visit(&g_scene_root, g_ego_visit_mark);
    ego_ctrl_visit(&g_effect_root, g_ego_visit_mark);
    if ((g_task_tag.flags & 1) != 0 && g_effect_root.count == 0) {
        MsEffectTerminate(g_effect_id);
    }
    return 0;
}
