/* Effect 09329 (Doze Ball): the caster throws three balls, two frames apart. The first flies to the target and starts
 * a particle there that applies the damage to all targets; the other two come down on the ground near the target. A
 * ball bounces off after each impact. Blind Ball (09330) and Mute Ball (09331) compile this same source with other
 * particle parts through their own small files in this directory. */
#include "vu0.h"
#include "shared/particle/particle_config.h"
#include "shared/motion/motion_sequence.h"
#include "shared/particle/particle_flight.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
#ifndef ARG_A2
#define ARG_A2 1
#endif
#ifndef ARG_T0
#define ARG_T0 0
#endif

extern u8 g_work_mem[];
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern u8 g_effect_oef2_data[];
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern P8PObj g_launch_particles[];
extern float g_launch_y_offsets[];
extern u8 g_caster_sound_cmds[];
extern Flight g_projectiles[];
extern P8Motion g_caster_motion_seq;
extern const P8MotCmd g_caster_motion_cmds[];
extern u8 g_bounce_particles[];

extern void doze_ball_impact_cb(Flight *);
extern void shape_projectile_ground_impact_cb(Flight *);

s32 doze_ball_scene_init(void)
{
    Vec4 position;
    Vec4 rotation;
    Vec4 offset;
    u8 *mem = g_work_mem;
    u8 *res;
    float yaw;
    P8PObj *launch;
    s32 i;
    s32 delay;
    P8Task *task;
    P8PppMgr *manager;

    g_ppp_packet_buf = mem + 0x40000;
    g_shape_packet_buf = mem + 0x140000;
    res = g_effect_oef2_data;
    g_particle_heap_buf = mem;
    manager = &g_particle_mgr;
    manager->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(manager, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    yaw = effect_target_get_yaw(-1);
    rotation.x = 0.0f;
    rotation.y = yaw;
    rotation.z = 0.0f;
    rotation.w = 0.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -13.0f;
    offset.w = 1.0f;
    effect_target_get_pos(-1, &position, 0);
    position.y -= 40.0f;
    vec3_add_rotated_offset(&rotation, &position, &offset);

    launch = g_launch_particles;
    particle_mgr_start(manager, launch, ARG_A2, 0.12f, 4, ARG_T0, 0);
    MMI_COPY_VEC_A3(&launch->trans, &position);
    {
        s32 r = rand() % 5;
        launch->rot.v.y = yaw;
        launch->trans.v.y += g_launch_y_offsets[r];
    }
    mem += 0x160000;
    effect_sound_seq_init(mem, res, g_caster_sound_cmds);
    launch->attachment = mem;

    {
        Flight *ball = g_projectiles;
        MMI_COPY_VEC_A3(&ball->pos, &launch->trans);
        effect_target_get_pos(0, &ball->target, 1);
        launch++;
        ball->delay = 4;
        ball->cbHit = doze_ball_impact_cb;
        ball->cbMove = 0;
        ball->index = 0;
        delay = 6;
        shape_projectile_launch_trail(ball);
        ball++;
        for (i = 0; i < 2; i++, delay += 2, ball++) {
            particle_mgr_start(manager, launch, ARG_A2, 0.12f, delay, ARG_T0, 0);
            MMI_COPY_VEC_A3(&launch->trans, &position);
            launch->rot.v.y = yaw;
            launch->trans.v.y += g_launch_y_offsets[rand() % 5];
            {
                void *p = &ball->pos;
                MMI_COPY_VEC_A3(p, &launch->trans);
            }
            effect_target_get_pos(0, &ball->target, 3);
            launch++;
            offset.x = op_random(15.0f);
            offset.y = 10.0f;
            offset.z = 5.0f - op_random_p(40.0f);
            vec3_add_rotated_offset(&rotation, &ball->target, &offset);
            {
                void (*fn)(Flight *) = shape_projectile_ground_impact_cb;
                ball->delay = delay;
                ball->index = i;
                ball->cbMove = fn;
                ball->cbHit = 0;
            }
            shape_projectile_launch_trail(ball);
        }
    }

    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    task = effect_task_alloc(shape_draw_work_reset_packet);
    task->group = 1;
    effect_task_enqueue(task);
    bounce_particle_pool_init(g_bounce_particles, 3);
    task = effect_task_alloc(effect_script_particles_poll);
    task->group = 2;
    effect_task_enqueue(task);
    return 0;
}
