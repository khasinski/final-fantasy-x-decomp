#include "common.h"
#include "ovl_resident.h"

typedef struct {
    void *node;
    u8 dirty;
    u8 tick;
    u8 pad[10];
} Ctx9FA8;

extern s32 g_start_state;
extern void *g_ego_packet_ptr;
extern void *g_packet_buf_start;
extern u8 g_ego_visit_mark;
extern s32 g_effect_id;
extern u8 g_precam_task_tag[];
extern u8 g_precam_scene_root[];
extern u8 g_precam_effect_root[];
extern u8 g_particle_heap_mgr[];
extern void *g_PppCurrentHeapMgr;

extern s32 op_oef2_tex_clut_cue_check(s32);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(Ctx9FA8 *);

s32 ego_effect_wait_ready_and_step(void) {
    Ctx9FA8 ctx;
    void *m1[1];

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

    m1[0] = g_precam_task_tag;
    EgoTaskTag_run_tasks(m1);

    ctx.node = g_precam_scene_root;
    ctx.tick = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    ctx.node = g_precam_effect_root;
    ctx.tick = g_ego_visit_mark;
    EgoCtrl_visit(&ctx);

    return 0;
}
