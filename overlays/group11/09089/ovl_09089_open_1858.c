/* Effect 09089: tear and water ripples of an event scene with Tidus and Yuna; its log strings call them s1_tear and
 * s1_hamon. This init loads the particles and sets up four timed lists: two tears on a bone of Yuna, one ripple at a
 * fixed place, and ripples under both characters. spring_effect_draw starts and stops the lists by the effect flags 0
 * to 4 of the event script; flag 3 ends the effect. */
#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01858..0x01B019F4 (1 function).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_hamon_effect_timeline[];
extern u8 g_tear_effect_timeline[];
extern u8 g_tear2_effect_timeline[];
extern u8 g_hamon2_effect_timeline[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_yuna_chr;
extern void *g_tidus_chr;
extern u8 g_hamon_tt_scene[];
extern u8 g_tear_tt_scene[];
extern u8 g_tear2_tt_scene[];
extern u8 g_hamon2_tt_scene[];
extern char g_msg_op_effect_init[];
extern char g_msg_pc_yuna[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void effect_debug_log(const char *);
extern void effect_debug_error(const char *);
extern void timed_effect_ring_init(void *, void *, int);
extern void *AtelGetCharHandleFromBindPC2(int);

int spring_effect_init(int arg)
{
    HeapCfg *c;

    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x80000;
    g_effect_oef2 = g_effect_oef2_data;
    g_effect_id = arg;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x3E8, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    c = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, c);
    timed_effect_ring_init(g_hamon_tt_scene, g_hamon_effect_timeline, 1);
    timed_effect_ring_init(g_tear_tt_scene, g_tear_effect_timeline, 1);
    timed_effect_ring_init(g_tear2_tt_scene, g_tear2_effect_timeline, 1);
    timed_effect_ring_init(g_hamon2_tt_scene, g_hamon2_effect_timeline, 2);
    g_yuna_chr = AtelGetCharHandleFromBindPC2(1);
    if (g_yuna_chr == 0) {
        effect_debug_error(g_msg_pc_yuna);
    }
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_pc_yuna);
    }
    return 1;
}
