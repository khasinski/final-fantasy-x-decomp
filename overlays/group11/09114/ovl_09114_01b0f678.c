#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"

extern int g_start_state;
extern void *g_ego_packet_ptr;
extern u8 g_tick_0964;
extern int g_effect_id;
extern u8 g_sym_eb50[];
extern void *g_refract_cache_ptr;
extern int g_debris_particle_index;

extern int op_oef2_tex_clut_cue_check(int);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);

int ego_effect_wait_motion_and_step(void)
{
    CtxTick m0;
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
            if (op_oef2_tex_clut_cue_check(2) == 0) {
                g_start_state++;
                continue;
            }
            return 0;
        case 2:
            if (op_oef2_sound_cue_check(2) != 0) {
                return 0;
            }
            MsEffectReady(g_effect_id, 1);
            g_start_state++;
            continue;
        case 3:
            if (MsEffectMotionLevel(g_effect_id) <= 0) {
                return 0;
            }
            g_start_state++;
            break;
        }
        break;
    }

    func_002B37A0();
    {
        void *packet = g_packet_buf_start;
        void *cache = g_refract_cache_start;
        u32 t = g_tick_0964;
        g_PppCurrentHeapMgr = g_sym_eb50;
        g_ego_packet_ptr = packet;
        g_tick_0964 = t + 1;
        g_debris_particle_index = 0;
        g_refract_cache_ptr = cache;
    }
    m1[0] = &g_precam_task_tag;
    EgoTaskTag_run_tasks(m1);
    m0.node = &g_sym_0f90;
    m0.tick = g_tick_0964;
    EgoCtrl_visit(&m0);
    m0.node = &g_precam_effect_root;
    m0.tick = g_tick_0964;
    EgoCtrl_visit(&m0);
    return 0;
}
