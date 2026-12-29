/* Effect 09541: a flash of light in an event scene with Seymour. This init loads the particles and sets up a timed
 * list: from frame 185 three white point lights light Seymour for 30 frames, and from frame 186 one particle effect,
 * called s1_flash in the log strings, plays at a fixed place. Effect flag 0 of the event script runs the list, flag 1
 * ends the effect. */
#include "shared/particle/particle_config.h"
/* EE Battle-Effect Overlay: group 0x11, file 09541
 * .text: 0x01B009A0..0x01B00AD4 (1 function).
 */
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "transformation_timeline.h"
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_timeline[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern char g_msg_op_effect_init[];
extern char g_msg_pc_seymour[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern int effect_debug_log(char *, ...);
extern void effect_debug_error(char *, ...);
extern void timed_effect_ring_init(void *, void *, int);
extern void *AtelGetCharHandleFromBindPC2(int);

int bevelle_transform_init(int effect_id)
{
    HeapCfg *c;

    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_effect_oef2 = g_effect_oef2_data;
    g_effect_id = effect_id;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x3E8, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    c = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, c);
    timed_effect_ring_init(g_tt_scene, g_effect_timeline, 2);
    g_seymour_chr = AtelGetCharHandleFromBindPC2(7);
    if (g_seymour_chr == 0) {
        effect_debug_error(g_msg_pc_seymour);
    }
    return 1;
}
