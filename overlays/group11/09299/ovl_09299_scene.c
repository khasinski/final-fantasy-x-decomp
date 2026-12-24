/* Effect 09299: Particle effect of an event with a monster, driven by the effect flags of the event script. While
 * flag 0 is set, a timeline runs: from frame 35 the part "s1_blur" follows node 0x20 of the monster, from frame 290
 * the part "s1_genko" plays at a fixed point, which flag 2 changes. Flag 1 ends the effect. The parts themselves are
 * in ovl_09299_scene_a.c. */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern int D_01B00728;
extern int D_01B0072C;
extern int D_01B00730;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_monster4_chr;
extern char g_msg_monster4[];
void *AtelGetCharHandleFromBindPC2(int);
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_op_effect_init[];
extern char D_01B01B18[];

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
void effect_debug_error(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int event_death_effect_init(int a)
{
    u8 *base;
    HeapCfg *c;

    effect_debug_log(g_msg_op_effect_init);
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
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 2);
    g_monster4_chr = AtelGetCharHandleFromBindPC2(23);
    if (g_monster4_chr == 0) {
        effect_debug_error(g_msg_monster4);
    }
    return 1;
}

int effect_release_stub(void)
{
    return 1;
}

int effect_callback08_stub(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00728
#define SHARED_S2 D_01B0072C
#define SHARED_S3 g_effect_id
#define SHARED_S4 D_01B00730
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_flag_update
#define SHARED_S1 D_01B00730
#define SHARED_S2 g_particle_heap_mgr
#define SHARED_S3 g_ppp_packet_buf
#define SHARED_S4 timed_effect_ring_update
#define SHARED_S5 g_tt_scene
#define SHARED_S6 timed_effect_ring_end
#define SHARED_S7 effect_debug_log
#define SHARED_S8 D_01B01B18
#define SHARED_S9 g_effect_frame
#define SHARED_S10 g_effect_id
#include "shared/func_01B01158_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10

int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}
