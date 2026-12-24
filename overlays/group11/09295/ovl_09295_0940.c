/* Effect 09295 (Thwack): The caster rushes to the middle of the targets with dust and debris on its way, and all
 * targets take the damage. Each target is then thrown off its place on a curve of its own, turning over in the air,
 * and is hidden when the scene ends. The screen blurs from the moment of the damage. */
#include "motion_path.h"
#include "bounce_particle.h"
#include "p8_character_path.h"
#include "blur_track.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

#include "ovl_resident.h"
#include "externs.h"
static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_VEC_A3(dst, src);
}

extern u8 g_work_mem[];
extern void *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern u8 *g_shape_packet_buf;
extern P8PppMgr g_particle_mgr;
extern u8 g_particle_prop_ops[];
extern P8PObj g_target_center_particle;
extern P8CharacterPath g_caster_path;
extern s32 g_targets[];
extern P8PObj g_hit_particles[];
extern MotionPath9295 g_target_paths[];
extern P8SoundFollower g_caster_sound_follower;
extern BlurTrack g_screen_blur;
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_target_motion_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_targets_get_center_pos(void *);
extern P8PObj *particle_mgr_start(void *, void *, s32, s32, s32, void *, float);
extern float effect_target_get_yaw(s32);
extern void effect_chr_path_start(P8CharacterPath *, s32, float *, s32, float, float, float);
extern void effect_motion_seq_init(s32, P8Motion *, const P8MotCmd *);
extern void effect_target_get_pos(s32, void *, s32);
extern void effect_target_set_org_mtx(s32, void *);
extern void effect_target_make_scale_rot_mtx(s32, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, s32);
extern void simple_particle_pool_init(void *, s32);
extern P8Task *bounce_particle_pool_init(BounceParticle *, s32);
extern void effect_screen_blur_start(BlurTrack *, s32);
extern void shape_draw_work_reset_packet(P8Task *);
extern void thwack_launch_main_task(P8Task *);
extern void thwack_launch_path_task(P8Task *);
extern void thwack_launch_debris_cb(P8CharacterPath *);
extern void effect_apply_damage_all_no_motion(void);

s32 thwack_launch_scene_init(void)
{
    float v00[4];
    u8 *p = g_work_mem;
    s32 i;
    P8PObj *e;
    MotionPath9295 *s3;
    P8Task *t;
    P8PppMgr *mgr;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_shape_packet_buf = p + 0x140000;
    mgr = &g_particle_mgr;
    mgr->cfg = P8ParticleConfig(&g_effect_oef2_data, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    effect_targets_get_center_pos(v00);
    {
        P8PObj *e0 = &g_target_center_particle;
        float *dst;
        particle_mgr_start(mgr, e0, 1, 0x1D, 0, 0, 0.5f);
        dst = e0->trans.f;
        MMI_COPY_VEC_A3(dst, v00);
        e0->trans.f[1] -= 4.0f;
        e0->rot.v.y = effect_target_get_yaw(-1);
    }

    {
        P8CharacterPath *o = &g_caster_path;
        effect_chr_path_start(o, -1, v00, 0x1E, 0.02f, 0.03f, 0.99f);
        effect_motion_seq_init(-1, &o->motion, g_caster_motion_cmds);
        o->delay = 0xE;
        o->onStep = thwack_launch_debris_cb;
        o->flags |= P8_PATH_RUN_SEQUENCE_DURING_DELAY;
    }

    e = g_hit_particles;
    s3 = g_target_paths;
    for (i = 0; i < g_targets[1]; i++, s3++) {
        particle_mgr_start(mgr, e, 0, 0x25, 0, (void *)effect_apply_damage_all_no_motion, 0.3f);
        effect_target_get_pos(i, e->trans.f, 1);
        e->rot.v.y = effect_target_get_yaw(i);
        effect_target_set_org_mtx(i, s3->transform);
        e++;
        s3->rotation[0] = 0.0f;
        s3->rotation[1] = effect_target_get_yaw(i);
        s3->rotation[2] = 0.0f;
        s3->rotation[3] = 0.0f;
        effect_target_make_scale_rot_mtx(i, s3->transform, s3->rotation);
        effect_target_get_pos(i, s3->position, 0);
        copy_vec(s3->origin, s3->position);
        s3->control[0][0] = s3->control[0][1] = s3->control[0][2] = 0.0f;
        v00[0] = op_random(20.0f);
        v00[1] = 0.0f;
        v00[2] = op_random_p(30.0f) + 60.0f;
        copy_vec(s3->control[1], s3->control[0]);
        vec3_add_rotated_offset(s3->rotation, s3->control[1], v00);
        s3->control[1][1] -= op_random(20.0f) + 90.0f;
        v00[2] += v00[2] * 0.6f;
        copy_vec(s3->control[2], s3->control[0]);
        vec3_add_rotated_offset(s3->rotation, s3->control[2], v00);
        copy_vec(s3->control[3], s3->control[0]);
        vec3_add_rotated_offset(s3->rotation, s3->control[3], v00);
        s3->control[3][1] += 400.0f;
        s3->delay = 0x25;
        s3->remaining = 0x32;
        s3->progress = 0.0f;
        s3->increment = 0.02f;
        s3->angularVelocity = op_random_p(1.0f) * -0.17453294f + -0.10471976f;
        s3->target = i;
        s3->done = 0;
        effect_motion_seq_init(i, &s3->motion, g_target_motion_cmds);
        t = effect_task_alloc(thwack_launch_path_task);
        t->arg.work = s3;
        t->group = 1;
        effect_task_enqueue(t);
    }

    {
        P8SoundFollower *o = &g_caster_sound_follower;
        effect_sound_follower_start(o, &g_effect_oef2_data, g_caster_sound_cmds, 1);
        o->target = -1;
    }

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    simple_particle_pool_init(p + 0x160000, 0x100);
    bounce_particle_pool_init((BounceParticle *)(p + 0x166000), 0x80);

    {
        BlurTrack *o = &g_screen_blur;
        o->onFinish = 0;
        o->start = 0x3C;
        o->end = 0;
        o->delay = 0x25;
        effect_screen_blur_start(o, 0x3C);
    }

    t = effect_task_alloc(thwack_launch_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
