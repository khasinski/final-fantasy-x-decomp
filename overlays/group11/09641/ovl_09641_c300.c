#include "common.h"
#define MsEffectSetMotion _hdr_func_001CE050
#include "ovl_resident.h"
#undef MsEffectSetMotion
#include "externs.h"

extern void MsEffectSetMotion(int, int); /* DEBT(TYPE): overlay saw void return, keeping $v0 free after call */

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x0C];
    s32 w28;
    s32 w2C;
} WorkC300;

typedef struct {
    void *p0;
    WorkC300 *work;
} ArgC300;

typedef struct {
    u8 pad00[0x20];
    float x;
    float y;
    float z;
    float w;
} VecObj_09641_c300;

typedef struct {
    u8 pad00[0x20];
    s32 x;
    s32 y;
    s32 z;
} RotObj_09641_c300;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    float f68;
    float f6C;
} LightObj_09641_c300;

typedef struct {
    u8 pad00[0x58];
    void *p58;
    u8 pad5C[0x10];
    s32 w6C;
} CharObj_09641_c300;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    s32 f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    u8 pad68[0x08];
    void *p70;
} FadeObj_09641_c300;

typedef struct {
    u8 pad00[0x14C];
    u8 b14C;
    u8 pad14D[3];
} SmallNodeObj;

typedef struct {
    u8 pad00[0x150];
    void *p150;
    s32 w154;
} AttachObj;

typedef struct {
    u8 pad00[0x30];
    float x;
    float y;
    float z;
} CamTargetObj_09641_c300;

typedef struct {
    u8 pad00[0x100];
} EffObj;

extern void *D_01B00960;
extern void *D_01B00960_1;
extern u8 D_01B00CA0[];
extern u8 D_01B00D00[];
extern FadeObj_09641_c300 D_01B04330;
extern AttachObj D_01B04810;
extern LightObj_09641_c300 D_01B04970;
extern CharObj_09641_c300 D_01B04AF0;
extern CharObj_09641_c300 D_01B04B90_1;
extern CharObj_09641_c300 D_01B04B90_2;
extern CharObj_09641_c300 D_01B04B90_3;
extern CharObj_09641_c300 D_01B04B90_4;
extern CharObj_09641_c300 D_01B04B90_5;
extern CharObj_09641_c300 D_01B04B90_6;
extern CharObj_09641_c300 D_01B04B90_7;
extern CharObj_09641_c300 D_01B04B90_8;
extern CharObj_09641_c300 D_01B04B90_10;
extern CharObj_09641_c300 D_01B04B90_11;
extern CharObj_09641_c300 D_01B04B90_12;
extern CharObj_09641_c300 D_01B04B90_13;
extern CharObj_09641_c300 D_01B04B90_14;
extern CamTargetObj_09641_c300 D_01B04CD0;
extern CamTargetObj_09641_c300 D_01B04CD0_0;
extern CamTargetObj_09641_c300 D_01B04CD0_1;
extern CamTargetObj_09641_c300 D_01B04CD0_2;
extern VecObj_09641_c300 D_01B04DF0;
extern VecObj_09641_c300 D_01B04F70;
extern RotObj_09641_c300 D_01B051B0;
extern u8 D_01B05210[];
extern u8 D_01B05600[];
extern u8 D_01B061D0[];
extern u8 D_01B0AB50[];
extern u8 D_01B0AC30[];
extern u8 D_01B0AC68[];
extern s32 D_01B0ACC0;
extern void *D_01B1A06C;

extern void op_et_bindeff(void *);

extern void EgdBlur2_init(void *);
extern void EgoNode_detach(void *);
extern void func_01B0F1A8(void *);
extern void func_01B0F288(void *);
extern void func_01B0F528(void *);
extern void func_01B0F5D0(void *);
extern void func_01B0F800(void *);
extern void func_01B0FAD0(void *);
extern void func_01B0FBD8(void *);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void func_01B16560(void *);
extern void func_01B173D8(void *);
extern void func_01B17410(void *);
extern void func_01B17C80(void *);
extern void func_01B17CD0(void *);
extern void EgoNdPart_free(void *);

