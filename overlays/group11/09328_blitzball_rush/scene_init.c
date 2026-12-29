/* Effect 09328 (Blitzball Rush): the caster throws a quick series of balls. The init launches 14 balls that miss and
 * spread out in front of the caster, and one ball per hit at targets drawn at random. A ball that reaches its target
 * starts a particle that applies damage to this target; the others start one where they touch the ground. After each
 * impact a ball bounces off and fades (shared/particle/projectile/projectile_bounce.c, shared with Doze Ball). */
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_flight.h"
#include "shared/particle/bounce_particle.h"
#include "shared/particle/particle_config.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "resources.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"

extern u8 g_work_mem[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern float g_launch_y_offsets[];
extern P8Targets g_targets;
extern u8 g_caster_sound_cmds[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];

extern void blitzball_rush_main_task(P8Task *);
extern void blitzball_rush_ground_hit_cb(Flight *);
extern void blitzball_rush_target_hit_cb(Flight *);

s32 blitzball_rush_scene_init(void)
{
    float m00[16];
    float m40[16];
    float v80[4];
    float v90[4];
    float vA0[4];
    float vB0[4];
    s8 arrC0[16];
    u8 *p = g_work_mem;
    Flight *s1;
    float fs0f;
    float fs0;
    s32 s2;
    s32 s3 = 20;
    s32 s4 = 0;
    P8PObj *particle;
    P8Task *t;
    P8PppMgr *mgr;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);
    particle_obj_pool_init(p + 0x164980, 0x80);

    s1 = (Flight *)(p + 0x160A80);
    v80[0] = 0.0f;
    v80[1] = 0.0f;
    v80[2] = -150.0f;
    v80[3] = 1.0f;

    fs0f = effect_target_get_yaw(-1);
    fs0 = wrapped_angle(fs0f - 0.7853982f);

    sceVu0UnitMatrix(m40);
    vA0[0] = 0.0f;
    vA0[1] = fs0f;
    vA0[2] = 0.0f;
    vA0[3] = 0.0f;
    vB0[0] = 0.0f;
    vB0[1] = 0.0f;
    vB0[2] = -13.0f;
    vB0[3] = 1.0f;

    effect_target_get_pos(-1, v90, 0);
    v90[1] -= 41.0f;
    vec3_add_rotated_offset(vA0, v90, vB0);

    for (s2 = 0; s2 < 14; s2++) {
        particle = particle_obj_pool_alloc();
        if (particle == 0) {
            break;
        }
        particle_mgr_start(mgr, particle, 1, 0.12f, s3, 0, 0);
        copy_vec(particle->trans.f, v90);
        particle->rot.v.y = fs0f;
        particle->trans.f[1] += g_launch_y_offsets[s4];
        copy_vec(&s1->pos, particle->trans.f);
        v80[1] = 60.0f - op_random_p(50.0f);
        sceVu0RotMatrixY(m00, m40, wrapped_angle(fs0 + op_random_p(1.5707964f)));
        s4++;
        sceVu0ApplyMatrix(&s1->target, m00, v80);
        s1->delay = s3;
        s1->index = s2;
        s1->cbHit = 0;
        s1->cbMove = blitzball_rush_ground_hit_cb;
        shape_projectile_launch_trail(s1);
        s3 += 3;
        s1++;
        if (s4 >= 5) {
            s4 = 0;
        }
    }

    effect_targets_pick_weighted_hits(arrC0);
    s3 = 23;
    s1 = (Flight *)(p + 0x162F40);
    for (s2 = 0; s2 < g_targets.total; s2++) {
        s32 id = arrC0[s2];
        copy_vec(&s1->pos, v90);
        s1->pos.y += g_launch_y_offsets[rand() % 5];
        effect_target_get_pos(id, &s1->target, 1);
        s1->target.x += op_random(1.0f);
        s1->target.y += op_random(4.0f);
        s1->target.z += op_random(1.0f);
        s1->delay = s3;
        s1->index = id;
        s1->cbMove = 0;
        s1->cbHit = blitzball_rush_target_hit_cb;
        shape_projectile_launch_trail(s1);
        s1++;
        s3 += 2 + rand() % 3;
    }

    effect_sound_seq_init(g_caster_sound_seq, g_effect_oef2_data, g_caster_sound_cmds);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);
    bounce_particle_pool_init((BounceParticle *)(p + 0x160000), 0x18);
    t = effect_task_alloc(blitzball_rush_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}
