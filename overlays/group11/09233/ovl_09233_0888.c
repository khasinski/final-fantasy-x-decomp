#include "p8_motion.h"
#include "p8_particle_setup.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float fD0[4];
    float fE0[4];
    u8 padF0[0x20];
    void *f110;
    u8 pad114[0x1C];
} Ovl9233Obj;

typedef struct {
    u8 pad00[0x4];
    int count;
} Ovl9233Info;

extern u8 D_01B88280[];
extern u8 D_01B0AF10[];
extern u8 D_01B00040[];
extern u8 D_01B00400[];
extern const P8MotCmd D_01B00428[];
extern void effect_script_particles_poll(P8Task *);
extern u8 effect_apply_damage_all[];
extern P8Motion D_01B04BB8;
extern Ovl9233Info D_01B00480;
extern Ovl9233Obj D_01B04BE0[];
extern P8PppMgr D_01B05560;
extern Ovl9233Obj D_01B055A0[];
extern void *D_01B05800;
extern void *D_01B05804;

extern void particle_mgr_init(void *, void *, void *, int);
extern void particle_mgr_start(void *, void *, int, int, float, int, void *);
extern void effect_target_get_pos(int, void *, int);
extern float effect_target_get_yaw(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

int sonic_wave_scene_init(void)
{
    float v0[4];
    float v1[4];
    u8 *p = D_01B88280;
    u8 *res = D_01B0AF10;
    P8PppMgr *mgr;
    Ovl9233Obj *ctx;
    u8 *q;
    int i;

    D_01B05800 = p;
    D_01B05804 = p + 0x40000;
    mgr = &D_01B05560;
    mgr->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B05800, 0x40000);
    ctx = D_01B055A0;
    particle_mgr_start(mgr, ctx, 0, 4, 2.0f, 0, 0);
    effect_target_get_pos(-1, ctx->fD0, 1);
    ctx->fC4 = effect_target_get_yaw(-1);
    ctx->fD0[1] -= 3.0f;
    ctx->fE0[2] -= 5.0f;
    q = p + 0x140000;
    effect_sound_seq_init(q, res, D_01B00400);
    ctx->f110 = q;
    effect_target_get_pos(-1, v1, 1);

    ctx = D_01B04BE0;
    for (i = 0; i < D_01B00480.count; i++, ctx++) {
        particle_mgr_start(mgr, ctx, 1, 0x13, 1.5f, 0, effect_apply_damage_all);
        effect_target_get_pos(i, ctx->fD0, 1);
        vec3_dir_to_pitch_yaw(v0, ctx->fD0, v1);
        ctx->fC4 = v0[1];
    }

    effect_motion_seq_init(-1, &D_01B04BB8, D_01B00428);
    effect_task_enqueue(effect_task_alloc(effect_script_particles_poll));
    return 0;
}
