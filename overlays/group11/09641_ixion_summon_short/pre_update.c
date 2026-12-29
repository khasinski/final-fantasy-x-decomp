#include "common.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/node/visit.h"

extern int g_start_state;
extern void *g_ego_packet_ptr;
extern void *g_packet_buf_start;
extern int g_effect_id;
extern struct HeapMgr g_particle_heap_mgr;
extern struct HeapMgr *g_PppCurrentHeapMgr;
extern u8 g_ego_visit_mark;
extern EgoTaskTag g_precam_task_tag;
extern EgoNode g_precam_scene_root;
extern EgoNode g_precam_effect_root;
extern void *g_refract_cache_start;
extern void *g_refract_cache_ptr;
extern int g_debris_particle_index;

extern int op_oef2_tex_clut_cue_check(int);

int aerospark_uw_pre_update(void)
{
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
        void *packet = g_packet_buf_start;
        void *cache = g_refract_cache_start;
        u32 mark = g_ego_visit_mark;
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        g_ego_packet_ptr = packet;
        g_ego_visit_mark = mark + 1;
        g_debris_particle_index = 0;
        g_refract_cache_ptr = cache;
    }
    ego_task_tag_run_tasks(&g_precam_task_tag);
    ego_ctrl_visit(&g_precam_scene_root, g_ego_visit_mark);
    ego_ctrl_visit(&g_precam_effect_root, g_ego_visit_mark);
    return 0;
}
