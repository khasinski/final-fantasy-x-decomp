#include "p8_motion.h"
#include "flight.h"
#include "p8_particle_setup.h"
#include "vu0.h"
#include "externs.h"

extern u8 D_01B82540[];
extern u8 *D_01B06320;
extern u8 *D_01B06324;
extern u8 *D_01B06070;
extern u8 D_01B00040[];
extern u8 D_01B05FF0[];
extern u8 D_01B003D8[];
extern Flight D_01B05D50;
extern void D_01B00C48(Flight *);
extern void D_01B00DA0(Flight *);
extern P8Motion D_01B05D28;
extern const P8MotCmd D_01B00418[];
extern void D_01B00B88(P8Task *);
extern void D_01B00BB8(P8Task *);

extern void func_01B03AA8(void *, void *, void *, s32);
extern void func_01B01260(s32, void *, s32);
extern float func_01B01138(s32);
extern void func_01B048B0(void *, void *, void *);
extern void func_01B049B8(void *, void *, void *);
extern void func_01B05128(AnimatedTrail *, ShapeAnimation *, P9Vec *);
extern void func_01B02C48(int, P8Motion *, const P8MotCmd *);
extern void func_01B055B8(FlightParticle *, s32);

s32 ovl_09224_08b0(void)
{
    P9Vec v00;
    P9Vec v10;
    P9Vec v20;
    u8 *s6 = D_01B82540;
    u8 *s2;
    P8PppMgr *s4;
    P8PObj *s0;
    Flight *w;
    ShapeAnimation *tex;
    P8Task *n;

    D_01B06324 = s6 + 0x40000;
    D_01B06070 = s6 + 0x140000;
    D_01B06320 = s6;
    s2 = D_01B0B910;
    s4 = &D_01B06078;
    s4->cfg = P8ParticleConfig(s2, 0);
    func_01B03AA8(s4, D_01B00040, D_01B06320, 0x40000);

    s0 = &D_01B060C0[0];
    func_01B03B80(s4, s0, 0, 24, 0, 0, 0.03f);
    func_01B01260(-1, &s0->trans.f, 0);
    s0->rot.v.y = func_01B01138(-1);
    s0->trans.v.y -= 8.0f;
    func_01B03308(D_01B05FF0, s2, D_01B003D8);
    s0->attachment = D_01B05FF0;

    func_01B01260(0, &v10, 1);
    func_01B048B0(&v00, &s0->trans.f, &v10);
    v00.x = 0.0f;
    v20.x = -0.5f;
    v20.y = 0.0f;
    v20.z = -10.5f;
    func_01B049B8(&v00, &s0->trans.f, &v20);

    w = &D_01B05D50;
    {
        P9Vec *pos = &w->pos;
        MMI_COPY_VEC_A3(pos, &s0->trans.f);
        __asm__ volatile("lq $7, 0(%1)" : : "r"(&w->target), "r"(&v10) : "$7", "memory");
        __asm__ volatile("sq $7, 0(%0)" : : "r"(&w->target) : "memory");
        w->flags = 1;
        w->cbMove = D_01B00C48;
        w->cbHit = D_01B00DA0;
        w->delay = 28;
        w->index = 0;
        tex = *func_01B04110(s4, 0);
        func_01B04F48(&w->animation, tex);
        w->flags = 1;
        w->color.packed = 0x80808080;
        w->scale = 0.05f;
        w->trailScale = 0.05f;
        func_01B05128(&w->trail, tex, pos);
    }
    w->trail.steps = 64;
    w->trail.spacing = 0.8f;
    w->trail.startColor.rgba[3] = 96;
    w->trail.endScale = 0.1f;
    func_01B05A10(w, 8.0f);

    D_01B06074 = 0;
    func_01B02C48(-1, &D_01B05D28, D_01B00418);
    n = func_01B03820(D_01B00B88);
    n->group = 1;
    func_01B039E8(n);
    func_01B055B8((FlightParticle *)(s6 + 0x160000), 128);
    n = func_01B03820(D_01B00BB8);
    n->group = 2;
    func_01B039E8(n);
    return 0;
}