#define DEF_P1(fn) static inline void call_##fn(void *a0) { void *m = a0; fn(&m); }
#define DEF_PP(fn) static inline void call_##fn(void *a0, void *a1) { struct { void *a0; void *a1; } m; m.a0 = a0; m.a1 = a1; fn(&m); }
#define DEF_PP_R(fn) static inline void call_##fn(void *a0, void *a1) { struct { void *a0; void *a1; } m; m.a1 = a1; m.a0 = a0; fn(&m); }
#define DEF_PI(fn) static inline void call_##fn(void *a0, s32 a1) { struct { void *a0; s32 a1; } m; m.a0 = a0; m.a1 = a1; fn(&m); }
#define DEF_PPI_B(fn) static inline void call_##fn(void *a0, void *a1, s32 a2, u8 a3) { struct { void *a0; void *a1; s32 a2; u8 a3; } m; m.a1 = a1; m.a2 = a2; m.a0 = a0; m.a3 = a3; fn(&m); }
#define DEF_PPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2) { struct { void *a0; void *a1; void *a2; } m; m.a1 = a1; m.a2 = a2; m.a0 = a0; fn(&m); }
#define DEF_PIP(fn) static inline void call_##fn(void *a0, s32 a1, void *a2) { struct { void *a0; s32 a1; void *a2; } m; m.a1 = a1; m.a2 = a2; m.a0 = a0; fn(&m); }
#define DEF_PPPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3) { struct { void *a0; void *a1; void *a2; void *a3; } m; m.a1 = a1; m.a2 = a2; m.a3 = a3; m.a0 = a0; fn(&m); }
#define DEF_PIFF(fn) static inline void call_##fn(void *a0, s32 a1, float a2, float a3) { struct { void *a0; s32 a1; float a2; float a3; } m; m.a0 = a0; m.a2 = a2; m.a3 = a3; m.a1 = a1; fn(&m); }
#define DEF_PPPPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3, void *a4) { struct { void *a0; void *a1; void *a2; void *a3; void *a4; } m; m.a0 = a0; m.a3 = a3; m.a4 = a4; m.a1 = a1; m.a2 = a2; fn(&m); }
#define DEF_PPPPPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) { struct { void *a0; void *a1; void *a2; void *a3; void *a4; void *a5; } m; m.a0 = a0; m.a1 = a1; m.a2 = a2; m.a3 = a3; m.a4 = a4; m.a5 = a5; fn(&m); }
#define DEF_PPPPII(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3, s32 a4, s32 a5) { struct { void *a0; void *a1; void *a2; void *a3; s32 a4; s32 a5; } m; m.a1 = a1; m.a2 = a2; m.a3 = a3; m.a4 = a4; m.a0 = a0; m.a5 = a5; fn(&m); }
#define DEF_PPPPPI(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5) { struct { void *a0; void *a1; void *a2; void *a3; void *a4; s32 a5; } m; m.a0 = a0; m.a1 = a1; m.a3 = a3; m.a4 = a4; m.a5 = a5; m.a2 = a2; fn(&m); }

DEF_PPPP(EgdBlur2_init)
DEF_P1(EgoNode_detach)
DEF_PIFF(ego_color_scalar_fade_start)
DEF_PP_R(func_01B0F138)
DEF_PI(func_01B0F1A8)
DEF_PI(func_01B0F288)
DEF_PP_R(func_01B0F330)
DEF_PIP(func_01B0F528)
DEF_PP(func_01B0F560)
DEF_PI(func_01B0F5D0)
DEF_PP(func_01B0F800)
DEF_PPI_B(func_01B0FA30)
DEF_P1(func_01B0FAD0)
DEF_P1(func_01B0FBD8)
DEF_PIFF(EgoBgVal_start_fade_with_threshold)
DEF_PP(func_01B13488)
DEF_PPP(func_01B13958)
DEF_PP(func_01B13FF0)
DEF_PPPPPP(func_01B14CA8)
DEF_PPPPP(func_01B16560)
DEF_PI(func_01B173D8)
DEF_PPPPII(func_01B17410)
DEF_PPPPPI(func_01B17C80)
DEF_P1(func_01B17CD0)
DEF_P1(EgoNdPart_free)
DEF_P1(EgoListItm_unlink)

