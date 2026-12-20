#include "p8_character_path.h"
#include "ffx/oef2.h"
#include "p8_effects.h"

#define VEC_COPY(dst, src) __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory")

extern u8 D_01B00040[];
extern u8 D_01B005E0[];
extern u8 D_01B005F8[];
extern const P8MotCmd D_01B00610[];
extern void D_01B00DF8(P8Task *);
extern void D_01B00E28(P8Task *);
extern void D_01B00F08(P8CharacterPath *);
extern u8 D_01B04468[];
extern P8Motion D_01B06338;
extern P8CharacterPath D_01B06360;
extern P8SoundFollower D_01B06420;
extern s32 D_01B06480;
extern s32 D_01B06484;
extern u8 *D_01B06488;
extern P8PppMgr D_01B06490;
extern P8PObj D_01B06600;
extern P8PObj D_01B06730;
extern u8 *D_01B06860;
extern u8 *D_01B06864;
extern Oef2Hdr D_01B0BF40;
extern u8 D_01BA7F40[];

extern void func_01B015A8(int, P8Vec *, int);
extern void func_01B01780(int, P8Vec *);
extern void func_01B02F90(int, P8Motion *, const P8MotCmd *);
extern void func_01B03650(void *, void *, void *);
extern P8Task *func_01B03B68(P8TaskFn);
extern void func_01B03D30(P8Task *);
extern void func_01B03DF0(P8PppMgr *, void *, void *, int);
extern void func_01B03EC8(P8PppMgr *, P8PObj *, int, float, int, int, void *);
extern void func_01B04BF8(P8Vec *, P8Vec *, P8Vec *);
extern float func_01B04DA0(P8Vec *, P8Vec *);
extern void func_01B05900(P8CharacterPath *, int, P8Vec *, float, float, float, int);
extern void func_01B05C28(void *, int);
extern void func_01B061C0(P8SoundFollower *, void *, void *, int);

int ovl_09398_0a90(void)
{
    P8Vec v0;
    P8Vec v1;
    P8Vec v2;
    u8 *heap = D_01BA7F40;
    P8PppMgr *mgr;
    P8CharacterPath *o6360;
    P8PObj *eff;
    P8Task *t;
    s32 s0;
    u8 *q;
    float ang;

    D_01B06864 = heap + 0x40000;
    D_01B06488 = heap + 0x140000;
    D_01B06860 = heap;
    mgr = &D_01B06490;
    mgr->cfg = op_oef2_a_get(&D_01B0BF40, 8, 0);
    func_01B03DF0(mgr, D_01B00040, D_01B06860, 0x40000);
    func_01B015A8(-1, &v0, 0);
    func_01B01780(-1, &v1);
    v1.v.y = v0.v.y;
    s0 = (s32)(func_01B04DA0(&v0, &v1) / 5.0f);
    o6360 = &D_01B06360;
    func_01B05900(o6360, -1, &v1, 0.2f, 1.1f, 1.0f, s0);
    o6360->motion.done = 1;
    o6360->onStep = D_01B00F08;
    func_01B04BF8(&v2, &v0, &v1);
    v2.v.x = 0.0f;
    D_01B06480 = s0 - 20;
    if (D_01B06480 <= 0) {
        D_01B06480 = 1;
    }
    D_01B06484 = 0;
    eff = &D_01B06730;
    func_01B03EC8(mgr, eff, 2, 0.1f, 10, 0, D_01B04468);
    func_01B015A8(0, &eff->trans, 0);
    eff->trans.v.y -= 15.0f;
    ang = v2.v.y + 3.1415927f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    eff->rot.v.y = ang;
    q = heap + 0x170000;
    func_01B03650(q, &D_01B0BF40, D_01B005F8);
    eff->attachment = q;
    eff = &D_01B06600;
    func_01B03EC8(mgr, eff, 1, 0.15f, D_01B06480 + 4, 0, 0);
    func_01B015A8(0, &eff->trans, 0);
    VEC_COPY(&eff->trans, &v1);
    {
        float f1 = eff->trans.v.y;
        P8SoundFollower *o6420 = &D_01B06420;
        f1 -= 0.5f;
        eff->trans.v.y = f1;
        eff->rot.v.y = v2.v.y;
        func_01B061C0(o6420, &D_01B0BF40, D_01B005E0, 1);
        o6420->target = -1;
    }
    func_01B02F90(-1, &D_01B06338, D_01B00610);
    t = func_01B03B68(D_01B00DF8);
    t->group = 1;
    func_01B03D30(t);
    func_01B05C28(heap + 0x160000, 512);
    t = func_01B03B68(D_01B00E28);
    t->group = 2;
    func_01B03D30(t);
    return 0;
}
