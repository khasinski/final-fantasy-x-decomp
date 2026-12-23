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

extern u8 D_01B90BC0[];
extern void *D_01B088B0;
extern u8 *D_01B088B4;
extern u8 *D_01B084D0;
extern P8PppMgr D_01B084D8;
extern u8 D_01B00040[];
extern P8PObj D_01B08520;
extern P8CharacterPath D_01B06D10;
extern s32 D_01B00510[];
extern P8PObj D_01B07AD0[];
extern MotionPath9295 D_01B073D0[];
extern P8SoundFollower D_01B08470;
extern BlurTrack D_01B08450;
extern u8 D_01B00450[];
extern const P8MotCmd D_01B00490[];
extern const P8MotCmd D_01B004A0[];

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
    u8 *p = D_01B90BC0;
    s32 i;
    P8PObj *e;
    MotionPath9295 *s3;
    P8Task *t;
    P8PppMgr *mgr;

    D_01B088B0 = p;
    D_01B088B4 = p + 0x40000;
    D_01B084D0 = p + 0x140000;
    mgr = &D_01B084D8;
    mgr->cfg = P8ParticleConfig(&D_01B0DC20, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B088B0, 0x40000);

    effect_targets_get_center_pos(v00);
    {
        P8PObj *e0 = &D_01B08520;
        float *dst;
        particle_mgr_start(mgr, e0, 1, 0x1D, 0, 0, 0.5f);
        dst = e0->trans.f;
        MMI_COPY_VEC_A3(dst, v00);
        e0->trans.f[1] -= 4.0f;
        e0->rot.v.y = effect_target_get_yaw(-1);
    }

    {
        P8CharacterPath *o = &D_01B06D10;
        effect_chr_path_start(o, -1, v00, 0x1E, 0.02f, 0.03f, 0.99f);
        effect_motion_seq_init(-1, &o->motion, D_01B004A0);
        o->delay = 0xE;
        o->onStep = thwack_launch_debris_cb;
        o->flags |= P8_PATH_RUN_SEQUENCE_DURING_DELAY;
    }

    e = D_01B07AD0;
    s3 = D_01B073D0;
    for (i = 0; i < D_01B00510[1]; i++, s3++) {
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
        effect_motion_seq_init(i, &s3->motion, D_01B00490);
        t = effect_task_alloc(thwack_launch_path_task);
        t->arg.work = s3;
        t->group = 1;
        effect_task_enqueue(t);
    }

    {
        P8SoundFollower *o = &D_01B08470;
        effect_sound_follower_start(o, &D_01B0DC20, D_01B00450, 1);
        o->target = -1;
    }

    t = effect_task_alloc(shape_draw_work_reset_packet);
    t->group = 1;
    effect_task_enqueue(t);

    simple_particle_pool_init(p + 0x160000, 0x100);
    bounce_particle_pool_init((BounceParticle *)(p + 0x166000), 0x80);

    {
        BlurTrack *o = &D_01B08450;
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
