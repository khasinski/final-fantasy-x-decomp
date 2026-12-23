#include "common.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x4];
    s32 w04;
    s32 w08;
    u8 pad0C[0x4];
    s32 w10;
    s32 w14;
} Obj8250;

typedef struct {
    u8 pad00[0x1C];
    s32 w1C;
    float f20;
    u8 pad24[0x4];
    s32 w28;
} Obj8270;

extern Obj8250 g_screen_blur;
extern Obj8270 g_screen_shake;

extern void effect_target_get_bone_pos(s32, s32, void *, void *);
extern void effect_target_get_bone_mtx_unscaled(s32, s32, void *);

void desperado_get_muzzle_pos(void *a0);
void desperado_get_muzzle_mtx(void *a0);

void desperado_muzzle_attach_cb(u8 *a0)
{
    desperado_get_muzzle_mtx(a0 + 0x80);
    desperado_get_muzzle_pos(a0 + 0xD0);
    a0[0x126] = 2;
}

void desperado_blur_shake_reset(void)
{
    Obj8250 *o1 = &g_screen_blur;
    s32 c16 = 16;
    Obj8270 *o2;
    register s32 c10 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
    s32 c80;
    float f0;

    o2 = &g_screen_shake;
    f0 = 0.1f;
    c10 = 10;
    o1->w10 = c16;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    c80 = 80;
    o2->w28 = c10;
    *(volatile s32 *)&o1->w04 = c80;
    *(volatile float *)&o2->f20 = f0;
    *(volatile s32 *)&o1->w08 = 0;
    *(volatile s32 *)&o1->w14 = c16;
    o2->w1C = 0;
}

void *desperado_get_actor_handle(void)
{
    return MsGetChrHandle(20);
}

void desperado_get_muzzle_pos(void *a0)
{
    Vec4 v;

    v.x = 500.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    effect_target_get_bone_pos(-1, 6, &v, a0);
}

void desperado_get_muzzle_mtx(void *a0)
{
    float m0[16];
    float m1[16];

    effect_target_get_bone_mtx_unscaled(-1, 6, m1);
    sceVu0UnitMatrix(m0);
    sceVu0RotMatrixY(m0, m0, -1.5707964f);
    sceVu0MulMatrix(a0, m1, m0);
}
