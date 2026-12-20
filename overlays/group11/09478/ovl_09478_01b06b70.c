#include "paired_scene.h"
#include "animated_particle_slot.h"

#include "ovl_resident.h"
typedef unsigned long u64;

#define COPY_VEC(dst, src) __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory")

typedef struct Emitter6B70 {
    u8 pad00[0x2C];
    s32 timer;                /* 0x2C */
} Emitter6B70;

typedef struct Res300 {
    u8 pad00[0x10];
    u8 sub10[0x10];
    u8 sub20[0x10];
    u8 sub30[0x10];
} Res300;

extern Scene9478 *D_01B102F0;
extern Res300 *D_01B10300;
extern u8 D_01B101A8[];
extern u8 D_01B167A0[];

extern void func_01B06B60(float *out);
extern AnimatedParticleSlot *func_01B0F728(void);
extern void func_01B0CFB8(ShapePlayer *, ShapeAnimation *);
extern void func_01B0B690(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1, float f);
extern void func_01B09210(s32 a0, s32 a1, s32 a2, void *a3);
extern void func_01B0F2A0(void *a0, s32 a1);
extern void func_01B0F458(void *a0, s32 a1, s32 a2, float f12, float f13);

extern void *func_01B08BB8(s32 a0);
extern s32 func_0010D380(void *a0, s32 a1, s32 a2);
extern s32 func_0010D3A8(void *a0, s32 a1, s32 a2);
extern void func_0010D4D8(void *a0, s32 a1);
extern void func_01B04F78(void);
extern void func_01B0C5E8(float (*)[4], float *);
extern void func_01B0A620(void *);
extern void func_01B05138(void *, void *, float (*)[4], float (*)[4], void *, s32);
extern void func_01B05050(void);
extern void func_01B04190(void);
extern void func_01B04360(void *, void *, float (*)[4], float (*)[4], float (*)[4], float (*)[4], u64, s32, float);
extern void func_01B04270(void);
extern void func_01B0A560(s32, float (*)[4]);

