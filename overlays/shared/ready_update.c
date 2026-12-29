#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/node/visit.h"

extern int g_start_state;
extern void *g_ego_packet_ptr;
extern void *g_packet_buf_start;
extern u8 g_ego_visit_mark;
extern int g_effect_id;
extern EgoTaskTag g_precam_task_tag;
extern EgoNode g_precam_scene_root;
extern EgoNode g_precam_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern struct HeapMgr *g_PppCurrentHeapMgr;

extern int op_oef2_tex_clut_cue_check(int);

int ego_effect_wait_ready_and_step(void)
{
    for (;;) {
        switch (g_start_state) {
        case 0:
            if (op_et_cue_busy_check(2) == 0) {
                g_start_state++;
                continue;
            }
            return 0;
        case 1:
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                g_start_state++;
                continue;
            }
            return 0;
        case 2:
            if (op_oef2_sound_cue_check(2) == 0) {
                MsEffectReady(g_effect_id, 0);
                g_start_state = 4;
                break;
            }
            return 0;
        }
        break;
    }

    if (g_start_state >= 4) {
        func_002B37A0();
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        g_ego_packet_ptr = g_packet_buf_start;
        g_ego_visit_mark++;
        ego_task_tag_run_tasks(&g_precam_task_tag);
        ego_ctrl_visit(&g_precam_scene_root, g_ego_visit_mark);
        ego_ctrl_visit(&g_precam_effect_root, g_ego_visit_mark);
    }
    return 0;
}
