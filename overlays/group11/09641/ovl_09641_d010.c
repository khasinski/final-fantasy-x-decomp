#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

extern int g_start_state;
extern int g_ego_packet_ptr;
extern int g_packet_buf_start;
extern int g_effect_id;
extern u8 g_particle_heap_mgr[];
extern int g_refract_cache_start;
extern int g_refract_cache_ptr;
extern int g_debris_particle_index;

extern int op_oef2_tex_clut_cue_check(int);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);

typedef struct {
    void *node;
    u8 flags;
    u8 tag;
    u8 pad06[10];
} MsgD010;

int aerospark_uw_pre_update(void)
{
    MsgD010 m0;
    void *m1[4];

    /* Loading steps: go on to the next step in the same frame as soon as the present one is done. */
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
                MsEffectReady(g_effect_id, 1);
                g_start_state++;
                continue;
            }
            return 0;
        case 3:
            if (MsEffectMotionLevel(g_effect_id) <= 0) {
                return 0;
            }
            g_start_state++;
            break;
        }
        break;
    }

    if (g_start_state < 4) {
        return 0;
    }

    func_002B37A0();
    {
        int v4c = g_packet_buf_start;
        int vfbd0 = g_refract_cache_start;
        u32 t = g_ego_visit_mark;
        g_PppCurrentHeapMgr = g_particle_heap_mgr;
        g_ego_packet_ptr = v4c;
        g_ego_visit_mark = t + 1;
        g_debris_particle_index = 0;
        g_refract_cache_ptr = vfbd0;
    }
    m1[0] = g_precam_task_tag;
    EgoTaskTag_run_tasks(m1);
    m0.node = g_precam_scene_root;
    m0.tag = g_ego_visit_mark;
    EgoCtrl_visit(&m0);
    m0.node = g_precam_effect_root;
    m0.tag = g_ego_visit_mark;
    EgoCtrl_visit(&m0);
    return 0;
}
