/* Effect 09342 (Earthquake): the caster plays its motions with one particle part and sound; after 76 frames the
 * screen shakes and every target is thrown into the air for 20 frames. Each target has its own task, which moves it
 * and applies the damage when its hit motions are done. This init also copies the ground around the caster into a
 * model with its own texture. The tasks are in ovl_09342_0ed0.c. */
#include "target_motion.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "p8_particle_setup.h"

#include "vu0.h"

#include "ovl_resident.h"
#include "vu0_overlay.h"

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_particle_prop_ops[];
extern u8 g_caster_sound_cmds[];
extern const P8MotCmd g_caster_motion_cmds[];
extern const P8MotCmd g_target_motion_cmds[];
extern P8Targets g_targets;
extern P8Motion g_caster_motion_seq;
extern BlurTrack g_screen_blur;
extern ParticleShake g_screen_shake;
extern void *g_ground_omd;
extern TargetMotion_09342 g_target_launches[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_caster_particle;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;

extern int yiRectToOMD_maketex(void *mesh, float *min, float *max, int height, unsigned long frame, unsigned long scissor, float scale);
extern void sceVu0DivVectorXYZ(float *, float *, float);

extern void earthquake_crack_main_task(P8Task *);
extern void earthquake_crack_target_launch_task(P8Task *);
extern void earthquake_crack_set_all_draw_situation(int);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_ground_y(int);
extern int effect_target_set_gravity(int, int);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void particle_mgr_init(void *, void *, void *, int);
extern int particle_mgr_start(void *, void *, float, int, int, int, void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);

void earthquake_crack_build_omd(void);

int earthquake_crack_scene_init(void)
{
    float m[16];
    float pos0[4];
    float pos1[4];
    float off[4];
    float vec[4];
    float rot[4];
    float tmp[4];
    float *pos0p;
    u8 *p = g_ovl_buf;
    u8 *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    TargetMotion_09342 *work;
    ParticleShake *shk;
    BlurTrack *f;
    P8Task *t;
    int i;

    g_particle_heap_buf = p;
    g_ppp_packet_buf = p + 0x40000;
    g_ground_omd = p + 0x140000;
    res = g_ovl_res;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_particle_prop_ops, g_particle_heap_buf, 0x40000);

    ctx = &g_caster_particle;
    particle_mgr_start(mgr, ctx, 1.2f, 0, 66, 0, 0);
    effect_target_get_pos(-1, ctx->trans.f, 3);
    ctx->rot.f[1] = effect_target_get_yaw(-1);
    p += 0x240000;
    effect_sound_seq_init(p, res, g_caster_sound_cmds);
    pos0p = pos0;

    ctx->attachment = p;
    MMI_COPY_VEC_A3(pos0p, ctx->trans.f);

    off[0] = 0.0f;
    off[1] = -20.0f;
    off[2] = -24.0f;
    off[3] = 1.0f;

    work = g_target_launches;
    for (i = 0; i < g_targets.count; i++, work++) {
        work->savedState = effect_target_set_gravity(i, 0);
        effect_motion_seq_init(i, &work->motion, g_target_motion_cmds);
        effect_target_get_pos(i, pos1, 3);
        pos0[1] = pos1[1];
        vec3_dir_to_pitch_yaw(rot, pos0p, pos1);
        sceVu0UnitMatrix(m);
        sceVu0RotMatrixY(m, m, rot[1]);
        sceVu0ApplyMatrix(vec, m, off);
        sceVu0AddVector(tmp, pos1, vec);
        sceVu0DivVectorXYZ(tmp, tmp, 20.0f);

        work->velocity.x = vec[0] / 20.0f;
        work->velocity.y = tmp[1] * 2.0f;
        work->velocity.z = vec[2] / 20.0f;
        work->velocity.w = 0.0f;
        work->acceleration.x = 0.0f;
        work->acceleration.y = (tmp[1] * -4.0f) / 20.0f;
        work->acceleration.z = 0.0f;
        work->acceleration.w = 0.0f;
        work->delay = 76;
        work->remaining = 20;
        work->target = i;
        work->done = 0;

        t = effect_task_alloc(earthquake_crack_target_launch_task);
        t->arg.work = work;
        effect_task_enqueue(t);
    }

    shk = &g_screen_shake;
    effect_screen_shake_start(shk, 32);
    shk->curve[0][0] = 4.0f;
    shk->curve[0][1] = 2.0f;
    shk->curve[1][0] = 4.0f;
    shk->curve[1][1] = 2.0f;
    shk->curve[0][2] = 0.0f;
    shk->curve[1][2] = 0.0f;
    shk->flags |= 3;
    shk->delay = 76;
    f = &g_screen_blur;

    f->onFinish = 0;
    f->start = 80;
    f->end = 0;
    f->delay = 71;
    effect_screen_blur_start(f, 80);

    earthquake_crack_build_omd();
    earthquake_crack_set_all_draw_situation(1);
    effect_motion_seq_init(-1, &g_caster_motion_seq, g_caster_motion_cmds);
    t = effect_task_alloc(earthquake_crack_main_task);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void earthquake_crack_build_omd(void)
{
    float m[16];
    float inv[16];
    float pos[4];
    float off[4];
    float v0[4];
    float v1[4];
    P8PObj *ctx = &g_caster_particle;
    int sv;

    sceVu0UnitMatrix(m);
    sceVu0RotMatrix(m, m, ctx->rot.f);
    MMI_COPY_VEC_A3(pos, ctx->trans.f);
    pos[1] = effect_target_get_ground_y(-1);
    off[0] = 1.5f;
    off[1] = 0.0f;
    off[2] = -1.5f;
    off[3] = 1.0f;
    vec3_add_rotated_offset(ctx->rot.f, pos, off);

    OVL_SCALE_XYZ_F(&m[12], pos, 0.1f, sv);

    sceVu0InversMatrix(inv, m);

    v0[0] = -7.9f;
    v0[1] = 0.0f;
    v0[2] = -7.9f;
    v0[3] = 1.0f;
    v1[0] = 7.8f;
    v1[1] = 0.0f;
    v1[2] = 7.8f;
    v1[3] = 1.0f;

    yiRectToOMD(g_ground_omd, 0x100000, 0, 0, inv, v0, v1, 1);
    yiRectToOMD_maketex(g_ground_omd, v0, v1, 256, 0x10401C0UL, 0x00FF000000FF0000UL, 1.0f);
}
