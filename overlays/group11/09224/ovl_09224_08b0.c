#include "p8_motion.h"
#include "flight.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "externs.h"

extern u8 D_01B82540[];
extern u8 *D_01B06320;
extern u8 *D_01B06324;
extern u8 *D_01B06070;
extern u8 D_01B00040[];
extern u8 D_01B05FF0[];
extern u8 D_01B003D8[];
extern Flight D_01B05D50;
extern void water_spurt_trail_cb(Flight *);
extern void water_spurt_impact_cb(Flight *);
extern P8Motion D_01B05D28;
extern const P8MotCmd D_01B00418[];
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
    u8 *s6 = D_01B82540;
    u8 *s2;
    P8PppMgr *s4;
    P8PObj *s0;
    Flight *w;
    ShapeAnimation *tex;
    P8Task *n;

    D_01B06324 = s6 + 0x40000;
    D_01B06070 = s6 + 0x140000;
    D_01B06320 = s6;
    s2 = D_01B0B910;
    s4 = &D_01B06078;
    s4->cfg = P8ParticleConfig(s2, 0);
    particle_mgr_init(s4, D_01B00040, D_01B06320, 0x40000);

    s0 = &D_01B060C0[0];
    particle_mgr_start(s4, s0, 0, 24, 0, 0, 0.03f);
    effect_target_get_pos(-1, &s0->trans.f, 0);
    s0->rot.v.y = effect_target_get_yaw(-1);
    s0->trans.v.y -= 8.0f;
    effect_sound_seq_init(D_01B05FF0, s2, D_01B003D8);
    s0->attachment = D_01B05FF0;

    effect_target_get_pos(0, &v10, 1);
    vec3_dir_to_pitch_yaw(&v00, &s0->trans.f, &v10);
    v00.x = 0.0f;
    v20.x = -0.5f;
    v20.y = 0.0f;
    v20.z = -10.5f;
    vec3_add_rotated_offset(&v00, &s0->trans.f, &v20);

    w = &D_01B05D50;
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

    D_01B06074 = 0;
    effect_motion_seq_init(-1, &D_01B05D28, D_01B00418);
    n = effect_task_alloc(shape_draw_work_reset_packet);
    n->group = 1;
    effect_task_enqueue(n);
    simple_particle_pool_init((FlightParticle *)(s6 + 0x160000), 128);
    n = effect_task_alloc(effect_motion_particles_done_task);
    n->group = 2;
    effect_task_enqueue(n);
    return 0;
}
