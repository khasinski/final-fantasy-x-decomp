#include "p8_particle_setup.h"

typedef struct {
    u8 pad00[0x04];
    s32 w04;
} Cfg3B0;

typedef struct {
    u8 pad00[0x0C];
    s32 w0C;
    u8 pad10[0x0C];
} Entry4B4;

extern u8 D_01B47900[];
extern void *D_01B04B80;
extern void *D_01B04B84;
extern u8 D_01B0B120[];
extern P8PppMgr D_01B041B8;
extern u8 D_01B00040[];
extern Cfg3B0 D_01B003B0;
extern Entry4B4 D_01B004B4[];
extern P8PObj D_01B04200[];
extern u8 particle_apply_damage[];
extern u8 D_01B00360[];
extern void effect_poll_particles_and_terminate(P8Task *);

extern void particle_mgr_init(void *, void *, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, float, s32, void *);
extern void effect_target_get_pos(s32, void *, s32);
extern s32 effect_target_get_chr_id(s32);
extern void effect_sound_seq_init(void *, void *, void *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

s32 blizzard_scene_init(void)
{
    u8 *buf = D_01B47900;
    u8 *p5;
    P8PObj *ctx;
    s32 i, j;
    s32 delay = 0;

    P8PppMgr *m;

    D_01B04B84 = buf + 0x40000;
    D_01B04B80 = buf;
    m = &D_01B041B8;
    m->cfg = P8ParticleConfig(D_01B0B120, 0);
    particle_mgr_init(m, D_01B00040, D_01B04B80, 0x40000);

    ctx = D_01B04200;
    p5 = buf + 0x140000;
    for (i = 0; i < D_01B003B0.w04; i++) {
        Entry4B4 *e = &D_01B004B4[i];
        for (j = 0; j < e->w0C; j++) {
            particle_mgr_start(m, ctx, 0, delay, 0.2f, 18, particle_apply_damage);
            delay += 15;
            effect_target_get_pos(i, ctx->trans.f, 5);
            ctx->param.chr = effect_target_get_chr_id(i);
            effect_sound_seq_init(p5, D_01B0B120, D_01B00360);
            ctx->attachment = p5;
            ctx++;
            p5 += 64;
        }
    }

    effect_task_enqueue(effect_task_alloc(effect_poll_particles_and_terminate));
    return 0;
}
