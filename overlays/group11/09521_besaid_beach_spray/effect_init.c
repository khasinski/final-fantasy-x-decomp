/* Effect 09521: init of the water splashes around Tidus in a scene that an ATEL event script controls; no battle
 * command uses it. There are five timelines: bubbles, small splashes, head splash, jump splash with droplets, and
 * kick splash. Effect flags 1 to 5 of the script let them run (update in timed_scene_update.c); the end of the fifth or
 * flag 6 ends the effect. The splashes themselves are in droplet_spawn.c and kick.c. */
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "splash_resources.h"
#include "ffx/oef2.h"

extern T6_PrOps g_particle_prop_ops[];
extern u8 g_s1_effect_timeline[];
extern u8 g_s2_effect_timeline[];
extern u8 g_s3_effect_timeline[];
extern u8 g_s4_effect_timeline[];
extern u8 g_s5_effect_timeline[];
extern void *g_particle_heap_buf;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern AnimatedParticle g_splash_particles[2][250];
extern struct Chr *g_monster1_chr;

extern char g_msg_op_effect_init[];
extern char g_msg_pc_tidus[];
extern char g_msg_monster1[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

void effect_debug_error(char *, ...);
void timed_effect_ring_init(void *, void *, int);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr *AtelGetCharHandleFromBindPC2(int id);

int besaid_splash_emit_ball_spray(void)
{
    float v[4];
    int i;

    Ch_ElemGetPos(g_monster1_chr, 0, 0, (struct Vec4 *)v);
    for (i = 0; i < 83; i++) {
        besaid_splash_spawn_ball_spray(&g_splash_particle_pools[1], g_splash_shape_anim, v);
    }
    return 1;
}

int besaid_splash_effect_init(int effect_id)
{
    u8 *mem = g_work_mem;
    int i;

    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x80000;
    g_anim_particle_packet_buf = (u8 *)g_ppp_packet_buf + 0x80000;
    effect_debug_log(g_msg_op_effect_init);
    g_effect_id = effect_id;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(g_s1_tt_scene, g_s1_effect_timeline, 1);
    timed_effect_ring_init(g_s2_tt_scene, g_s2_effect_timeline, 2);
    timed_effect_ring_init(g_s3_tt_scene, g_s3_effect_timeline, 2);
    timed_effect_ring_init(g_s4_tt_scene, g_s4_effect_timeline, 2);
    timed_effect_ring_init(g_s5_tt_scene, g_s5_effect_timeline, 1);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_pc_tidus);
    }
    g_monster1_chr = AtelGetCharHandleFromBindPC2(0x14);
    if (g_monster1_chr == 0) {
        effect_debug_error(g_msg_monster1);
    }
    g_splash_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    memset(&g_shape_draw_work, 0, sizeof(g_shape_draw_work));
    g_shape_draw_work.draw.flags = 0x80;
    g_shape_draw_work.draw.color = 0x80808080;
    for (i = 0; i < 2; i++) {
        anim_particle_pool_init(&g_splash_particle_pools[i], g_splash_particles[i], 250);
        anim_particle_pool_set_forces(&g_splash_particle_pools[i], 0.1f, 0.0f, 0);
    }
    anim_particle_pool_set_forces(&g_splash_particle_pools[1], 0.0f, 0.0f, 0);
    return 1;
}
