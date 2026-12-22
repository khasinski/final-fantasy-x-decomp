#include "target_motion.h"
#include "blur_track.h"
#include "particle_shake.h"
#include "p8_particle_setup.h"
/* 09342 effect init + shadow setup (1344 B, 2 funcs). */

#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    int pad00;
    int count;
} OvlCount_09342_0990;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_04f0[];
extern const P8MotCmd g_ovl_dat_0520[];
extern const P8MotCmd g_ovl_dat_0540[];
extern OvlCount_09342_0990 g_ovl_dat_0588;
extern P8Motion g_ovl_55f8;
extern BlurTrack g_ovl_5618;
extern ParticleShake g_ovl_5638;
extern void *g_ovl_ptr_5668;
extern TargetMotion_09342 g_ovl_5670[];
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_59b0;
extern void *g_ovl_ptr_5ae0;
extern void *g_ovl_ptr_5ae4;

extern int yiRectToOMD_maketex(void *mesh, float *min, float *max, int height, unsigned long frame, unsigned long scissor, float scale);
extern void sceVu0DivVectorXYZ(float *, float *, float);
extern void sceVu0RotMatrix(float *, float *, float *);

extern void fn_ovl_0ed0(P8Task *);
extern void fn_ovl_0fb0(P8Task *);
extern void fn_ovl_10d0(int);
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

void ovl_09342_0d50(void);

int ovl_09342_0990(void)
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

    g_ovl_ptr_5ae0 = p;
    g_ovl_ptr_5ae4 = p + 0x40000;
    g_ovl_ptr_5668 = p + 0x140000;
    res = g_ovl_res;
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, g_ovl_dat_0040, g_ovl_ptr_5ae0, 0x40000);

    ctx = &g_ovl_59b0;
    particle_mgr_start(mgr, ctx, 1.2f, 0, 66, 0, 0);
    effect_target_get_pos(-1, ctx->trans.f, 3);
    ctx->rot.f[1] = effect_target_get_yaw(-1);
    p += 0x240000;
    effect_sound_seq_init(p, res, g_ovl_dat_04f0);
    pos0p = pos0;

    ctx->attachment = p;
    MMI_COPY_VEC_A3(pos0p, ctx->trans.f);

    off[0] = 0.0f;
    off[1] = -20.0f;
    off[2] = -24.0f;
    off[3] = 1.0f;

    work = g_ovl_5670;
    for (i = 0; i < g_ovl_dat_0588.count; i++, work++) {
        work->savedState = effect_target_set_gravity(i, 0);
        effect_motion_seq_init(i, &work->motion, g_ovl_dat_0540);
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

        t = effect_task_alloc(fn_ovl_0fb0);
        t->arg.work = work;
        effect_task_enqueue(t);
    }

    shk = &g_ovl_5638;
    effect_screen_shake_start(shk, 32);
    shk->curve[0][0] = 4.0f;
    shk->curve[0][1] = 2.0f;
    shk->curve[1][0] = 4.0f;
    shk->curve[1][1] = 2.0f;
    shk->curve[0][2] = 0.0f;
    shk->curve[1][2] = 0.0f;
    shk->flags |= 3;
    shk->delay = 76;
    f = &g_ovl_5618;

    f->onFinish = 0;
    f->start = 80;
    f->end = 0;
    f->delay = 71;
    effect_screen_blur_start(f, 80);

    ovl_09342_0d50();
    fn_ovl_10d0(1);
    effect_motion_seq_init(-1, &g_ovl_55f8, g_ovl_dat_0520);
    t = effect_task_alloc(fn_ovl_0ed0);
    t->group = 2;
    effect_task_enqueue(t);
    return 0;
}

void ovl_09342_0d50(void)
{
    float m[16];
    float inv[16];
    float pos[4];
    float off[4];
    float v0[4];
    float v1[4];
    P8PObj *ctx = &g_ovl_59b0;
    int s;

    sceVu0UnitMatrix(m);
    sceVu0RotMatrix(m, m, ctx->rot.f);
    MMI_COPY_VEC_A3(pos, ctx->trans.f);
    pos[1] = effect_target_get_ground_y(-1);
    off[0] = 1.5f;
    off[1] = 0.0f;
    off[2] = -1.5f;
    off[3] = 1.0f;
    vec3_add_rotated_offset(ctx->rot.f, pos, off);

    {
        int sv;
        float *dst;
        float sc = 0.1f;
        dst = &m[12];
        /* DEBT(ORDER): Keep dst, sc live across this instruction boundary. */
        __asm__ volatile("mfc1     %0, %1\n"
                         "lqc2     $vf1, 0(%2)\n"
                         "qmtc2    %0, $vf2\n"
                         "vmulx.xyz $vf1, $vf1, $vf2x\n"
                         "sqc2     $vf1, 0(%3)"
                         : "=&r"(sv)
                         : "f"(sc), "r"(pos), "r"(dst)
                         : "memory");
    }

    sceVu0InversMatrix(inv, m);

    v0[0] = -7.9f;
    v0[1] = 0.0f;
    v0[2] = -7.9f;
    v0[3] = 1.0f;
    v1[0] = 7.8f;
    v1[1] = 0.0f;
    v1[2] = 7.8f;
    v1[3] = 1.0f;

    yiRectToOMD(g_ovl_ptr_5668, 0x100000, 0, 0, inv, v0, v1, 1);
    yiRectToOMD_maketex(g_ovl_ptr_5668, v0, v1, 256, 0x10401C0UL, 0x00FF000000FF0000UL, 1.0f);
}
