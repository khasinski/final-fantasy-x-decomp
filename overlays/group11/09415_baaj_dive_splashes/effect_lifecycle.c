/* 09415: the sahagins dive. Start of the effect. */
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/animated/animated_particle.h"
#include "shared/task/timed/timed_effect.h"

#include "shared/battle/resident_api.h"
#include "bubble_resources.h"
extern T6_PrOps g_particle_prop_ops;
extern TtEnt g_effect_timeline[];
extern int g_effect_id;
extern struct Chr *g_tidus_chr;
extern void *g_particle_heap_buf;
extern void *g_bubble_particle_mem;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern TtRing g_tt_scene;
extern ShapeDrawWork g_bubble_draw_work;
extern char g_msg_effect_init[];
extern char g_msg_tidus[];
extern char g_msg_monster1[];
extern char g_msg_monster2[];
extern char g_msg_monster3[];
extern char g_msg_effect_close[];
extern u8 g_effect_oef2_data;
extern u8 g_work_mem;

extern int effect_debug_log(char *, ...);
extern void effect_debug_error(char *, ...);
extern void timed_effect_ring_init(TtRing *, TtEnt *, int);
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

int sahagin_dive_effect_init(int effect_id)
{
    effect_debug_log(g_msg_effect_init, g_effect_frame);
    g_effect_id = effect_id;
    g_particle_heap_buf = &g_work_mem;
    g_ppp_packet_buf = (u8 *)g_particle_heap_buf + 0x80000;
    g_shape_packet_buf = (u8 *)g_ppp_packet_buf + 0x80000;
    g_bubble_particle_mem = (u8 *)g_shape_packet_buf + 0x80000;
    g_bubble_particles = g_bubble_particle_mem;
    g_effect_oef2 = &g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 10);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_log(g_msg_tidus);
    }
    g_monster_chrs[0] = AtelGetCharHandleFromBindPC2(20);
    if (g_monster_chrs[0] == 0) {
        effect_debug_error(g_msg_monster1);
    }
    g_monster_chrs[1] = AtelGetCharHandleFromBindPC2(21);
    if (g_monster_chrs[1] == 0) {
        effect_debug_error(g_msg_monster2);
    }
    g_monster_chrs[2] = AtelGetCharHandleFromBindPC2(22);
    if (g_monster_chrs[2] == 0) {
        effect_debug_error(g_msg_monster3);
    }
    memset(&g_bubble_draw_work, 0, sizeof(g_bubble_draw_work));
    g_bubble_draw_work.draw.flags = 0x80;
    return 1;
}

int sahagin_dive_effect_close(void)
{
    effect_debug_log(g_msg_effect_close, g_effect_frame);
    return 1;
}
