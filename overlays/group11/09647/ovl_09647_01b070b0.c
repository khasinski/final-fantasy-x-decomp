#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
extern void *g_ego_packet_ptr;
extern u8 g_precam_scene_root[];

extern int op_oef2_tex_clut_cue_check(int);
int energy_ray_short_pre_update(void)
{
    CtxTick ctx;
    void *m[4];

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

    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    g_ego_packet_ptr = g_packet_buf_start;
    g_ego_visit_mark++;

    m[0] = g_precam_task_tag;
    EgoTaskTag_run_tasks(m);

    ctx.node = g_precam_scene_root;
    ctx.tick = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    ctx.node = g_precam_effect_root;
    ctx.tick = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    return 0;
}
