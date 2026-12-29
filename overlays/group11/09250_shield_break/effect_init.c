/* Effect 09250: event effect on the field actor that is bound to character number 21; the log strings call its parts
 * s1_shield, s1_hit, s1_smoke and s2_particle. This init loads the particles and sets up a timeline of five entries:
 * the shield, small blue and white sprites from random bones of the actor, the hit, and two clouds of smoke. Script
 * effect flag 0 runs the timeline, flag 1 ends the effect. */
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "mote_packets.h"
#include "shared/battle/effect_api.h"
extern T6_PrOps g_particle_prop_ops;
extern u8 g_effect_timeline;
extern void *g_particle_heap_buf;
extern void *g_anim_particle_buf;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern struct Chr *g_monster2_chr;
extern u8 g_tt_scene;
extern char g_msg_op_effect_init[];
extern char g_msg_heap_per[];
extern char g_msg_packet_per[];
extern char g_msg_packet_oanm[];
extern char g_msg_workmem_per[];
extern char g_msg_monster2[];
extern u8 g_effect_oef2_data;
extern u8 g_work_mem;

extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

int shield_break_effect_init(int effect_id)
{
    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = &g_work_mem;
    g_ppp_packet_buf = (u8 *)g_particle_heap_buf + 0x80000;
    g_anim_particle_packet_buf = (u8 *)g_ppp_packet_buf + 0x80000;
    g_anim_particle_buf = (u8 *)g_anim_particle_packet_buf + 0x80000;
    effect_debug_log(g_msg_heap_per, g_particle_heap_buf);
    effect_debug_log(g_msg_packet_per, g_ppp_packet_buf);
    effect_debug_log(g_msg_packet_oanm, g_anim_particle_packet_buf);
    effect_debug_log(g_msg_workmem_per, g_anim_particle_buf);
    g_mote_particles = g_anim_particle_buf;
    g_effect_id = effect_id;
    g_effect_oef2 = &g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(&g_tt_scene, &g_effect_timeline, 5);
    g_monster2_chr = AtelGetCharHandleFromBindPC2(0x15);
    if (g_monster2_chr == 0) {
        effect_debug_error(g_msg_monster2);
    }
    return 1;
}
