#include "particle_runtime.h"

#include "ovl_resident.h"
struct Chr;
extern struct Chr *D_01B00658;
extern const s32 D_01B0082C;
extern s32 D_01B00830;
extern float D_01B00834;
extern Oef2SoundCue *D_01B00868;
extern Oef2SoundCue *D_01B00870;
extern HeapCfg *D_01B00874;
extern HeapMgr D_01B00878;
extern s32 D_01B00AB4;
extern float D_01B00AC0[4];
extern const s32 D_01B00B34;
extern u8 D_01B00BB0[];

struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void mtx_make_scale_uniform(void *, float);
extern void vec4_swap(void *, void *);

s32 death_scythe_slash_init(Slot80 *a0)
{
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    HeapCfg *cfg = D_01B00874;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);

    SelectParticleHeap(&D_01B00878);
    _pppStartPart(a0, 0x1000, DISC_PTR(PppPdt, parts[1]), 1);
    a0->pose.position.x = 0.0f;
    /* DEBT(ORDER): Preserve the original memory access order during initialization. */
    *(volatile float *)&a0->pose.scale[3] = 1.0f;
    a0->pose.position.w = 1.0f;
    {
        s32 p;
        float sc = 0.04f;
        a0->pose.angles[3] = 1;
        p = D_01B00B34;
        /* DEBT(ORDER): Keep a0, p live across this instruction boundary. */
        __asm__("" : "+r"(a0) : "r"(p));
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        *(volatile float *)&a0->pose.scale[2] = sc;
        a0->pose.scale[0] = sc;
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        *(volatile float *)&a0->pose.scale[1] = sc;
        a0->pose.position.y = 0.0f;
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        *(volatile float *)&a0->pose.position.z = 0.0f;
        a0->pose.angles[0] = 0;
        /* DEBT(ORDER): Preserve the original memory access order during initialization. */
        *(volatile s32 *)&a0->pose.angles[1] = 0;
        *(volatile s32 *)&a0->pose.angles[2] = 0;
        MsDamageSetMotion(p, 5, 1);
    }
    v90[0] = D_01B00834;
    v90[1] = 0.0f;
    v90[2] = 0.0f;
    v90[3] = 0.0f;
    {
        struct Chr **chrSlot = &D_01B00658;
        struct Chr *a0_val = *chrSlot;
        s32 a1 = D_01B0082C;
        Ch_ElemGetPos(a0_val, a1, 0, (struct Vec4 *)v80);
        Ch_ElemGetMatrix(*chrSlot, D_01B00830, m0);
    }
    mtx_make_scale_uniform(m1, 1000.0f);
    sceVu0MulMatrix(m0, m0, m1);
    sceVu0ApplyMatrix(v90, m0, v90);
    sceVu0AddVector(v80, v90, v80);
    mtx_make_scale_uniform(m1, 0.048000001f);
    sceVu0MulMatrix(m0, m0, m1);
    vec4_swap(m0, &m0[8]);
    m0[12] = m0[13] = m0[14] = 0.0f;
    sceVu0TransMatrix(D_01B00BB0, m0, v80);
    if (D_01B00AB4 != 0) {
        op_oef2_se_3d_on(D_01B00868, D_01B00AC0, 0x100);
    } else {
        op_oef2_se_3d_on(D_01B00870, D_01B00AC0, 0x100);
    }
    return 1;
}