typedef struct { void *a0; void *a1; void *a2; void *a3; void *a4; s32 a5; } Msg6I;
typedef struct { void *a0; void *a1; void *a2; void *a3; s32 a4; s32 a5; } Msg6II;

typedef struct { void *a0; void *a1; void *a2; void *a3; void *a4; void *a5; } Msg6P;

typedef struct { void *a0; void *a1; s32 a2; u8 a3; } Msg4B;
typedef struct { void *a0; s32 a1; float a2; float a3; } Msg4F;

/* DEBT(TYPE): Separate locals for the 5 integer constants in $v0 and the reused
 * v1r slot in case 94 shift global-alloc tie-breaks (s7/s8 prologue, v1->v0 at 0x790). */
typedef union {
    u8 *b;
    s32 s;
} RegValC300;

static inline void do_case(int which, FadeObj_09641_c300 *p4330) {
    union {
        Msg6P m60;
        Msg6I m60i;
        Msg6II m60ii;
        Msg4F m60f;
        struct {
            u8 pad[0x10];
            union {
                Msg4B b;
                struct { void *a0; void *a1; } p;
                struct { void *a0; s32 a1; } i;
            } m70;
            Msg6P m80;
        } s;
    } u;
    register RegValC300 v0r __asm__("$2");
    register void *a0r __asm__("$4");
    register u8 *a1v __asm__("$5");
    register void *s1_pin __asm__("$17");
    register void *s2_pin __asm__("$18");
    register EffObj *s5_pin __asm__("$21");
    register float f1 __asm__("$f1");

    if (which == 92) {    u8 *v1r = (u8 *)0x01B00000;
    VecObj_09641_c300 *s4;
    Msg6I *a0m;
    Msg6I *s0;
    register s32 s7 __asm__("$23");
    float f0;
    float f20;
    u8 *a0hi;
    s32 *s6;
    SmallNodeObj *s1;
    float *s3;
    VecObj_09641_c300 *s2;

    v0r.b = (u8 *)0x01B00000;
    __asm__ volatile("" : "+r"(v1r), "+r"(v0r.b));
    s4 = (VecObj_09641_c300 *)(v1r + 20288);
    a0m = &u.m60i;
    v0r.b += 3952;
    u.m60i.a0 = s4;
    __asm__("" : : "m"(u.m60i.a0));
    s0 = a0m;
    __asm__("" : "+r"(a0m));
    a0m->a1 = v0r.b;
    func_01B13488(a0m);
    __asm__("");

    s7 = 0;
    f0 = 1.0f;
    a0hi = (u8 *)0x01B00000;
    f1 = 0.05f;
    __asm__("" : "+r"(a0hi) : "r"(s7), "f"(f0));
    v1r = (u8 *)0x01B00000;
    v0r.b = (u8 *)0x01B00000;
    v0r.b = (u8 *)0x01B00000;
    __asm__ volatile("" : "+r"(v1r), "+r"(v0r.b));
    *(volatile float *)&s4->z = f0;
    *(volatile float *)&s4->w = f1;
    __asm__("");
    f20 = f0;
    __asm__ volatile("" : "+f"(f20) :  : "memory");
    *(volatile float *)&s4->y = f0;
    s6 = (s32 *)(a0hi + 2936);
    *(volatile float *)&s4->x = f0;
    s5_pin = (EffObj *)(v0r.b + 26320);
    s1 = (SmallNodeObj *)(v1r + 23696);
    s3 = (float *)((u8 *)s4 + 224);
    s2 = (VecObj_09641_c300 *)((u8 *)s4 + 192);

    do {
        s32 idv;
        void *v1p;

        v1r = (u8 *)0x01B00000;
        u.m60i.a0 = s2;
        __asm__ volatile("" : "+r"(v1r) :  : "memory");
        v1r += 3952;
        a0r = s0;
        s0->a1 = v1r;
        s7++;
        func_01B13488(a0r);

        idv = *s6;
        a0r = s0;
        u.m60i.a2 = s3;
        s6++;
        ((struct { void *a0; s32 a1; void *a2; } *)&u.m60i)->a1 = idv;
        v0r.b = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(v0r.b));
        v0r.b += 19344;
        u.m60i.a0 = v0r.b;
        func_01B0F528(a0r);

        s3[3] = f20;
        v1r = (u8 *)0x01B00000;
        u.m60i.a0 = s1;
        __asm__ volatile("" : "+r"(v1r) :  : "memory");
        v1r += 3952;
        u.m60i.a3 = s2;
        v0r.b = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(v0r.b));
        s0->a1 = v1r;
        v0r.b += 3376;
        v1r = (u8 *)0x01B00000;
        s0->a2 = v0r.b;
        __asm__ volatile("" : "+r"(v1r) : "r"(v0r.b));
        v1r += 3328;
        a0r = s0;
        s0->a4 = v1r;
        s3 += 12;
        ((Msg6P *)&u.m60i)->a5 = s4;
        s2++;
        func_01B14CA8(a0r);

        a0hi = (u8 *)0x01B20000;
        v0r.s = 1;
        __asm__ volatile("" : "+r"(a0hi) : "r"(v0r.s));
        v1p = *(void **)(a0hi - 24468);
        s1->b14C = (u8)v0r.s;
        a0r = s0;
        v0r.b = (u8 *)0x01B00000;
        __asm__("" : "+r"(v0r.b));
        u.m60i.a3 = v1p;
        u.m60i.a0 = s5_pin;
        __asm__("");
        v0r.b += 4016;
        u.m60i.a2 = s1;
        v1r = (u8 *)0x01B20000;
        __asm__ volatile("" : "+r"(v1r));
        s0->a1 = v0r.b;
        v1r -= 24512;
        v0r.s = 5;
        s0->a4 = v1r;
        s0->a5 = v0r.s;
        s5_pin++;
        func_01B17C80(a0r);

        s1++;
    } while (s7 < 2);
        return;
    }
    if (which == 94) {    VecObj_09641_c300 *p4DF0 = &D_01B04DF0;
    u8 *s2_hi = (u8 *)0x01B00000;
    Msg6P *s1;
    void *p5210;
    void *a0r_94;
    float f0;
    RegValC300 v1r;
    void *v0r_94;
    CamTargetObj_09641_c300 *p4CD0;
    void *pAC68;

    __asm__("" : "+r"(s2_hi));
    s1 = &u.m60;
    s2_hi += 3952;
    u.m60.a0 = p4DF0;
    __asm__ volatile("" : "+r"(p4DF0), "+r"(s1) : "r"(s2_hi));
    p5210 = D_01B05210;
    s1->a1 = s2_hi;
    a0r_94 = s1;
    func_01B13488(a0r_94);

    f0 = 1.0f;
    v1r.b = (u8 *)0x01B00000;
    __asm__ volatile("" : "+r"(v1r.b));
    f1 = 0.35f * 0.35f;
    v0r_94 = D_01B00D00;
    u.m60.a0 = p5210;
    p4DF0->z = f0;
    v1r.b += 3376;
    p4DF0->w = f1;
    a0r_94 = s1;
    __asm__ volatile("" : "+r"(a0r_94));
    s1->a4 = v0r_94;
    s1->a2 = v1r.b;
    u.m60.a5 = p4DF0;
    v0r_94 = &D_01B04CD0_0;
    *(volatile float *)&p4DF0->x = f0;
    *(volatile float *)&p4DF0->y = f0;
    s1->a1 = s2_hi;
    u.m60.a3 = v0r_94;
    func_01B14CA8(a0r_94);

    v0r_94 = &D_01B00960;
    f0 = 2.5f;
    a0r = (void *)0x01B00000;
    __asm__ volatile("" : "+r"(a0r));
    a1v = *(u8 **)v0r_94;
    p4CD0 = (CamTargetObj_09641_c300 *)((u8 *)a0r + 19664);
    s1->a1 = s2_hi;
    __asm__("" : : "m"(s1->a1));
    p4CD0->y = f0;
    __asm__("");
    u.m60.a2 = p5210;
    s1->a3 = D_01B00CA0;
    __asm__("");
    v1r.s = 2;
    ((Msg6I *)&u.m60)->a4 = a1v;
    __asm__("");
    pAC68 = D_01B0AC68;
    __asm__("");
    ((Msg6I *)s1)->a5 = v1r.s;
    a0r_94 = s1;
    u.m60.a0 = pAC68;
    func_01B17410(a0r_94);

    u.m60.a0 = pAC68;
    a0r_94 = s1;
    u.m60.a1 = 0;
    func_01B173D8(a0r_94);
        return;
    }
    if (which == 95) {    Msg6I *s0;
    void *r0;
    register void *va3 __asm__("$7");
    u8 *r1;
    register s32 r5 __asm__("$6");
    u8 *s2_hi;
    void *va4;
    void *a0r_95;

    va3 = D_01B1A06C;
    r0 = D_01B061D0;
    r1 = (u8 *)0x01B00000;
    s0 = &u.m60i;
    __asm__ volatile("" : "+r"(r1), "+r"(s0));
    u.m60i.a0 = r0;
    r1 += 4016;
    s0->a1 = r1;
    {
        a1v = (u8 *)0x01B20000;
        __asm__ volatile("" : "+r"(a1v));
        u.m60i.a3 = va3;
        a1v -= 24512;
        r5 = 8;
        s2_hi = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(s2_hi) : "r"(a1v), "r"(r5));
        s2_pin = s2_hi + 21008;
        s0->a4 = a1v;
    }
    s0->a5 = r5;
    a0r_95 = s0;
    u.m60i.a2 = s2_pin;
    func_01B17C80(a0r_95);

    va4 = D_01B00960;
    s0->a1 = D_01B00F70;
    {
        void *r4hi = D_01B00CA0;
        u.m60i.a2 = s2_pin;
        s0->a3 = r4hi;
        s1_pin = D_01B0AC30;
    }
    a0r_95 = s0;
    __asm__ volatile("" : "+r"(a0r_95));
    u.m60i.a4 = va4;
    u.m60i.a0 = s1_pin;
    u.m60i.a5 = 0;
    func_01B17410(a0r_95);

    u.m60i.a0 = s1_pin;
    a0r_95 = s0;
    u.m60i.a1 = 0;
    func_01B173D8(a0r_95);
        return;
    }
    {    register u8 *v1r __asm__("$3");
    s32 a0i;
    s32 a1i;
    s32 a2i;
    void *v0p;
    float f21;
    float f20;
    RotObj_09641_c300 *s4;
    VecObj_09641_c300 *s2;
    void *s0;
    register u8 *s3 __asm__("$19");
    u8 *s1_hi;
    void *s5;
    register VecObj_09641_c300 *s6 __asm__("$22");
    float f0;
    register float f2 __asm__("$f2");
    register float f3 __asm__("$f3");
    Msg6P *v0m;
    AttachObj *s2a;
    register void *s4p __asm__("$20");

    f21 = 5.0f;
    v0p = op_oef2_a_get(D_01B00960, 5, 0);
    f20 = 1.0f;

    s4 = &D_01B051B0;
    TkSetVibrateStream(7, 2, v0p);
    __asm__("");

    s2_pin = &D_01B04F70;
    s3 = (u8 *)0x01B00000;
    __asm__("" : "+r"(s3));
    s2 = (VecObj_09641_c300 *)s2_pin;
    s0 = &u.s.m70;
    s3 += 3952;
    u.s.m70.p.a0 = s2;
    s5_pin = (EffObj *)0x01B00000;
    s1_hi = (u8 *)0x01B00000;
    __asm__("" : "+r"(s2), "+r"(s0), "+r"(s5_pin), "+r"(s1_hi) : "r"(s3));
    s1_pin = s1_hi + 19584;
    s5 = (void *)((u8 *)s5_pin + 22352);
    __asm__ volatile("" : "+r"(s1_pin));
    ((void **)s0)[1] = s3;
    a0r = s0;
    func_01B13488(a0r);
    __asm__("");

    s6 = s2 + 1;
    f1 = ((CamTargetObj_09641_c300 *)s1_pin)->z;
    a0r = s0;
    f0 = ((CamTargetObj_09641_c300 *)s1_pin)->y;
    f2 = 45.0f;
    __asm__("" :  : "f"(f2));
    f0 = f0 + f21;
    f3 = ((CamTargetObj_09641_c300 *)s1_pin)->x;
    f1 = f1 + f2;
    s2->w = f20;
    s2->x = f3;
    s2->y = f0;
    s2->z = f1;
    u.s.m70.p.a0 = s4;
    ((void **)s0)[1] = s3;
    func_01B13FF0(a0r);

    {
        s32 v0i = -6144;
        s4->y = 0;
        s4->x = v0i;
    }
    a0r = s0;
    s4->z = 0;
    u.s.m70.p.a0 = s6;
    ((void **)s0)[1] = s3;
    func_01B13488(a0r);

    v1r = D_01B05600;
    v0m = &u.s.m80;
    u.s.m80.a4 = s4;
    u.s.m80.a2 = v1r;
    a0r = v0m;
    __asm__("" : "+r"(v0m) :  : "memory");
    u.s.m80.a5 = s6;
    u.s.m80.a0 = s5;
    v0m->a1 = s3;
    u.s.m80.a3 = s2;
    func_01B14CA8(a0r);

    ((void **)s0)[1] = s3;
    {
        s32 actorId = D_01B00B84;
        a0r = s0;
        v0r.b = (u8 *)0x01B00000;
        u.s.m70.b.a3 = 0;
        __asm__ volatile("" : "+r"(v0r.b));
        v0r.b += 19344;
        u.s.m70.b.a2 = actorId;
        u.s.m70.b.a0 = v0r.b;
    }
    func_01B0FA30(a0r);

    v1r = (u8 *)&D_01B04B90_1;
    a0r = s0;
    __asm__("");
    u.s.m70.p.a1 = s5;
    u.s.m70.p.a0 = v1r;
    func_01B0F330(a0r);

    a0r = &D_01B04B90_2;
    v0r.s = 176;
    u.s.m70.i.a0 = a0r;
    ((struct { void *a0; s32 a1; } *)s0)->a1 = v0r.s;
    a0r = s0;
    func_01B0F5D0(a0r);

    __asm__("");
    v0r.b = (u8 *)&D_01B04B90_3;
    s2 = (VecObj_09641_c300 *)((u8 *)s2 + 80);
    u.s.m70.p.a1 = s2;
    a0r = s0;
    u.s.m70.p.a0 = v0r.b;
    func_01B0F138(a0r);

    v1r = (u8 *)&D_01B04B90_4;
    a0r = s0;
    u.s.m70.i.a1 = 0;
    u.s.m70.i.a0 = v1r;
    func_01B0F288(a0r);

    u.s.m70.i.a0 = &D_01B04B90_5;
    ((struct { void *a0; s32 a1; } *)s0)->a1 = 1;
    func_01B0F1A8(s0);

    v0r.b = (u8 *)&D_01B04B90_6;
    __asm__("" :  : "r"(v0r.b));
    op_et_bindeff(((CharObj_09641_c300 *)v0r.b)->p58);
    __asm__("");

    s2_pin = &D_01B04810;
    s4 = (RotObj_09641_c300 *)0x01B00000;
    s2a = (AttachObj *)s2_pin;
    v0r.b = (u8 *)0x01B00000;
    v1r = (u8 *)0x01B00000;
    s0 = &u.m60;
    u.m60.a0 = s2a;
    __asm__ volatile("" : "+r"(s4), "+r"(s2a), "+r"(v0r.b), "+r"(v1r), "+r"(s0));
    s4p = (u8 *)s4 + 3232;
    v0r.b += 3328;
    v1r += 3280;
    __asm__("");
    ((void **)s0)[3] = v0r.b;
    a0r = s0;
    ((void **)s0)[4] = v1r;
    ((void **)s0)[1] = s3;
    __asm__("" :  : "r"(a0r));
    ((void **)s0)[2] = s4p;
    func_01B16560(a0r);

    a0r = &D_01B04B90_7;
    v0r.s = 114;
    __asm__("" :  : "r"(a0r));
    v1r = ((CharObj_09641_c300 *)a0r)->p58;
    s2a->w154 = v0r.s;
    a0r = s0;
    __asm__("" :  : "r"(a0r));
    s2a->p150 = v1r;
    u.m60.a0 = &D_01B04CD0_0;
    ((void **)s0)[1] = s3;
    u.m60.a2 = s2a;
    func_01B13958(a0r);

    v0r.b = D_01B00960_1;
    a0r = &D_01B04CD0_1;
    f0 = 0.5f;
    __asm__("" :  : "f"(f0));
    ((CamTargetObj_09641_c300 *)a0r)->y = f21;
    v1r = (u8 *)&D_01B04CD0_2;
    __asm__("");
    ((CamTargetObj_09641_c300 *)v1r)->x = f0;
    *(s32 *)&((CamTargetObj_09641_c300 *)v1r)->z = 0;
    s1_pin = D_01B0AB50;
    ((void **)s0)[1] = s3;
    a0r = s0;
    ((void **)s0)[2] = s2a;
    u.m60i.a4 = v0r.b;
    v0r.s = 1;
    ((Msg6I *)s0)->a5 = v0r.s;
    u.m60.a0 = s1_pin;
    ((void **)s0)[3] = s4p;
    func_01B17410(a0r);

    u.m60.a0 = s1_pin;
    a0r = s0;
    u.m60.a1 = 0;
    func_01B173D8(a0r);

    ((void **)s0)[1] = D_01B00FB0;
    ((void **)s0)[2] = s4p;
    ((void **)s0)[3] = D_01B00D30;
    u.m60.a0 = p4330;
    EgdBlur2_init(s0);

    f0 = 128.0f;
    u.m60f.a0 = p4330;
    p4330->f30 = f0;
    ((Msg4F *)s0)->a3 = f20;
    *(volatile float *)&p4330->f28 = f0;
    *(volatile float *)&p4330->f24 = f0;
    *(volatile float *)&p4330->f20 = f0;
    *(volatile s32 *)&p4330->f2C = 0;
    *(volatile float *)&p4330->f38 = f0;
    *(volatile float *)&p4330->f34 = f0;
    *(volatile s32 *)&p4330->f3C = 0;
    *(volatile float *)&p4330->f60 = f20;
    *(volatile float *)&p4330->f64 = f20;
    u.m60f.a1 = 0;
    ((Msg4F *)s0)->a2 = f20;
    ego_color_scalar_fade_start(s0);
    }
}

