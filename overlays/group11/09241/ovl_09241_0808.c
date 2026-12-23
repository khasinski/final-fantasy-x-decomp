#include "p8_particle_setup.h"

typedef struct Cfg3C0 {
    s32 w00;
    s32 w04;
} Cfg3C0;

extern u8 D_01B00040[];
extern Cfg3C0 D_01B003C0;
extern void effect_poll_particles_and_terminate(P8Task *);
extern u8 reappear_show_caster_cb[];
extern s32 D_01B04110;
extern P8PppMgr D_01B04118;
extern P8PObj D_01B04160;
extern u8 *D_01B04290;
extern u8 *D_01B04294;
extern u8 D_01B09510[];
extern u8 D_01B81A40[];

void effect_targets_init_field(s32 a0);
void particle_mgr_init(P8PppMgr *sys, void *a1, void *a2, u32 a3);
void particle_mgr_start(P8PppMgr *sys, P8PObj *obj, s32 a2, s32 a3, float f0, s32 t0, void *t1);
void effect_target_get_pos(s32 a0, float *pos, s32 a2);
float effect_target_get_yaw(s32 a0);
void effect_target_set_visible(s32 a0, s32 a1);
P8Task *effect_task_alloc(P8TaskFn);
void effect_task_enqueue(P8Task *);

s32 reappear_scene_init(void)
{
    u8 *p = D_01B81A40;
    P8PppMgr *mgr;
    P8PObj *ctx;

    D_01B04290 = p;
    D_01B04294 = p + 0x40000;
    D_01B003C0.w00 = 0x14;
    D_01B003C0.w04 = 0;
    effect_targets_init_field(D_01B04110);

    mgr = &D_01B04118;
    mgr->cfg = P8ParticleConfig(D_01B09510, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B04290, 0x40000);
    ctx = &D_01B04160;
    particle_mgr_start(mgr, ctx, 0, 0, 0.04f, 0x96, reappear_show_caster_cb);
    effect_target_get_pos(-1, ctx->trans.f, 0);
    ctx->rot.v.y = effect_target_get_yaw(-1);
    ctx->trans.f[1] -= 0.5f;
    effect_target_set_visible(-1, 0);

    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
