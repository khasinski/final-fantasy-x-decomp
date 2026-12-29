#include "shared/ego/node/node.h"
#include "shared/battle/resident_api.h"

extern s32 g_start_state;
extern void *g_ego_packet_ptr;
extern void *g_packet_buf_start;
extern u8 g_ego_visit_mark;
extern s32 g_effect_id;
extern EgoTaskTag g_precam_task_tag;
extern EgoNode g_precam_scene_root;
extern EgoNode g_precam_effect_root;
extern u8 g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;

extern s32 op_oef2_tex_clut_cue_check(s32);
extern void EgoTaskTag_run_tasks(EgoTaskTag **);
extern void EgoCtrl_visit(EgoIter *);

s32 ego_effect_wait_ready_and_step(void) {
    EgoIter ctx;
    EgoTaskTag *m1;

    while (1) {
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
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    g_ego_packet_ptr = g_packet_buf_start;
    g_ego_visit_mark++;

    m1 = &g_precam_task_tag;
    EgoTaskTag_run_tasks(&m1);

    ctx.cur = &g_precam_scene_root;
    ctx.mark = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    ctx.cur = &g_precam_effect_root;
    ctx.mark = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    return 0;
}
