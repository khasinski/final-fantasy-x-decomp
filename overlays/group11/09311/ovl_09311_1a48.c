#include "p8_motion.h"
#include "color_track.h"
#include "p8_particle_setup.h"
#include "ffx/op_timed.h"
#include "vu0.h"
#include "externs.h"

typedef struct {
    int w00;
    int w04;
} Work7F0;

typedef struct {
    u8 pad00[0x40];
    float f40[4];
    float f50[4];
    int w60;
    float f64;
    float f68;
    int w6C;
} OvlWork65C0;

extern u8 D_01B9D100[];
extern u8 D_01B00040[];
extern u8 D_01B00770[];
extern const P8MotCmd D_01B007A0[];
extern Work7F0 D_01B007F0;
extern int D_01B06590;
extern P8Motion D_01B06598;
extern OvlWork65C0 D_01B065C0;
extern ColorTrack D_01B06630;
extern int D_01B06714;
extern int D_01B06718;
extern s32 D_01B06720;
extern P8PppMgr D_01B06728;
extern P8PObj D_01B06770[];
extern void *D_01B069D0;

extern void effect_targets_init_field(int);
extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, float, int, int, void *);
extern float effect_target_get_yaw(int);
extern void effect_color_flash_start(void *, int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void func_01B01D20(P8Task *);
extern void orb_death_main_task(P8Task *);
extern void orb_death_mesh_draw_cb(void *arg0, void *arg1);

int orb_death_scene_init(void)
{
    u_long128 vec;
    u8 *p = D_01B9D100;
    struct Oef2Hdr *res;
    P8PppMgr *mgr;
    P8PObj *ctx;
    float (*trans)[4];
    float *d0;
    OvlWork65C0 *w;
    P8Task *t;

    D_01B069D0 = p;
    D_01B069D4 = p + 0x40000;
    D_01B007F0.w00 = 0x14;
    D_01B007F0.w04 = 0;
    effect_targets_init_field(D_01B06590);

    res = &D_01B0BD20;
    mgr = &D_01B06728;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B069D0, 0x40000);

    ctx = D_01B06770;
    trans = &ctx->trans.f;
    particle_mgr_start(mgr, ctx, 0, 0.55f, 0, 0, 0);
    d0 = *trans;
    effect_target_get_pos(-1, d0, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.f[1] += 35.0f;
    MMI_COPY_VEC_A3(&vec, d0);

    ctx++;
    particle_mgr_start(mgr, ctx, 1, 0.7f, 0xF0, 0, 0);
    d0 = ctx->trans.f;
    {
        float *a1 = d0;
        effect_target_get_pos(-1, a1, 0);
    }
    ctx->rot.v.y = effect_target_get_yaw(-1);
    MMI_COPY_VEC_A3(d0, &vec);

    w = &D_01B065C0;
    effect_target_set_org_mtx(-1, w);
    w->f40[0] = 0.0f;
    w->f40[1] = ctx->rot.v.y;
    w->f40[2] = 0.0f;
    w->f40[3] = 0.0f;
    effect_target_get_pos(-1, w->f50, 0);
    {
        float f64 = 1.0f;
        int w6c = 0x70;
        int c80;
        int c48;
        /* DEBT(REG): Keep cf0 in $7 to avoid an extra move. */
        register int cf0 __asm__("$7");

        w->f64 = f64;
        w->w6C = w6c;
        w->f68 = -1.0f / 90.0f;
        D_01B06630.start[2] = 0xFF;
        D_01B06630.start[1] = 0xFF;
        D_01B06630.start[0] = 0xFF;
        c80 = 0x80;
        D_01B06630.start[3] = c80;
        D_01B06630.end[3] = 0;
        D_01B06630.end[2] = 0;
        D_01B06630.end[1] = 0;
        D_01B06630.end[0] = 0;
        c48 = 0x48;
        D_01B06630.blend = c48;
        w->w60 = 0;
        cf0 = 0xF0;
        D_01B06630.delay = cf0;
        D_01B06630.fix = 0;
    }
    effect_color_flash_start(&D_01B06630, 0x40);

    D_01B06710 = 0.085f;
    D_01B06714 = 0;
    D_01B06718 = 0;
    D_01B0671C = 0;
    D_01B06720 = op_func_after_ot3d_set(orb_death_mesh_draw_cb, 0, 0, 0);
    effect_sound_seq_init(D_01B066D0, res, D_01B00770);
    effect_motion_seq_init(-1, &D_01B06598, D_01B007A0);

    t = effect_task_alloc(func_01B01D20);
    t->group = 1;
    effect_task_enqueue(t);

    t = effect_task_alloc(orb_death_main_task);
    t->group = 2;
    effect_task_enqueue(t);

    return 0;
}
