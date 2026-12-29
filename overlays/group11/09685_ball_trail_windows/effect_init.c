#include "shared/particle/particle_config.h"
/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B02080..0x01B02250 (1 function).
 */
#include "shared/particle/particle_resource_bindings.h"
#include "ffx/op_timed.h"

#include "shared/battle/resident_api.h"
#include "window_timeline.h"
extern T6_PrOps g_particle_prop_ops[];
extern TtEnt g_s1_effect_timeline[];
extern TtEnt g_s2_effect_timeline[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_anim_particle_packet_buf;
extern u8 *g_particle_work_mem;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 *g_trail_particles;
extern char g_msg_op_effect_init[];
extern char g_msg_heap_per[];
extern char g_msg_packet_per[];
extern char g_msg_packet_oanm[];
extern char g_msg_workmem_per[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void jecht_shot_window_before_wot_cb(void *first, void *second);
extern int effect_debug_log(const char *, ...);
extern void timed_effect_ring_init(TtRing *, TtEnt *, int);

int jecht_shot_effect_init(int id)
{
    HeapCfg *config;

    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_anim_particle_packet_buf = g_ppp_packet_buf + 0x80000;
    g_particle_work_mem = g_anim_particle_packet_buf + 0x80000;
    effect_debug_log(g_msg_heap_per, g_particle_heap_buf);
    effect_debug_log(g_msg_packet_per, g_ppp_packet_buf);
    effect_debug_log(g_msg_packet_oanm, g_anim_particle_packet_buf);
    effect_debug_log(g_msg_workmem_per, g_particle_work_mem);
    g_trail_particles = g_particle_work_mem;
    g_effect_id = id;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    config = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, config);
    timed_effect_ring_init(&g_s1_tt_scene, g_s1_effect_timeline, 2);
    timed_effect_ring_init(&g_s2_tt_scene, g_s2_effect_timeline, 1);
    g_window_draw_hook_id = op_func_before_wot_set(jecht_shot_window_before_wot_cb, 0, 0, 0);
    op_wot_triger(1);
    return 1;
}