static inline void wrap_angle(float *dst, float delta)
{
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

void ovl_09478_01b06b70(Emitter6B70 *em)
{
    float base[4];
    s32 alpha;
    s32 i;

    func_01B06B60(base);
    if (em->timer > 0) {
        em->timer--;
    }
    alpha = (em->timer << 7) / 80;

    i = 0;
    do {
        AnimatedParticleSlot *p = func_01B0F728();
        if (p == 0) {
            break;
        }
        func_01B0CFB8(&p->animation, func_002B49A0(D_01B167A0, 9, 0));
        COPY_VEC(p->pos, base);
        p->pos[0] += func_002B3DB0(2.0f);
        p->pos[2] += func_002B3DB0(2.0f);
        p->velocity[0] = func_002B3DB0(0.03f);
        p->velocity[1] = func_002B3DB0(0.04f) + 0.1f;
        p->velocity[2] = func_002B3DB0(0.03f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = p->velocity[0] * -0.01f;
        p->acceleration[1] = 0.003f;
        p->acceleration[2] = p->velocity[2] * -0.01f;
        p->accelerationScale = 1.0f;
        p->baseScale = func_002B3DB0(0.025f) + 0.1f;
        p->life = 32;
        p->colorDuration = 0;
        p->endColor.rgba[3] = alpha;
        i++;
    } while (i < 2);
}

void ovl_09478_01b06d48(void)
{
    Scene9478 *g = D_01B102F0;
    ParticlePoseView *s2 = &g->scene.particles.poses[5];
    ColorTrack *v0;

    func_01B0B690(D_01B101A8, s2, 5, 0, 0, 0, 0.006f);
    s2->rotation[1] = g->scene.heading;
    func_01B09210(-1, 76, 0, s2->translation);

    s2 = &g->scene.particles.poses[9];
    func_01B0B690(D_01B101A8, s2, 9, 60, 0, 0, 0.03f);
    COPY_VEC(s2->translation, g->scene.origin.f);
    s2->translation[1] -= 0.5f;
    s2->rotation[1] = g->scene.heading;

    v0 = &g->scene.effects.screen.color;
    v0->start[3] = 128;
    v0->start[2] = 128;
    v0->start[1] = 128;
    v0->start[0] = 128;
    v0->end[0] = 128;
    v0->end[1] = 128;
    v0->end[2] = 128;
    v0->end[3] = 0;
    v0->delay = 0;
    v0->blend = 72;
    v0->fix = 0;
    func_01B0F2A0(v0, 20);
    func_01B0F458(g->scene.effects.screen.sub17F0, 30, 0, 0.7f, 0.5f);
}

void ovl_09478_01b06e90(void)
{
    float m00[4][4];          /* sp+0x00 */
    float m40[4][4];          /* sp+0x40 */
    float m80[4][4];          /* sp+0x80 */
    float mC0[4][4];          /* sp+0xC0 */
    float m100[4][4];         /* sp+0x100 */
    u8 st140[0x40];           /* sp+0x140 */
    float v180[4];            /* sp+0x180 */
    Scene9478 *g = D_01B102F0;
    void *s8 = func_01B08BB8(0);
    Res300 *res;
    u64 *tex;

    func_0010D380(s8, -1, 15360);
    func_0010D3A8(s8, -1, 12000);
    func_0010D4A0(s8, -1);
    func_0010D4D8(s8, -1);
    func_002DA610(0, 0);
    func_01B04F78();

    g->scene.offsetY -= 0.08f;
    g->scene.offsetZ -= 0.004f;
    if (g->scene.spinDelay > 0) {
        g->scene.spinDelay--;
    } else if (g->scene.spinFrames > 0) {
        g->scene.spinFrames--;
        wrap_angle(&g->scene.angle, 0.031415928f);
    }

    v180[0] = 0.0f;
    v180[1] = -g->scene.offsetY;
    v180[2] = -g->scene.offsetZ;
    v180[3] = 1.0f;
    func_002DD128(m00);
    func_01B0C5E8(m00, g->scene.poses[1].rotation.f);
    func_002DCE08(v180, m00, v180);
    {
        float half = 0.5f;
        u32 bits;
        __asm__ volatile("mfc1 %0, %1" : "=r"(bits) : "f"(half));
        __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(v180) : "memory");
        __asm__ volatile("qmtc2 %0, $vf2" : : "r"(bits));
        __asm__ volatile("vmulx.xyzw $vf1xyzw, $vf1xyzw, $vf2x");
        __asm__ volatile("sqc2 $vf1, 0(%0)" : : "r"(v180) : "memory");
    }
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vadd.xyz $vf1xyz, $vf1xyz, $vf2xyz\n"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(g->scene.transforms[1].m[3]), "r"(v180)
                     : "memory");

    v180[0] = 0.0f;
    v180[1] = g->scene.offsetY;
    v180[2] = g->scene.offsetZ;
    v180[3] = 1.0f;
    func_002DD128(m00);
    func_01B0C5E8(m00, g->scene.poses[1].rotation.f);
    func_002DCE08(v180, m00, v180);
    func_002DD0C0(m00, g->scene.transforms[1].m);
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vadd.xyz $vf1xyz, $vf1xyz, $vf2xyz\n"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(m00[3]), "r"(v180)
                     : "memory");

    res = D_01B10300;
    func_01B0A620(st140);
    {
        void *sub10 = res->sub10;
        func_002DD128(m100);
        func_01B0C5E8(m100, g->scene.poses[0].rotation.f);

        func_01B05138(s8, sub10, g->scene.transforms[1].m, m100, st140, 128);
        func_01B05138(s8, res->sub20, m00, m100, st140, 128);
        func_01B05138(s8, res->sub30, m00, m100, st140, 128);
    }
    func_01B05050();
    func_01B04190();

    func_002DD128(m40);
    func_002DD270(m40, m40, -1.5707964f);
    func_002DD318(m40, m40, 1.5707964f);
    m40[3][0] = 1400.0f;
    m40[3][1] = -900.0f - g->scene.offsetY * 80.0f;
    m40[3][2] = -420.0f;

    func_002DD128(m80);
    func_01B0C5E8(m80, g->scene.poses[1].rotation.f);
    func_002DD128(mC0);
    func_002DD318(mC0, mC0, g->scene.angle);

    {
        Res300 *res2 = D_01B10300;
        tex = (u64 *)func_002B49A0(D_01B167A0, 2, 11);
        func_01B04360(s8, res2->sub30, m00, m40, m80, mC0, *tex, 96, 80.0f);
    }
    func_01B04270();

    func_0010D380(s8, -1, -1);
    func_0010D3A8(s8, -1, -1);
}