static inline CamTargetObj_09641_c300 *call_func_01B13958_c0(void) {
    union {
        struct { void *a0; void *a1; void *a2; } m;
        u8 pad[0x38];
    } u;
    void *p2 = D_01B05600;
    register void *p1 __asm__("$2") = D_01B00F70;
    void **mp = (void **)&u.m;
    u8 *s0_hi;
    CamTargetObj_09641_c300 *c80;
    __asm__ volatile("" : "+r"(mp));
    u.m.a2 = p2;
    s0_hi = (u8 *)0x01B00000;
    mp[1] = p1;
    __asm__ volatile("" : "+r"(s0_hi));
    c80 = (CamTargetObj_09641_c300 *)(s0_hi + 0x4C80);
    u.m.a0 = c80;
    func_01B13958(mp);
    return c80;
}

static inline void do_case_10002_tail(void *vec1) {
    register void *r3p __asm__("$3");
    {
        struct { void *a0; void *a1; } m;
        r3p = &D_01B04B90_11;
        m.a1 = vec1;
        m.a0 = r3p;
        func_01B0F560(&m);
    }
    {
        register CharObj_09641_c300 *r12 __asm__("$4") = &D_01B04B90_12;
        CharObj_09641_c300 *r13 = &D_01B04B90_13;
        void *m;
        void **mp;
        *(volatile s32 *)&r12->w6C = 0;
        mp = &m;
        __asm__("" :  : "r"(r13));
        m = r13;
        func_01B0FBD8(mp);
    }
    r3p = &D_01B04B90_14;
    call_func_01B0FAD0((CharObj_09641_c300 *)r3p);
}

