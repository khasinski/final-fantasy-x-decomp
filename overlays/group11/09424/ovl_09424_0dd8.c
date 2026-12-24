#include "common.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    u8 padC8[0x8];
    Vec4 vecD0;
    u8 padE0[0x280];
    Vec4 vec360;
    u8 pad370[0x10];
    void *p380;
    s32 w384;
    s32 w388;
    u8 pad38C[0x8];
    s32 w394;
    u8 pad398[0x4];
    u16 h39C;
    u8 pad39E[0x2];
    u8 sub3A0[0xC0];
    float f460;
    float f464;
    u8 pad468[0x8];
    Vec4 vec470;
    u8 pad480[0x50];
    s32 w4D0;
} Work4E0;


typedef struct {
    u8 pad00[0x14];
    Work4E0 *p14;
} TaskDD8;

extern u8 desperado_blur_shake_reset[];

extern void particle_mgr_start(void *, void *, s32, s32, s32, void *, float);
extern float vec3_distance(void *, void *);
extern float effect_target_get_ground_y(s32);
extern void particle_projectile_start(void *, s32, float);
extern void effect_task_free(void *);

void desperado_shot_task(TaskDD8 *a0)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Work4E0 *s5 = a0->p14;
    u8 *s2;
    Work4E0 *s4;
    Vec4 *pD0;
    Vec4 *p360;
    s32 s0;
    float ang;

    if (s5->w4D0 > 0) {
        s5->w4D0--;
        return;
    }

    s2 = g_particle_mgr;
    s4 = s5;
    particle_mgr_start(s2, s4, 1, 0, 0, 0, 0.1f);
    pD0 = &s4->vecD0;
    desperado_get_muzzle_pos(pD0);
    {
        Vec4 *p10 = &v10;
        MMI_COPY_VEC_A3(p10, pD0);
        effect_target_get_pos(0, &v20, 0);
        v10.y = 0.0f;
        v20.y = 0.0f;
        p360 = &s4->vec360;
        v00.x = vec3_distance(p10, &v20) * 1000.0f + 1000.0f;
    }
    v00.x += op_random(500.0f);
    v00.y = 0.0f;
    v00.z = 0.0f;
    v00.w = 1.0f;
    effect_target_get_bone_pos(-1, 6, &v00, p360);
    s4->vec360.y = effect_target_get_ground_y(-1) - 15.0f;
    s4->vec360.y += op_random(2.0f);
    s4->vec360.w = 1.0f;
    s4->p380 = s2;
    s4->w384 = 0;
    s4->w388 = 0;
    s4->w394 = 0;
    s4->h39C = 0;
    particle_projectile_start(s4, 1, 6.0f);

    s4 = (Work4E0 *)((u8 *)s4 + 0x3A0);
    s0 = (s32)(vec3_distance(pD0, p360) / 6.0f);
    {
        float rate = (op_random_p(0.25f) + 0.75f) * 0.1f;
        particle_mgr_start(s2, s4, 3, s0, 0, desperado_blur_shake_reset, rate);
    }
    MMI_COPY_VEC_A3(&s4->vecD0, &s5->vec360);

    ang = s5->fC0 + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s4->fC0 = ang;

    ang = s5->fC4 + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    s4->fC4 = ang;

    effect_task_free(a0);
}
