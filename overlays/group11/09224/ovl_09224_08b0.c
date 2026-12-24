/* Effect 09224 (Water Spurt): Init of the scene. It starts a particle and the motions of the caster, and after 28
 * frames a shape with a trail flies from the caster to the first target. On its way it leaves small fading shapes
 * behind; on arrival a particle starts at the target and the damage is applied (ovl_09224_0c48.c). The flight itself
 * is in ovl_09224_01b05a10.c. */
#include "p8_motion.h"
#include "flight.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "externs.h"

extern u8 g_work_mem[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_seq[];
extern u8 g_caster_sound_cmds[];
extern Flight g_water_projectile;
extern void water_spurt_trail_cb(Flight *);
extern void water_spurt_impact_cb(Flight *);
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_motion_particles_done_task(P8Task *);

extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_target_get_pos(s32, void *, s32);
extern float effect_target_get_yaw(s32);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void animated_trail_init(AnimatedTrail *, ShapeAnimation *, EffectVec *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void simple_particle_pool_init(FlightParticle *, s32);

s32 water_spurt_scene_init(void)
{
    EffectVec v00;
    EffectVec v10;
    EffectVec v20;
    u8 *s6 = g_work_mem;
    u8 *s2;
    P8PppMgr *s4;
    P8PObj *s0;
    Flight *w;
    ShapeAnimation *tex;
    P8Task *n;

    g_ppp_packet_buf = s6 + 0x40000;
    g_shape_packet_buf = s6 + 0x140000;
    g_particle_heap_buf = s6;
    s2 = g_effect_oef2_data;
    s4 = &g_particle_mgr;
    s4->cfg = P8ParticleConfig(s2, 0);
    particle_mgr_init(s4, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    s0 = &g_particles[0];
    particle_mgr_start(s4, s0, 0, 24, 0, 0, 0.03f);
    effect_target_get_pos(-1, &s0->trans.f, 0);
    s0->rot.v.y = effect_target_get_yaw(-1);
    s0->trans.v.y -= 8.0f;
    effect_sound_seq_init(g_caster_sound_seq, s2, g_caster_sound_cmds);
    s0->attachment = g_caster_sound_seq;

    effect_target_get_pos(0, &v10, 1);
    vec3_dir_to_pitch_yaw(&v00, &s0->trans.f, &v10);
    v00.x = 0.0f;
    v20.x = -0.5f;
    v20.y = 0.0f;
    v20.z = -10.5f;
    vec3_add_rotated_offset(&v00, &s0->trans.f, &v20);

    w = &g_water_projectile;
    {
        EffectVec *pos = &w->pos;
        MMI_COPY_VEC_A3(pos, &s0->trans.f);
        MMI_COPY_VEC_A3(&w->target, &v10);
        w->flags = 1;
        w->cbMove = water_spurt_trail_cb;
        w->cbHit = water_spurt_impact_cb;
        w->delay = 28;
        w->index = 0;
        tex = *particle_mgr_get_shape_anim(s4, 0);
        shape_player_init(&w->animation, tex);
        w->flags = 1;
        w->color.packed = 0x80808080;
        w->scale = 0.05f;
        w->trailScale = 0.05f;
        animated_trail_init(&w->trail, tex, pos);
    }
    w->trail.steps = 64;
    w->trail.spacing = 0.8f;
    w->trail.startColor.rgba[3] = 96;
    w->trail.endScale = 0.1f;
    shape_projectile_start(w, 8.0f);

    g_finish_allowed = 0;
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    n = effect_task_alloc(shape_draw_work_reset_packet);
    n->group = 1;
    effect_task_enqueue(n);
    simple_particle_pool_init((FlightParticle *)(s6 + 0x160000), 128);
    n = effect_task_alloc(effect_motion_particles_done_task);
    n->group = 2;
    effect_task_enqueue(n);
    return 0;
}
