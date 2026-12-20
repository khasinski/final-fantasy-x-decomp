#include "bounce_particle.h"
#include "p8_character_path.h"
#include "p8_effects.h"
#include "p8_particle_setup.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

extern u8 D_01B6F3C0[];
extern void *D_01B07F80;
extern s32 *D_01B07F84;
extern u8 *D_01B07BA0;
extern P8PppMgr D_01B07BA8;
extern u8 D_01B0D2E0[];
extern u8 D_01B00040[];
extern P8PObj D_01B07BF0;
extern P8PObj D_01B071C0[];
extern P8CharacterPath D_01B06A40[];
extern s32 D_01B004D8[];
extern P8SoundFollower D_01B07B40;
extern u8 D_01B00450[];
extern const P8MotCmd D_01B00468[];
extern const P8MotCmd D_01B00478[];
extern P8Motion D_01B06A18;

extern void func_01B04020(void *, void *, void *, s32);
extern void func_01B01E20(void *);
extern P8PObj *func_01B040F8(void *, void *, s32, s32, s32, void *, float);
extern float func_01B016B0(s32);
extern void func_01B06580(P8CharacterPath *, s32, float *, s32, float, float, float);
extern signed char func_001B5258(s32);
extern int func_001B5298(s32, s32);
extern void func_01B017D8(s32, void *, s32);
extern void func_01B019B0(s32, void *);
extern void func_01B031C0(s32, P8Motion *, const P8MotCmd *);
extern void func_01B068A8(P8SoundFollower *, void *, void *, s32);
extern P8Task *func_01B03D98(P8TaskFn);
extern void func_01B03F60(P8Task *);
extern void func_01B05B30(void *, s32);
extern P8Task *func_01B05F88(BounceParticle *, s32);
extern void func_01B00C48(P8Task *);
extern void func_01B00C78(P8Task *);
extern void func_01B00DA0(P8CharacterPath *);
extern void func_01B00EC8(P8CharacterPath *);
extern void func_01B013A8(P8CharacterPath *);
extern void func_01B046A8(void);

s32 ovl_09294_0900(void)
{
    float v00[4];
    u8 *p = D_01B6F3C0;
    P8PppMgr *mgr;
    P8PObj *e;
    P8CharacterPath *c;
    s32 i;
    P8Task *t;

    D_01B07F84 = (s32 *)(p + 0x40000);
    D_01B07BA0 = p + 0x140000;
    D_01B07F80 = p;
    mgr = &D_01B07BA8;
    mgr->cfg = P8ParticleConfig(D_01B0D2E0, 0);
    func_01B04020(mgr, D_01B00040, D_01B07F80, 0x40000);

    func_01B01E20(v00);
    {
        P8PObj *e0 = &D_01B07BF0;
        float *dst;
        func_01B040F8(mgr, e0, 1, 0x1D, 0, 0, 0.5f);
        dst = e0->trans.f;
        MMI_COPY_VEC_A3(dst, v00);
        e0->trans.f[1] -= 4.0f;
        e0->rot.v.y = func_01B016B0(-1);
    }

    c = D_01B06A40;
    func_01B06580(c, -1, v00, 0x1E, 0.02f, 0.03f, 0.99f);
    c->motion.done = 1;
    c->delay = 0xE;
    c->onStep = func_01B00EC8;
    c->onArrival = func_01B013A8;
    c++;

    for (i = 0; i < 18; i++) {
        func_001B5298(i, func_001B5258(i) - 1);
    }

    e = D_01B071C0;
    for (i = 0; i < D_01B004D8[1]; i++, c++) {
        func_01B040F8(mgr, e, 0, 0x25, 0, (void *)func_01B046A8, 0.3f);
        func_01B017D8(i, e->trans.f, 1);
        e->rot.v.y = func_01B016B0(i);
        func_01B019B0(i, v00);
        e++;
        func_01B06580(c, i, v00, 0x10, 0.6f, 1.2f, 1.0f);
        func_01B031C0(i, &c->motion, D_01B00468);
        c->delay = 0x25;
        c->onStep = func_01B00DA0;
    }

    {
        P8SoundFollower *o = &D_01B07B40;
        func_01B068A8(o, D_01B0D2E0, D_01B00450, 1);
        o->target = -1;
    }
    func_01B031C0(-1, &D_01B06A18, D_01B00478);

    t = func_01B03D98(func_01B00C48);
    t->group = 1;
    func_01B03F60(t);

    func_01B05B30(p + 0x160000, 0x80);
    func_01B05F88((BounceParticle *)(p + 0x163000), 0x80);

    t = func_01B03D98(func_01B00C78);
    t->group = 2;
    func_01B03F60(t);

    return 0;
}
