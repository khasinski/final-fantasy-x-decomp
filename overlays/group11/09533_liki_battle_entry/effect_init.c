#include "common.h"
#include "ffx/oef2.h"
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/task/timed/timed_effect.h"

#include "shared/battle/resident_api.h"
#include "particle_resources.h"

extern T6_PrOps g_particle_prop_ops[];
extern TtEnt g_s0_effect_timeline[];
extern TtEnt g_s1_effect_timeline[];
extern TtEnt g_s2_effect_timeline[];
extern TtEnt g_s3_effect_timeline[];
extern TtEnt g_s4_effect_timeline[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_anim_particle_packet_buf;
extern u8 *g_anim_particle_buf;
extern s32 g_effect_id;
extern Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern AnimatedParticle *g_anim_particle_bufs[2];
extern struct Chr *g_tidus_chr;
extern struct Chr *g_monster2_chr;
extern struct Chr *g_monster3_chr;
extern struct Chr *g_monster5_chr;
extern struct Chr *g_monster6_chr;
extern struct Chr *g_monster1_chr;
extern TtRing g_s0_tt_scene;
extern TtRing g_s1_tt_scene;
extern TtRing g_s2_tt_scene;
extern TtRing g_s3_tt_scene;
extern TtRing g_s4_tt_scene;
extern char g_msg_op_effect_init[];
extern char g_msg_pc_tidus[];
extern char g_msg_monster2[];
extern char g_msg_monster3[];
extern char g_msg_monster1[];
extern char g_msg_monster5[];
extern char g_msg_monster6[];
extern char g_msg_monster4[];
extern Oef2Hdr g_effect_oef2_data[];
extern u8 g_work_mem[];

extern void effect_debug_error(char *, ...);
extern void timed_effect_ring_init(TtRing *, TtEnt *, s32);
extern struct Chr *AtelGetCharHandleFromBindPC2(s32);

int ss_liki_effect_init(s32 effect_id)
{
    u8 *ppp_heap;
    u8 *ppp_packets;
    u8 *pool_packets;
    u8 *pool_mem;

    effect_debug_log(g_msg_op_effect_init);
    g_effect_id = effect_id;
    g_effect_oef2 = g_effect_oef2_data;

    ppp_heap = g_work_mem;
    ppp_packets = ppp_heap + 0x80000;
    pool_packets = ppp_packets + 0x80000;
    pool_mem = pool_packets + 0x80000;
    g_anim_particle_bufs[0] = (AnimatedParticle *)pool_mem;
    g_anim_particle_bufs[1] = (AnimatedParticle *)(pool_mem + 0x4B00);
    g_ppp_packet_buf = ppp_packets;
    g_anim_particle_packet_buf = pool_packets;
    g_anim_particle_buf = pool_mem;
    g_particle_heap_buf = ppp_heap;

    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);

    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);

    memset(&g_shape_draw_work, 0, sizeof(g_shape_draw_work));
    g_shape_draw_work.draw.flags = 0x80;

    timed_effect_ring_init(&g_s0_tt_scene, g_s0_effect_timeline, 4);
    timed_effect_ring_init(&g_s1_tt_scene, g_s1_effect_timeline, 2);
    timed_effect_ring_init(&g_s2_tt_scene, g_s2_effect_timeline, 2);
    timed_effect_ring_init(&g_s3_tt_scene, g_s3_effect_timeline, 2);
    timed_effect_ring_init(&g_s4_tt_scene, g_s4_effect_timeline, 2);

    if ((g_tidus_chr = AtelGetCharHandleFromBindPC2(0)) == 0) {
        effect_debug_error(g_msg_pc_tidus);
    }
    if ((g_monster2_chr = AtelGetCharHandleFromBindPC2(0x15)) == 0) {
        effect_debug_error(g_msg_monster2);
    }
    if ((g_monster3_chr = AtelGetCharHandleFromBindPC2(0x16)) == 0) {
        effect_debug_error(g_msg_monster3);
    }
    if ((g_monster1_chr = AtelGetCharHandleFromBindPC2(0x14)) == 0) {
        effect_debug_error(g_msg_monster1);
    }
    if ((g_monster5_chr = AtelGetCharHandleFromBindPC2(0x18)) == 0) {
        effect_debug_error(g_msg_monster5);
    }
    if ((g_monster6_chr = AtelGetCharHandleFromBindPC2(0x19)) == 0) {
        effect_debug_error(g_msg_monster6);
    }
    if ((g_monster4_chr = AtelGetCharHandleFromBindPC2(0x17)) == 0) {
        effect_debug_error(g_msg_monster4);
    }
    return 1;
}
