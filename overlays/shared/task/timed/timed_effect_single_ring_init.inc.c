/* One function shared by containers 09337, 09412, 09702: the includer defines SHARED_INIT_MESSAGE and declares the types and externs. */
#include "ffx/oef2.h"
int timed_effect_single_ring_init(int a)
{
    u8 *base;
    HeapCfg *c;

    effect_debug_log(SHARED_INIT_MESSAGE);
    base = g_work_mem;
    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x80000;
    g_effect_id = a;
    g_effect_oef2 = (Oef2Hdr *)g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    c = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, c);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 1);
    return 1;
}
