#include "common.h"

#include "ovl_resident.h"
extern u8 *g_scene_work;

void effect_target_make_scale_rot_mtx(int a0, void *a1, void *a2);

void bahamut_summon_approach_spin_step(void)
{
    float m[4][4];
    u8 *s0 = g_scene_work;
    u8 *s1 = s0 + 0x980;
    u8 *v0;
    float *p;
    float ang;
    int h;

    *(float *)(s0 + 0xA90) -= *(float *)(s0 + 0xA80);
    *(float *)(s0 + 0xA98) -= *(float *)(s0 + 0xA88);
    *(float *)(s0 + 0xA50) = *(float *)(s0 + 0xA90) + op_random(0.1f);
    *(float *)(s0 + 0xA58) = *(float *)(s0 + 0xA98) + op_random(0.1f);
    effect_target_make_scale_rot_mtx(-1, s1, s0 + 0xA40);
    p = (float *)(s0 + 0xA84);
    {
        float step = 0.062831856f;
        ang = *(float *)(s0 + 0xA84) + step;
    }
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *p = ang;
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, *(float *)(s0 + 0xA84));
    sceVu0MulMatrix(s1, s1, m);
    v0 = s0 + 0x5F0;
    *(float *)(v0 + 0xD0) -= *(float *)(s0 + 0xA94);
    *(float *)(v0 + 0xD8) -= *(float *)(s0 + 0xA9C);
    h = *(u16 *)(v0 + 0x74) - 0x11;
    *(u16 *)(v0 + 0x74) = h;
    *(u16 *)(v0 + 0x72) = h;
    *(u16 *)(v0 + 0x70) = h;
}
