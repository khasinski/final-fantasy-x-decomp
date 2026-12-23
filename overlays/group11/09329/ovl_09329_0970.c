#include "vu0.h"
#include "p8_particle_setup.h"
#include "p8_motion.h"
#include "p8_types.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#ifndef ARG_A2
#define ARG_A2 1
#endif
#ifndef ARG_T0
#define ARG_T0 0
#endif

typedef struct {
    u8 pad00[0x10];
    Vec4 pos;
    u8 pad20[0x240];
    Vec4 pos260;
    u8 pad270[0x10];
    void *cb280;
    void *cb284;
    u8 pad288[0x8];
    s32 w290;
    s32 w294;
    u8 pad298[0x8];
} Work2A0_09329_0970;

extern u8 D_01BA4000[];
extern u8 *D_01B07398;
extern u8 *D_01B0739C;
extern u8 *D_01B07350;
extern u8 D_01B0C690[];
extern P8PppMgr D_01B07358;
extern u8 D_01B00040[];
extern P8PObj D_01B06E50[];
extern float D_01B004C8[];
extern u8 D_01B004E0[];
extern Work2A0_09329_0970 D_01B06540[];
extern P8Motion D_01B07330;
extern const P8MotCmd D_01B004F8[];
extern void shape_draw_work_reset_packet(P8Task *);
extern void effect_script_particles_poll(P8Task *);
extern u8 D_01B071E0[];

extern void particle_mgr_init(void *, void *, void *, s32);
extern float effect_target_get_yaw(s32);
extern void effect_target_get_pos(s32, void *, s32);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void particle_mgr_start(void *, void *, s32, s32, s32, s32, float);
extern void effect_sound_seq_init(void *, void *, void *);
extern void shape_projectile_launch_trail(void *);
extern void doze_ball_impact_cb(void *);
extern void shape_projectile_ground_impact_cb(void *);
extern void effect_motion_seq_init(int, P8Motion *, const P8MotCmd *);
extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void bounce_particle_pool_init(void *, s32);

s32 doze_ball_scene_init(void)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    u8 *mem = D_01BA4000;
    u8 *res;
    float f20;
    P8PObj *s4;
    s32 i;
    s32 s5;
    P8Task *n;
    P8PppMgr *ctx;

    D_01B0739C = mem + 0x40000;
    D_01B07350 = mem + 0x140000;
    res = D_01B0C690;
    D_01B07398 = mem;
    ctx = &D_01B07358;
    ctx->cfg = P8ParticleConfig(res, 0);
    particle_mgr_init(ctx, D_01B00040, D_01B07398, 0x40000);

    f20 = effect_target_get_yaw(-1);
    v10.x = 0.0f;
    v10.y = f20;
    v10.z = 0.0f;
    v10.w = 0.0f;
    v20.x = 0.0f;
    v20.y = 0.0f;
    v20.z = -13.0f;
    v20.w = 1.0f;
    effect_target_get_pos(-1, &v00, 0);
    v00.y -= 40.0f;
    vec3_add_rotated_offset(&v10, &v00, &v20);

    s4 = D_01B06E50;
    particle_mgr_start(ctx, s4, ARG_A2, 4, ARG_T0, 0, 0.12f);
    MMI_COPY_VEC_A3(&s4->trans, &v00);
    {
        s32 r = func_002EFD78() % 5;
        s4->rot.v.y = f20;
        s4->trans.v.y += D_01B004C8[r];
    }
    mem += 0x160000;
    effect_sound_seq_init(mem, res, D_01B004E0);
    s4->attachment = mem;

    {
        Work2A0_09329_0970 *s1 = D_01B06540;
        MMI_COPY_VEC_A3(&s1->pos, &s4->trans);
        effect_target_get_pos(0, &s1->pos260, 1);
        s4++;
        s1->w290 = 4;
        s1->cb284 = doze_ball_impact_cb;
        s1->cb280 = 0;
        s1->w294 = 0;
        s5 = 6;
        shape_projectile_launch_trail(s1);
        s1++;
        for (i = 0; i < 2; i++, s5 += 2, s1++) {
            particle_mgr_start(ctx, s4, ARG_A2, s5, ARG_T0, 0, 0.12f);
            MMI_COPY_VEC_A3(&s4->trans, &v00);
            s4->rot.v.y = f20;
            s4->trans.v.y += D_01B004C8[func_002EFD78() % 5];
            {
                void *p = &s1->pos;
                MMI_COPY_VEC_A3(p, &s4->trans);
            }
            effect_target_get_pos(0, &s1->pos260, 3);
            s4++;
            v20.x = op_random(15.0f);
            v20.y = 10.0f;
            v20.z = 5.0f - op_random_p(40.0f);
            vec3_add_rotated_offset(&v10, &s1->pos260, &v20);
            {
                void (*fn)(void *) = shape_projectile_ground_impact_cb;
                s1->w290 = s5;
                s1->w294 = i;
                s1->cb280 = (void *)fn;
                s1->cb284 = 0;
            }
            shape_projectile_launch_trail(s1);
        }
    }

    effect_motion_seq_init(-1, &D_01B07330, D_01B004F8);
    n = effect_task_alloc(shape_draw_work_reset_packet);
    n->group = 1;
    effect_task_enqueue(n);
    bounce_particle_pool_init(D_01B071E0, 3);
    n = effect_task_alloc(effect_script_particles_poll);
    n->group = 2;
    effect_task_enqueue(n);
    return 0;
}
