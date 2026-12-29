#include "shared/ego/node/node.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/aeon_attack_scene_globals.h"

extern int g_start_state;
extern int g_ego_packet_ptr;
extern int g_packet_buf_start;
extern u8 g_ego_visit_mark;
extern int g_effect_id;
extern EgoNode g_precam_scene_root;
extern EgoNode g_precam_effect_root;

extern int op_oef2_tex_clut_cue_check(int);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);

int ego_effect_wait_ready_and_step(void)
{
    EgoIter m0;
    void *m1[4];

    for (;;) {
        switch (g_start_state) {
        case 0:
            if (op_et_cue_busy_check(2) == 0) {
                g_start_state++;
                continue;
            }
            return 0;
        case 1:
            if (op_oef2_tex_clut_cue_check(2) != 0) {
                return 0;
            }
            g_start_state++;
            continue;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            MsEffectReady(g_effect_id, 0);
            g_start_state = 4;
            break;
        }
        break;
    }

    func_002B37A0();
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    g_ego_packet_ptr = g_packet_buf_start;
    g_ego_visit_mark++;
    m1[0] = &g_precam_task_tag;
    EgoTaskTag_run_tasks(m1);
    m0.cur = &g_precam_scene_root;
    m0.mark = g_ego_visit_mark;
    EgoCtrl_visit(&m0);
    m0.cur = &g_precam_effect_root;
    m0.mark = g_ego_visit_mark;
    EgoCtrl_visit(&m0);
    return 0;
}
