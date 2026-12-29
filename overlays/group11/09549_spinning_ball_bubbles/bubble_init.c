/* Effect 09549: event scene with a spinning ball; its log strings name the parts spinball, ballup and bubble. This
 * init loads the particles and sets up two timed lists. Effect flag 0 of the event script runs the spinball
 * particles, flag 1 the ballup particles and bubbles, six new ones per frame around the actor bound to id 20. Flag 2
 * ends both lists, loads other textures and ends the effect. */
/* 09549: start of a blitzball match. Start of the effect and the bubbles around the first monster. */
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/particle/animated/animated_particle.h"
#include "shared/task/timed/timed_effect.h"

#include "shared/battle/resident_api.h"
#include "particle_timelines.h"
#include "ffx/oef2.h"
extern T6_PrOps g_particle_prop_ops;
extern TtEnt g_s1_effect_timeline[];
extern TtEnt g_s2_effect_timeline[];
extern void *g_particle_heap_buf;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_bubble_shape_anim;        /* a ShapeAnimation; with that type the stores change their order */
extern ShapeDrawWork g_shape_draw_work;
extern AnimatedParticle g_bubble_particles[];
extern AnimatedParticlePool g_bubble_pool;
extern struct Chr *g_monster1_chr;
extern char g_msg_s2_bubble_init[];
extern char g_msg_op_effect_init[];
extern char g_msg_monster1[];
extern u8 g_effect_oef2_data;
extern u8 g_work_mem;

extern void blitzoff_spawn_bubble(AnimatedParticlePool *, ShapeAnimation *, struct Vec4 *);
extern int effect_debug_log(char *, ...);
extern void effect_debug_error(char *, ...);
extern void anim_particle_pool_init(AnimatedParticlePool *, AnimatedParticle *, int);
extern void anim_particle_pool_update(AnimatedParticlePool *);
extern void *anim_particle_pool_draw(AnimatedParticlePool *, ShapeDrawParams *, void *, float);
extern void anim_particle_pool_set_forces(AnimatedParticlePool *, float gravity, float drag, float *matrix);
extern void timed_effect_ring_init(TtRing *, TtEnt *, int);
struct Chr;
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

void blitzoff_bubble_init(void)
{
    effect_debug_log(g_msg_s2_bubble_init);
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    memset(&g_shape_draw_work, 0, sizeof(g_shape_draw_work));
    g_shape_draw_work.draw.flags = 0x80;
    g_shape_draw_work.draw.color = 0x80808080;
    anim_particle_pool_init(&g_bubble_pool, g_bubble_particles, 100);
    anim_particle_pool_set_forces(&g_bubble_pool, 0.1f, 0.0f, 0);
}

void blitzoff_bubble_update(void)
{
    struct Vec4 pos;

    Ch_ElemGetPos(g_monster1_chr, 0, 0, &pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, &pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, &pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, &pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, &pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, &pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, &pos);
    anim_particle_pool_update(&g_bubble_pool);
    g_anim_particle_packet_ptr = anim_particle_pool_draw(&g_bubble_pool, &g_shape_draw_work.draw, g_anim_particle_packet_ptr, 0.0f);
}

int blitzoff_effect_init(int eff_id)
{
    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = &g_work_mem;
    g_ppp_packet_buf = (u8 *)g_particle_heap_buf + 0x80000;
    g_anim_particle_packet_buf = (u8 *)g_ppp_packet_buf + 0x80000;
    g_effect_oef2 = &g_effect_oef2_data;
    g_effect_id = eff_id;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(&g_s1_tt_scene, g_s1_effect_timeline, 1);
    timed_effect_ring_init(&g_s2_tt_scene, g_s2_effect_timeline, 2);
    g_monster1_chr = AtelGetCharHandleFromBindPC2(20);
    if (g_monster1_chr == 0) {
        effect_debug_error(g_msg_monster1);
    }
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_MODELS, 0);
    memset(&g_shape_draw_work, 0, sizeof(g_shape_draw_work));
    g_shape_draw_work.draw.flags = 0x80;
    g_shape_draw_work.draw.color = 0x80808080;
    anim_particle_pool_init(&g_bubble_pool, g_bubble_particles, 100);
    anim_particle_pool_set_forces(&g_bubble_pool, 0.1f, 0.0f, 0);
    return 1;
}
