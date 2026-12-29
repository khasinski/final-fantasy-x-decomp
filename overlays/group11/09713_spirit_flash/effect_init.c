/* Effect 09713: Light effect of an event scene: a light flies along two splines and leaves a trail of small
 * particles, some of them red; a flash follows at the end point of the second spline. The init here loads the
 * particles and sets up the timeline of the five parts. The ATEL script starts it with effect flag 0 and ends it with
 * flag 1. */
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
extern T6_PrOps g_particle_prop_ops;
extern u8 g_effect_timeline[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_anim_particle_packet_buf;
extern u8 *g_particle_work_mem;
extern int g_effect_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern u8 *g_tail_particles;
extern u8 g_tt_scene[];
extern char g_msg_op_effect_init[];
extern char g_msg_heap_per[];
extern char g_msg_packet_per[];
extern char g_msg_packet_oanm[];
extern char g_msg_workmem_per[];
extern char g_msg_pers_end[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern int effect_debug_log(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);

int yu_yevon_effect_init(int effect_id)
{
    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x100000;
    g_anim_particle_packet_buf = g_ppp_packet_buf + 0x100000;
    g_particle_work_mem = g_anim_particle_packet_buf + 0x100000;
    g_tail_particles = g_particle_work_mem;
    effect_debug_log(g_msg_heap_per, g_particle_heap_buf);
    effect_debug_log(g_msg_packet_per, g_ppp_packet_buf);
    effect_debug_log(g_msg_packet_oanm, g_anim_particle_packet_buf);
    effect_debug_log(g_msg_workmem_per, g_particle_work_mem);
    effect_debug_log(g_msg_pers_end, g_tail_particles + 0x17700);
    g_effect_id = effect_id;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x100000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(g_tt_scene, g_effect_timeline, 5);
    return 1;
}