static inline CharObj_09641_c300 *ptr_char(CharObj_09641_c300 *p) {
    __asm__("" : "+r"(p));
    return p;
}

static inline CamTargetObj_09641_c300 *ptr_cam(CamTargetObj_09641_c300 *p) {
    return p;
}

static inline s32 read_s32_fresh(s32 *p) {
    return *p;
}

void aerospark_uw_scene_task(ArgC300 *arg)
{
    u8 pad10[0x40];
    float vec1[4];
    u8 pad50[0x10];
    CharObj_09641_c300 *p4AF0 = &D_01B04AF0;
    RotObj_09641_c300 *p51B0_91 = &D_01B051B0;
    FadeObj_09641_c300 *p4330 = &D_01B04330;
    register WorkC300 *w __asm__("$30") = arg->work;

    (void)pad10;
    (void)pad50;

loop:
    switch (w->state) {
    case 0:
    {
        CamTargetObj_09641_c300 *c80 = call_func_01B13958_c0();
        c80->x = 0.0f;
        c80->y = -50.0f;
        c80->z = 70.0f;
        w->w2C = 0;
        w->state++;
        break;
    }
    case 1:
        if (w->w2C >= 2) {
            w->state = 90;
        }
        break;
    case 90:
    {
        do_case(90, p4330);
        w->state++;
        break;
    }
    case 91:
        D_01B04F70.x = -10.0f;
        D_01B04F70.y = 0.0f;
        D_01B04F70.z = -60.0f;
        D_01B04F70.w = 1.0f;
        p51B0_91->x = 0;
        MsEffectSetMotion(D_01B00B84, 179);
        Ch_MotionSetHokan(ptr_char(&D_01B04B90_8)->p58, 0);
        w->w2C = 0;
        w->state++;
        break;
    case 92:
        if (w->w2C >= 32) {
            do_case(92, 0);
            w->w2C = 0;
            w->state++;
        }
        break;
    case 93:
        if (w->w2C >= 50) {
            p4330->f3C = 80.0f;
            p4330->f2C = 0;
            p4330->f60 = 1.0f;
            p4330->f64 = 0.95f;
            p4330->p70 = &D_01B04CD0;
            call_ego_color_scalar_fade_start(p4330, 0, 1.0f / 45.0f, 1.0f);
            w->state++;
        }
        break;
    case 94:
        if (w->w2C >= 53) {
            do_case(94, 0);
            w->state++;
        }
        break;
    case 95:
        if (w->w2C >= 60) {
            do_case(95, 0);
            w->state++;
        }
        break;
    case 96:
        if (w->w2C >= 100) {
            D_01B04970.f6C = 1.0f;
            D_01B04970.f68 = 1.0f;
            D_01B04970.f64 = 1.0f;
            D_01B04970.f60 = 1.0f;
            D_01B04970.f38 = 1.0f;
            D_01B04970.f34 = 1.0f;
            D_01B04970.f30 = 1.0f;
            call_EgoBgVal_start_fade_with_threshold(&D_01B04970, 0, 0.05f, 1.0f);
            w->state++;
        }
        break;
    case 97:
        if (w->w2C >= 125) {
            w->state = 10000;
            goto loop; /* DEBT(GOTO): state-machine redispatch; structured loop or fallthrough likely original */
        }
        break;
    case 10000:
        w->state = 10001;
        w->w2C = 0;
        /* fallthrough */
    case 10001:
        *(volatile s32 *)&D_01B0ACC0 = 10000;
        w->state++;
        break;
    case 10002:
        call_EgoNode_detach(p4330);
        call_EgoNdPart_free(D_01B061D0);
        call_func_01B17CD0(D_01B061D0);
        call_func_01B0F800(p4AF0, vec1);
        call_func_01B0F560(p4AF0, vec1);
        call_func_01B0FBD8(p4AF0);
        call_func_01B0FAD0(p4AF0);
        call_func_01B0F800(&D_01B04B90_10, vec1);
        do_case_10002_tail(vec1);
        call_EgoListItm_unlink(arg->p0);
        break;
    }

    w->w2C++;
    w->w28++;
}
