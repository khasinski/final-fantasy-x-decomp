#include "p8_motion.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x04];
    s32 w04;
} Cfg4D8;

typedef struct {
    u8 pad00[0x40];
} Sub40_09291_08d0;

extern u8 D_01B6B180[];
extern void *D_01B06918;
extern void *D_01B0691C;
extern u8 D_01B0BEC0[];
extern P8PppMgr D_01B068D8;
extern u8 D_01B00040[];
extern Cfg4D8 D_01B004D8;
extern P8PObj D_01B04E90[][6];
extern u8 particle_apply_hit_motion_only[];
extern Sub40_09291_08d0 D_01B06450[][6];
extern u8 D_01B00468[];
extern s32 D_01B068D0;
extern P8SoundFollower D_01B063F0;
extern u8 D_01B00450[];
extern P8Motion D_01B04E68;
extern const P8MotCmd D_01B00480[];
extern void effect_motion_particles_damage_on_end_task(P8Task *);

extern double sqrt(double);
extern void particle_mgr_init(void *, void *, void *, s32);
extern void effect_target_get_pos(s32, void *, s32);
extern void particle_mgr_start(void *, void *, s32, s32, float, s32, void *);
extern s32 effect_target_get_chr_id(s32);
extern void effect_sound_seq_init(void *, void *, void *);
extern void effect_sound_follower_start(P8SoundFollower *, void *, void *, s32);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);

s32 hundred_thorns_scene_init(void)
{
    float v0[4];
    float v1[4];
    /* DEBT(REG): Keep p in $2 to avoid an extra move. */
    register u8 *p __asm__("$2") = D_01B6B180;
    P8PppMgr *mgr = &D_01B068D8;
    s32 i, j;

    D_01B06918 = p;
    {
        /* DEBT(REG): Keep end in $3 to avoid an extra move. */
        register u8 *end __asm__("$3") = p + 0x40000;
        D_01B0691C = end;
    }
    mgr->cfg = P8ParticleConfig(D_01B0BEC0, 0);
    particle_mgr_init(mgr, D_01B00040, D_01B06918, 0x40000);

    effect_target_get_pos(-1, v0, 0);
    for (i = 0; i < D_01B004D8.w04; i++) {
        s32 delay = 92;

        effect_target_get_pos(i, v1, 0);
        v1[0] -= v0[0];
        v1[2] -= v0[2];
        if ((float)sqrt((double)(v1[0] * v1[0] + v1[2] * v1[2])) > 100.0f) {
            delay = 84;
        }
        for (j = 0; j < 6; j++) {
            P8PObj *ctx = &D_01B04E90[i][j];
            Sub40_09291_08d0 *sub;

            particle_mgr_start(mgr, ctx, 0, delay, 0.3f, 0, particle_apply_hit_motion_only);
            effect_target_get_pos(i, ctx->trans.f, 1);
            ctx->rot.v.x += 0.34906587f;
            ctx->trans.f[0] += op_random(5.0f);
            ctx->trans.f[1] += op_random(5.0f);
            ctx->trans.f[2] += op_random(5.0f);
            ctx->param.chr = effect_target_get_chr_id(i);
            sub = &D_01B06450[i][j];
            effect_sound_seq_init(sub, D_01B0BEC0, D_01B00468);
            ctx->attachment = sub;
            delay += 8 + (func_002EFD78() % 4);
        }
    }

    D_01B068D0 = 0;
    effect_sound_follower_start(&D_01B063F0, D_01B0BEC0, D_01B00450, 1);
    D_01B063F0.target = -1;
    effect_motion_seq_init(-1, &D_01B04E68, D_01B00480);
    effect_task_enqueue(effect_task_alloc(effect_motion_particles_damage_on_end_task));
    return 0;
}
