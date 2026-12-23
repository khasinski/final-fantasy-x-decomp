#include "p8_motion.h"
#include "p8_particle_setup.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x08];
    float fD0[4];
    u8 padE0[0x24];
    void *w104;
    u8 pad108[0x08];
    void *w110;
    u8 pad114[0x1C];
} Ovl09320Ctx;

typedef struct {
    int w00;
    int cnt;
} OvlTbl538;

typedef struct {
    int w00;
    int w04;
    int w08;
} OvlWork6060;

extern u8 D_01B2C580[];
extern u8 D_01B0B8C0[];
extern u8 D_01B00040[];
extern u8 D_01B004C8[];
extern const P8MotCmd D_01B004E0[];
extern OvlTbl538 D_01B00538;
extern u8 effect_apply_damage_all[];
extern P8Motion D_01B056B8;
extern Ovl09320Ctx D_01B056E0[];
extern OvlWork6060 D_01B06060;
extern int D_01B0606C;
extern P8PppMgr D_01B06070;
extern Ovl09320Ctx D_01B061E0;
extern void *D_01B06310;
extern void *D_01B06314;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, int, void *, float);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void effect_motion_particles_done_task(P8Task *);
extern void sonic_tail_attach_bone77_cb(void);
extern void sonic_tail_strip_fade_task(P8Task *);

int sonic_tail_scene_init(void)
{
    float vec[4];
    u8 *p = D_01B2C580;
    u8 *res = D_01B0B8C0;
    P8PppMgr *mgr;
    Ovl09320Ctx *ctx;
    int i;

    D_01B06310 = p;
    D_01B06314 = p + 0x40000;
    mgr = &D_01B06070;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B06310, 0x40000);
    ctx = &D_01B061E0;
    particle_mgr_start(mgr, ctx, 1, 0x16, 0, 0, 0.15f);
    effect_target_get_pos(-1, ctx->fD0, 0);
    ctx->fC4 = effect_target_get_yaw(-1);
    ctx->w104 = (void *)sonic_tail_attach_bone77_cb;
    p += 0x140000;
    effect_sound_seq_init(p, res, D_01B004C8);
    ctx->w110 = p;

    ctx = D_01B056E0;
    for (i = 0; i < D_01B00538.cnt; i++, ctx++) {
        particle_mgr_start(mgr, ctx, 0, 0x2E, 0, effect_apply_damage_all, 0.1f);
        effect_target_get_pos(i, ctx->fD0, 1);
        vec3_dir_to_pitch_yaw(vec, ctx->fD0, D_01B061E0.fD0);
        ctx->fC4 = vec[1];
    }

    D_01B06060.w00 = 0x16;
    D_01B06060.w04 = 0x18;
    D_01B06060.w08 = 0;
    D_01B0606C = 0;
    effect_motion_seq_init(-1, &D_01B056B8, D_01B004E0);
    effect_task_enqueue(effect_task_alloc(sonic_tail_strip_fade_task));
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_done_task));
    return 0;
}
