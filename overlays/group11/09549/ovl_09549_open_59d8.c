#include "p8_particle_setup.h"
#include "particle_runtime.h"
#include "animated_particle.h"

#include "ovl_resident.h"
#include "externs.h"
extern T6_PrOps g_particle_prop_ops;
extern u8 g_s1_effect_timeline;
extern u8 g_s2_effect_timeline;
extern void *g_particle_heap_buf;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_bubble_shape_anim;
extern ShapeDrawWork g_shape_draw_work;
extern u8 g_bubble_particles;
extern u8 g_bubble_pool;
extern struct Chr *g_monster1_chr;
extern char g_msg_s2_bubble_init[];
extern char g_msg_op_effect_init[];
extern char g_msg_monster1[];
extern u8 g_effect_oef2_data;
extern u8 g_work_mem;

extern void blitzoff_spawn_bubble(void *, void *, void *);
extern int effect_debug_log(char *, ...);
extern void effect_debug_error(char *, ...);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern void *anim_particle_pool_draw(void *, void *, void *, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);
extern void timed_effect_ring_init(void *, void *, int);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern struct Chr *AtelGetCharHandleFromBindPC2(int id);

void blitzoff_bubble_init(void)
{
    effect_debug_log(g_msg_s2_bubble_init);
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 0);
    memset(&g_shape_draw_work, 0, 0x30);
    g_shape_draw_work.draw.flags = 0x80;
    g_shape_draw_work.draw.color.word = 0x80808080;
    anim_particle_pool_init(&g_bubble_pool, &g_bubble_particles, 100);
    anim_particle_pool_set_forces(&g_bubble_pool, 0, 0.100000001f, 0.0f);
}

void blitzoff_bubble_update(void)
{
    float pos[4];

    Ch_ElemGetPos(g_monster1_chr, 0, 0, (struct Vec4 *)pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, pos);
    blitzoff_spawn_bubble(&g_bubble_pool, g_bubble_shape_anim, pos);
    anim_particle_pool_update(&g_bubble_pool);
    g_anim_particle_packet_ptr = anim_particle_pool_draw(&g_bubble_pool, &g_shape_draw_work, g_anim_particle_packet_ptr, 0.0f);
}

int blitzoff_effect_init(void *a0)
{
    effect_debug_log(g_msg_op_effect_init);
    g_particle_heap_buf = &g_work_mem;
    g_ppp_packet_buf = (u8 *)g_particle_heap_buf + 0x80000;
    g_anim_particle_packet_buf = (u8 *)g_ppp_packet_buf + 0x80000;
    g_effect_oef2 = &g_effect_oef2_data;
    g_effect_id = a0;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, &g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(&g_s1_tt_scene, &g_s1_effect_timeline, 1);
    timed_effect_ring_init(&g_s2_tt_scene, &g_s2_effect_timeline, 2);
    g_monster1_chr = AtelGetCharHandleFromBindPC2(0x14);
    if (g_monster1_chr == 0) {
        effect_debug_error(g_msg_monster1);
    }
    g_bubble_shape_anim = op_oef2_a_get(g_effect_oef2, 4, 0);
    memset(&g_shape_draw_work, 0, 0x30);
    g_shape_draw_work.draw.flags = 0x80;
    g_shape_draw_work.draw.color.word = 0x80808080;
    anim_particle_pool_init(&g_bubble_pool, &g_bubble_particles, 100);
    anim_particle_pool_set_forces(&g_bubble_pool, 0, 0.100000001f, 0.0f);
    return 1;
}
