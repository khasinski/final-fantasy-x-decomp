#include "common.h"

#include "ovl_resident.h"
extern void *D_01B00848;
extern u8 D_01B009B0[];
extern u8 D_01B00A10[];
extern u8 D_01B00C34;

extern void func_01B0B2D8(void *);
extern int yiRectToOMD_maketex(void *mesh, float *min, float *max, int height, unsigned long frame, unsigned long scissor, float scale);

#include "../../types/Param1.h"
#include "externs.h"

typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fc;
    void *f10;
    void *f14;
    u32 pad[2];
} Param2_09247_2720;

void meteor_decal_init(u8 *a0, u8 *a1, void *a2) {
    float mat[16];
    float v0[4];
    float v1[4];
    Param1 p1;
    Param2_09247_2720 p2;
    u32 *tex;
    u8 *p_a1 = a1;
    u8 *p_e0 = a0 + 0xE0;
    u8 *p_50 = a0 + 0x50;
    Param1 *pp1;

    tex = op_oef2_a_get(D_01B00848, 2, 5);

    pp1 = &p1;
    p1.f0 = p_50;
    pp1->u.f4 = D_01B00C38;
    func_01B0A0C8(pp1);

    sceVu0ScaleVector(a0 + 0x70, p_a1 + 0x20, 0.1f);

    {
        u8 *d_a10 = D_01B00A10;
        register Param2_09247_2720 *pp2 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register u8 *d_9b0 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
        p2.fc = p_50;
        p2.f0 = p_e0;
        pp2 = &p2;
        __asm__("" : "+r"(pp2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" : "+r"(d_a10)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(volatile float *)(a0 + 0x7C) = 1.0f;
        ((volatile Param2_09247_2720 *)pp2)->f4 = D_01B00C38;
        d_9b0 = D_01B009B0;
        pp2->f8 = d_a10;
        p2.f10 = a2;
        pp2->f14 = d_9b0;
        func_01B0B250(pp2);
    }

    p1.f0 = p_e0;
    p1.u.b.b5 = D_01B00C34;
    func_01B0B2D8(pp1);

    v0[0] = -8.0f;
    v0[1] = 0.0f;
    v0[2] = -8.0f;
    v0[3] = 1.0f;

    v1[0] = 8.0f;
    v1[1] = 0.0f;
    v1[2] = 8.0f;
    v1[3] = 1.0f;

    sceVu0CopyMatrix(mat, a0 + 0x180);
    sceVu0InversMatrix(mat, mat);

    yiRectToOMD(D_01B0F780, 0x40000, 0, 0, mat, v0, v1, 1);
    yiRectToOMD_maketex(
        D_01B0F780,
        v0,
        v1,
        0x80,
        ((*tex & 0x3FFF) >> 5) | 0x01020000,
        0x007F0000007F0000ULL,
        1.0f
    );

    *(s32 *)(a0 + 0x18) = 0;
}
