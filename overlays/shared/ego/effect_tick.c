/* EE Battle-Effect Overlay: group 0x11, file 09125
 * .text: 0x01B01678..0x01B01854 (2 functions).
 */
#include "effect_scheduler.h"
#include "shared/battle/resident_api.h"

extern int g_start_state;
extern void *g_ego_packet_ptr;
extern void *g_packet_buf_start;
extern int g_effect_id;
extern u8 g_root_mat[];
extern EgoTaskTag g_task_tag;
extern u8 g_ego_visit_mark;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern u8 g_particle_heap_mgr[];

extern void *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoCtrl_visit(void *);
extern void EgoStdMat_visit_thunk(void *);
extern void EgoTaskTag_run_tasks(EgoTaskTag **);

extern int op_oef2_tex_clut_cue_check(int);

int ego_effect_wait_ready(void)
{
    while (1) {
        switch (g_start_state) {
        case 0:
            if (op_et_cue_busy_check(2) == 0) {
                g_start_state++;
                break;
            }
            return 0;
        case 1:
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                g_start_state++;
                break;
            }
            return 0;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            MsEffectReady(g_effect_id, 1);
            g_start_state++;
            break;
        case 3:
            if (MsEffectMotionLevel(g_effect_id) > 0) {
                g_start_state++;
            }
            return 0;
        default:
            return 0;
        }
    }
}

int ego_effect_tick(void)
{
    EgoIter it;
    EgoTaskTag *root;

    if (g_start_state >= 4) {
        g_PppCurrentHeapMgr = g_particle_heap_mgr;
        g_ego_packet_ptr = g_packet_buf_start;
        ego_sync_camera_and_pause();
        g_ego_visit_mark++;
        root = &g_task_tag;
        EgoTaskTag_run_tasks(&root);
        it.cur = (EgoNode *)g_root_mat;
        it.mark = g_ego_visit_mark;
        EgoStdMat_visit_thunk(&it);
        it.cur = &g_scene_root;
        it.mark = g_ego_visit_mark;
        EgoCtrl_visit(&it);
        it.cur = &g_effect_root;
        it.mark = g_ego_visit_mark;
        EgoCtrl_visit(&it);
        if ((g_task_tag.flags & 1) != 0 && g_effect_root.count == 0) {
            MsEffectTerminate(g_effect_id);
            return 0;
        }
    }
    return 0;
}
