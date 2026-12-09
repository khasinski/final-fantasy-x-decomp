#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[0x18];
    s32 w34;        /* 0x34 */
    s32 w38;        /* 0x38 */
} ObjB008;

typedef struct {
    void *p0;
    ObjB008 *obj;
} ArgB008;

typedef struct {
    u8 pad00[0x20];
    float f20[4];   /* 0x20 */
    float f30;      /* 0x30 */
    float f34;      /* 0x34 */
    s32 w38;        /* 0x38 */
} Obj52D0;

typedef struct {
    u8 pad00[0x104];
    s32 w104;
    u8 pad108[0x188];
} Elem5450; /* size 0x290 */

typedef struct {
    Elem5450 elem[9];
    u8 pad1710[0x1710 - 9 * 0x290];
    s32 count;      /* 0x1710 */
} Obj5450;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} Fog6D40;

typedef struct {
    u8 pad00[0x20];
    float f20[4];
    float f30[3];
    u8 pad3C[4];
    void *p40;
} Obj7230;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    u8 pad30[0xC0];
    u8 padF0[0x20];
    float f110;
    float f114;
    float f118;
    float f11C;
} Obj7340;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[4];
} Obj7760Elem; /* size 0x30 */

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x44];
    float f80[4];
} Obj71E0;

typedef struct {
    u8 pad00[0x14C];
    u8 b14C;
} Obj80F0;

extern s32 D_01B0090C;
extern u8 D_01B00A60[];
extern u8 D_01B00AC0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D20[];
extern u8 D_01B00D60[];
extern Obj52D0 D_01B052D0;
extern u8 D_01B05310[];
extern Obj5450 D_01B05450;
extern u8 D_01B06BE0[];
extern Fog6D40 D_01B06D40;
extern u8 D_01B06E00[];
extern u8 D_01B070A0[];
extern Obj7230 D_01B07190;
extern Obj71E0 D_01B071E0;
extern Obj7230 D_01B07230;
extern Obj7340 D_01B07340;
extern u8 D_01B07430[];
extern Obj7760Elem D_01B07760[2];
extern u8 D_01B07FA0[];
extern u8 D_01B08040[];
extern Obj80F0 D_01B080F0;
extern u8 D_01B09BD8[];
extern u8 D_01B09DD0[];
extern float D_01B1B6E8;

extern s32 func_001B4E18(s32);
extern void func_001B5810(s32, s32);
extern u8 *func_001E4F58(s32, s32 *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A880(void *, void *);
extern void func_01B0ACA8(void *, void *);
extern void func_01B0D3C0(void *);
extern void func_01B0D728(void *);
extern void func_01B0DFF0(void *);
extern void func_01B0E010(void *);
extern void func_01B0E090(void *);
extern void func_01B0E0A8(void *);
extern void func_01B0E250(void *);
extern void func_01B0E2E0(void *);
extern void func_01B0E430(void *);
extern void func_01B0E4C0(void *);
extern void func_01B0E5D0(void *);
extern void func_01B0EBD0(void *);
extern void func_01B10F60(void *);
extern void func_01B11078(void *);
extern void func_01B110E8(void *);
extern void func_01B13E88(void *);
extern void func_01B13FB8(void *);
extern void func_01B14B40(void *);
extern void func_01B15010(void *);
extern void func_01B156A8(void *);
extern void func_01B16360(void *);
extern void func_01B1A390(void *);

typedef union {
    struct { void *p0; void *p4; } p;
    float f[2];
} Msg2;
typedef union {
    struct { void *p0; void *p4; void *p8; } p;
    float f[3];
} Msg3;
typedef union {
    struct { void *volatile p0; void *p4; void *volatile p8; } p;
    float f[3];
} Msg3V;
typedef union {
    struct { void *p0; void *p4; void *p8; void *pC; void *p10; void *p14; } p;
    s32 w[6];
} Msg6;
typedef struct { void *p0; void *p4; s32 w8; u8 bC; } MsgC1;
typedef struct { void *p0; void *p4; float f8; } MsgF1;
typedef struct { void *p0; float f4; s32 w8; s32 wC; } MsgF2;
typedef struct { void *p0; void *p4; s32 w8; s32 wC; u8 b10; u8 pad[3]; float f14; } MsgD728;

static inline void call_110e8(void *p0, void *p4, u8 *base90c, u8 bC) {
    MsgC1 m; MsgC1 *mp = &m;
    /* DEBT(REG): Keep the character-message address in a0 before filling its ID and flag. */
    register void *ra0 __asm__("$4");
    s32 w8;
    /* DEBT(ORDER): Make the resource pointer and message address available before loading the character ID. */
    __asm__ volatile("" : : "r"(p4), "r"(mp));
    w8 = *(s32 *)(base90c + 0x90C);
    /* DEBT(ORDER): Keep the resource-field store ahead of the call-argument move. */
    mp->p4 = p4; __asm__ volatile("");
    /* DEBT(ORDER): Materialize the argument address before storing the character owner. */
    ra0 = mp; __asm__("" : "+r"(ra0));
    /* DEBT(ORDER): Scheduling fence. Materialize the argument address before storing the character owner. */
    __asm__ volatile("");
    /* DEBT(ORDER): Keep the owner store before the ID and flag for 110E8. */
    m.p0 = p0; __asm__ volatile("");
    m.w8 = w8;
    m.bC = bC;
    func_01B110E8(ra0);
}
static inline void call_14b40(void *p0, void *p4) {
    Msg2 m;
    m.p.p0 = p0;
    m.p.p4 = p4;
    func_01B14B40(&m);
}
static inline void call_14b40_v(void *p0, void *p4) {
    /* DEBT(ORDER): Schedule the owner store before the resource field for this 14B40 call. */
    Msg2 m; Msg2 *mp = &m; *(void *volatile *)&m.p.p0 = p0; mp->p.p4 = p4; func_01B14B40(mp);
}
static inline void call_10f60(void *p0, void *p4) {
    Msg2 m; Msg2 *mp = &m;
    /* DEBT(REG): Carry the output-vector pointer in v0 until it is stored in message field 4. */
    register void *rv0 __asm__("$2") = p4;
    /* DEBT(REG): Place the two-field message address in a0 as the owner is stored. */
    register void *ra0 __asm__("$4");
    /* DEBT(ORDER): Materialize the output-vector pointer before the owner store. */
    __asm__("" : "+r"(rv0));
    /* DEBT(ORDER): Scheduling fence. Materialize the output-vector pointer before the owner store. */
    __asm__ volatile("");
    /* DEBT(ORDER): Keep the owner store before setting up the argument pointer. */
    m.p.p0 = p0; __asm__ volatile("");
    /* DEBT(ORDER): Set up the argument address before storing the output-vector pointer. */
    ra0 = mp; __asm__("" : "+r"(ra0));
    /* DEBT(ORDER): Scheduling fence. Set up the argument address before storing the output-vector pointer. */
    __asm__ volatile("");
    m.p.p4 = rv0;
    func_01B10F60(ra0);
}
static inline void call_10f60_p(void *p0, void *p4) {
    Msg2 m; Msg2 *mp = &m; m.p.p0 = p0; mp->p.p4 = p4; func_01B10F60(mp);
}
static inline void call_156a8_v(void *p0, void *p4) {
    /* DEBT(ORDER): Constrain the owner store ahead of the resource field for 156A8. */
    Msg2 m; Msg2 *mp = &m; *(void *volatile *)&m.p.p0 = p0; mp->p.p4 = p4; func_01B156A8(mp);
}
static inline void call_15010_v(void *p0, void *p4, void *p8) {
    Msg3 m;
    Msg3 *mp = &m;
    /* DEBT(ORDER): Store the owner before the resource in this 15010 message. */
    *(void *volatile *)&m.p.p0 = p0;
    /* DEBT(ORDER): Store the resource before filling the attachment field. */
    *(void *volatile *)&mp->p.p4 = p4;
    m.p.p8 = p8;
    func_01B15010(mp);
}
static inline void call_11078(void *p0, void *p4) {
    Msg2 m; Msg2 *mp = &m; m.p.p0 = p0; m.p.p4 = p4; func_01B11078(mp);
}
static inline void call_16360_80(void *p4, void *p10) {
    Msg6 m;
    m.p.p0 = D_01B07FA0;
    m.p.p4 = p4;
    m.p.p8 = D_01B00AC0;
    m.p.pC = &D_01B07340;
    m.p.p10 = p10;
    m.p.p14 = D_01B00A60;
    func_01B16360(&m);
}
static inline void call_16360_7790(Obj7760Elem *p7790, void *p4, void *pC, void *p10, void *p14) {
    Msg6 m; Msg6 *mp = &m;
    /* DEBT(REG): Hold the second rotation component (-0x2000) in v0 while constructing the six-field message. */
    register s32 rv0 __asm__("$2");
    /* DEBT(REG): Build the scene object at 01B080F0 in v1 for the first message field. */
    register u8 *rv1 __asm__("$3");
    /* DEBT(REG): Build the attachment at 01B07FA0 in a1 for the third message field. */
    register u8 *ra1 __asm__("$5");
    /* DEBT(REG): Keep the six-field message address in a0 before filling the three final arguments. */
    register void *ra0 __asm__("$4");
    /* DEBT(ORDER): Schedule the fourth pointer store ahead of loading the rotation constant. */
    m.p.pC = pC; __asm__ volatile("");
    /* DEBT(ORDER): Keep the rotation constant live before forming the scene-object address. */
    rv0 = -0x2000; __asm__("" : "+r"(rv0));
    /* DEBT(ORDER): Scheduling fence. Keep the rotation constant live before forming the scene-object address. */
    __asm__ volatile("");
    /* DEBT(ORDER): Emit the high half of the 01B080F0 address before storing the sixth pointer. */
    rv1 = (u8 *)0x01B10000; __asm__("" : "+r"(rv1));
    /* DEBT(ORDER): Scheduling fence. Emit the high half of the 01B080F0 address before storing the sixth pointer. */
    __asm__ volatile("");
    /* DEBT(ORDER): Keep the sixth pointer store ahead of setting the rotation. */
    mp->p.p14 = p14; __asm__ volatile("");
    /* DEBT(ORDER): Schedule the negative rotation store before finishing the scene-object address. */
    p7790->w24 = rv0; __asm__ volatile("");
    /* DEBT(ORDER): Finish the scene-object address before clearing the first rotation component. */
    rv1 -= 0x7F10; __asm__("" : "+r"(rv1));
    /* DEBT(ORDER): Scheduling fence. Finish the scene-object address before clearing the first rotation component. */
    __asm__ volatile("");
    /* DEBT(ORDER): Keep the first rotation clear before loading the attachment-address high half. */
    p7790->w20 = 0; __asm__ volatile("");
    /* DEBT(ORDER): Start forming the attachment address before clearing the third rotation component. */
    ra1 = (u8 *)0x01B00000; __asm__("" : "+r"(ra1));
    /* DEBT(ORDER): Scheduling fence. Start forming the attachment address before clearing the third rotation component. */
    __asm__ volatile("");
    /* DEBT(ORDER): Keep the third rotation clear before completing the attachment address. */
    p7790->w28 = 0; __asm__ volatile("");
    /* DEBT(ORDER): Complete the attachment address before storing the scene-object pointer. */
    ra1 += 0x7FA0; __asm__("" : "+r"(ra1));
    /* DEBT(ORDER): Scheduling fence. Complete the attachment address before storing the scene-object pointer. */
    __asm__ volatile("");
    /* DEBT(ORDER): Store the scene-object pointer before materializing the message argument. */
    m.p.p0 = rv1; __asm__ volatile("");
    /* DEBT(ORDER): Keep the message argument available before the remaining pointer stores. */
    ra0 = mp; __asm__("" : "+r"(ra0));
    /* DEBT(ORDER): Scheduling fence. Keep the message argument available before the remaining pointer stores. */
    __asm__ volatile("");
    mp->p.p4 = p4;
    m.p.p8 = ra1;
    m.p.p10 = p10;
    func_01B16360(ra0);
}
static inline void call_13e88(void *p0, void *p4) {
    Msg2 m; Msg2 *mp = &m; m.p.p0 = p0; mp->p.p4 = p4; func_01B13E88(mp);
}
static inline void call_13fb8(void *p0, void *p4, float f8) {
    MsgF1 message;
    message.p0 = p0;
    message.p4 = p4;
    message.f8 = f8;
    func_01B13FB8(&message);
}
static inline void call_0d728(void *p0, void *p4, s32 w8, s32 wC, u8 b10, float f14) {
    MsgD728 m; MsgD728 *mp = &m;
    /* DEBT(REG): Keep the scalar at offset 0x14 in f0 while preparing the D728 arguments. */
    register float ff __asm__("$f0") = f14;
    /* DEBT(REG): Carry the character ID in v0 until it is written to offset 8. */
    register s32 rv0 __asm__("$2") = w8;
    /* DEBT(REG): Materialize the D728 message address in a0 before filling its fields. */
    register void *ra0 __asm__("$4");
    /* DEBT(ORDER): Make the scalar and character ID available before the D728 argument-pointer move. */
    __asm__("" : "+f"(ff), "+r"(rv0));
    /* DEBT(ORDER): Scheduling fence. Make the scalar and character ID available before the D728 argument-pointer move. */
    __asm__ volatile("");
    /* DEBT(ORDER): Set up a0 before the resource and ID stores. */
    ra0 = mp; __asm__("" : "+r"(ra0));
    /* DEBT(ORDER): Scheduling fence. Set up a0 before the resource and ID stores. */
    __asm__ volatile("");
    mp->p4 = p4;
    m.w8 = rv0;
    /* DEBT(ORDER): Schedule the byte flag before the scalar store at offset 0x14. */
    m.b10 = b10; __asm__ volatile("");
    /* DEBT(ORDER): Preserve the scalar store before setting the message owner. */
    *(float volatile *)&mp->f14 = ff;
    /* DEBT(ORDER): Schedule the owner store before writing the last integer argument. */
    m.p0 = p0; __asm__ volatile("");
    m.wC = wC;
    func_01B0D728(ra0);
}
static inline void call_0d3c0(void *p0, void *p4, void *p8) {
    Msg3 m; Msg3 *mp = &m; m.p.p0 = p0; mp->p.p4 = p4; m.p.p8 = p8; func_01B0D3C0(mp);
}
static inline void call_15010_a(void) {
    Msg3 m; Msg3 *mp = &m;
    /* DEBT(REG): Build the attachment address 01B06BE0 in a2 for message offset 8. */
    register u8 *ra2 __asm__("$6");
    /* DEBT(REG): Build the owner address 01B07190 in a3 for the first message field. */
    register u8 *ra3 __asm__("$7");
    /* DEBT(REG): Build the resource address 01B00D00 in v0 for message offset 4. */
    register u8 *rv0 __asm__("$2");
    /* DEBT(ORDER): Start the attachment address before materializing the owner-address high half. */
    ra2 = (u8 *)0x01B00000; __asm__("" : "+r"(ra2));
    /* DEBT(ORDER): Scheduling fence. Start the attachment address before materializing the owner-address high half. */
    __asm__ volatile("");
    /* DEBT(ORDER): Start the owner address before completing the attachment pointer. */
    ra3 = (u8 *)0x01B00000; __asm__("" : "+r"(ra3));
    /* DEBT(ORDER): Scheduling fence. Start the owner address before completing the attachment pointer. */
    __asm__ volatile("");
    /* DEBT(ORDER): Complete the attachment pointer before completing the owner pointer. */
    ra2 += 0x6BE0; __asm__("" : "+r"(ra2));
    /* DEBT(ORDER): Scheduling fence. Complete the attachment pointer before completing the owner pointer. */
    __asm__ volatile("");
    /* DEBT(ORDER): Complete the owner pointer before starting the resource address. */
    ra3 += 0x7190; __asm__("" : "+r"(ra3));
    /* DEBT(ORDER): Scheduling fence. Complete the owner pointer before starting the resource address. */
    __asm__ volatile("");
    /* DEBT(ORDER): Start the resource address before storing the attachment pointer. */
    rv0 = (u8 *)0x01B00000; __asm__("" : "+r"(rv0));
    /* DEBT(ORDER): Scheduling fence. Start the resource address before storing the attachment pointer. */
    __asm__ volatile("");
    /* DEBT(ORDER): Keep the attachment store before completing the resource pointer. */
    m.p.p8 = ra2; __asm__ volatile("");
    /* DEBT(ORDER): Finish the resource pointer before storing the owner. */
    rv0 += 0x0D00; __asm__("" : "+r"(rv0));
    /* DEBT(ORDER): Scheduling fence. Finish the resource pointer before storing the owner. */
    __asm__ volatile("");
    /* DEBT(ORDER): Keep the owner store before publishing the resource pointer to 15010. */
    m.p.p0 = ra3; __asm__ volatile("");
    /* DEBT(ORDER): Constrain the resource-field store immediately before the 15010 call. */
    /* DEBT(ORDER): The trailing empty statement keeps the resource store ahead of dispatch. */
    *(void *volatile *)&mp->p.p4 = rv0; __asm__ volatile("");
    func_01B15010(mp);
}
static inline void call_15010(void *p0, void *p4, void *p8) {
    Msg3 m; Msg3 *mp = &m; m.p.p0 = p0; mp->p.p4 = p4; m.p.p8 = p8; func_01B15010(mp);
}
static inline void call_0e4c0(void *p0, void *p4, float f8) {
    MsgF1 m; MsgF1 *mp = &m; mp->p4 = p4; mp->f8 = f8; m.p0 = p0; func_01B0E4C0(mp);
}
static inline void call_0e090(void *p0, void *p4) {
    Msg2 m; m.p.p0 = p0; m.p.p4 = p4; func_01B0E090(&m);
}
static inline void call_0dff0(void *p0, void *p4) {
    Msg2 m; m.p.p0 = p0; m.p.p4 = p4; func_01B0DFF0(&m);
}
static inline void call_0e010(void *p0, void *p4) {
    Msg2 m; m.p.p0 = p0; m.p.p4 = p4; func_01B0E010(&m);
}
static inline void do_400_init(Obj71E0 *p71e0, u8 *p7430, Obj7760Elem *p7790, u8 *p5310, Obj52D0 *p52d0, float *vec40) {
    union {
        Msg2 pair;
        MsgF2 motion;
    } message;
    p71e0->f38 = -80.0f;
    *(float *)(p7430 + 0x24) = -14.0f;
    *(float *)(p7430 + 0x28) = 0.0f;
    *(float *)(p7430 + 0x20) = 0.0f;
    p7790->w20 = -0x3000;
    p7790->w24 = 0x1000;
    p7790->w28 = 0;
    p71e0->f30 = 0.0f;
    p71e0->f34 = 0.0f;
    vec40[0] = 0.0f;
    vec40[1] = 0.0f;
    vec40[2] = 0.0f;

    message.pair.p.p0 = p5310;
    message.pair.p.p4 = vec40;
    func_01B0E2E0(&message.pair);

    message.motion.p0 = p5310;
    message.motion.f4 = 786.0f;
    message.motion.w8 = 0;
    message.motion.wC = 0;
    func_01B0E430(&message.motion);

    message.pair.p.p0 = p5310;
    message.pair.p.p4 = 0;
    func_01B0E250(&message.pair);
    message.pair.p.p0 = p5310;
    message.pair.p.p4 = p52d0;
    func_01B0DFF0(&message.pair);
}
static inline void call_0e430(void *p0, float f4, s32 w8, s32 wC) {
    MsgF2 m; MsgF2 *mp = &m; m.p0 = p0; mp->f4 = f4; m.w8 = w8; m.wC = wC; func_01B0E430(mp);
}
static inline void call_0e250(void *p0, void *p4) {
    Msg2 m; m.p.p0 = p0; m.p.p4 = p4; func_01B0E250(&m);
}
static inline void call_0e0a8_f(void *p0, float f4) {
    MsgF2 m; MsgF2 *mp = &m; m.p0 = p0; mp->f4 = f4; func_01B0E0A8(mp);
}
static inline void call_0e0a8(void *p0, void *p4) {
    Msg2 m; m.p.p0 = p0; m.p.p4 = p4; func_01B0E0A8(&m);
}

void func_01B0B008(ArgB008 *s0)
{
    float mat00[16];
    float vec40[4];
    Obj71E0 *p71e0;
    Obj71E0 *p71e0_b;
    u8 *p7430;
    u8 *p7430_b;
    u8 *p70a0;
    u8 *p70a0_b;
    Obj7760Elem *p7760;
    Obj7760Elem *p7790;
    Fog6D40 *p6d40;
    u8 *p5310;
    Obj52D0 *p52d0;
    Obj7340 *p7340;
    Obj7230 *p7190;
    Obj80F0 *p80f0;
    u8 *p6e00;
    Obj5450 *p5450;
    u8 *p7fa0;
    Obj7230 *p7230;
    ObjB008 *s3;
    s32 clob;
    p71e0 = &D_01B071E0;
    p71e0_b = p71e0 + 1;
    p7430 = D_01B07430;
    p7430_b = p7430 + 1;
    p70a0 = D_01B070A0;
    p70a0_b = p70a0 + 1;
    p7760 = &D_01B07760[0];
    /* DEBT(FAKE): This output has no program value. Its sole consumer constrains allocation of the fog pointer. */
    __asm__("" : "=r"(clob));
    p7790 = p7760 + 1;
    p6d40 = &D_01B06D40;
    /* DEBT(FAKE): Tie the fog pointer to the dummy output to reproduce its live range at state dispatch. */
    __asm__("" : "+r"(p6d40) : "r"(clob));
    p52d0 = &D_01B052D0;
    p5310 = D_01B05310;
    p7340 = &D_01B07340;
    p7190 = &D_01B07190;
    p80f0 = &D_01B080F0;
    p6e00 = D_01B06E00;
    p5450 = &D_01B05450;
    p7fa0 = D_01B07FA0;
    p7230 = &D_01B07230;
    s3 = s0->obj;

    switch (s3->state) {
    case 0:
        s3->state = 1;
        break;
    case 1:
        break;

    case 410: {
        u8 *list;
        s32 i;
        float f1_0;
        float m40;
        {
            /* DEBT(FAKE): Reserve v0 as a dummy output to reproduce register pressure before loading the character ID. */
            /* DEBT(REG): Reserve v0 as a dummy output to reproduce register pressure before loading the character ID. */
            register s32 dv0 __asm__("$2");
            /* DEBT(FAKE): Reserve v1 as a second dummy output before loading the character ID. */
            /* DEBT(REG): Reserve v1 as a second dummy output before loading the character ID. */
            register s32 dv1 __asm__("$3");
            u8 *base90c;
            /* DEBT(FAKE): These empty outputs manufacture the v0/v1 dependencies for the ID-base expression. */
            __asm__ volatile("" : "=r"(dv0), "=r"(dv1));
            base90c = (u8 *)0x01B00000;
            /* DEBT(FAKE): Consume the dummy outputs while forming the base used to load D_01B0090C. */
            __asm__ volatile("" : "+r"(base90c) : "r"(dv0), "r"(dv1));
            call_110e8(p70a0, D_01B00D20, base90c, 0);
        }
        f1_0 = 1.0f;
        /* DEBT(FAKE): Keep three otherwise unused one-past pointers live across character setup to reproduce allocation. */
        __asm__("" : : "g"(p71e0_b), "g"(p7430_b), "g"(p70a0_b));
        m40 = -40.0f;
        func_01B0A880(D_01B09DD0, p70a0);
        call_14b40(p7340, D_01B00D20);
        call_10f60(p70a0, p7430 - 0xD0);
        /* DEBT(ORDER): Constrain the scale store to occur between the output-vector and attachment calls. */
        *(float volatile *)&p7340->f2C = f1_0;
        call_156a8_v(p7760, D_01B00D20);
        call_11078(p70a0, &p7760->w20);
        call_16360_80(D_01B00D20, p7760);
        call_13e88(p6d40, D_01B00D60);
        p6d40->f30 = 0.5f;
        p6d40->f6C = 0.5f;
        p6d40->f68 = 0.5f;
        p6d40->f64 = 0.5f;
        p6d40->f60 = 0.5f;
        p6d40->f38 = 0.5f;
        p6d40->f34 = 0.5f;
        call_13fb8(p6d40, 0, f1_0);
        call_0d728(p5450, D_01B00D20, D_01B0090C, 0, 0, -112.0f);
        func_01B0ACA8(D_01B09BD8, p5450);
        call_0d3c0(p6e00, D_01B00D20, p5450);
        call_15010_a();
        {
            /* DEBT(REG): Hold the first position component (-0.55) in f1 for the object at 01B07190. */
            register float f1 __asm__("$f1") = -0.55f;
            /* DEBT(REG): Build the position destination 01B07190 in v0 while loading its three components. */
            register u8 *q7190 __asm__("$2");
            /* DEBT(REG): Hold the second position component (15.0) in f2. */
            register float f2 __asm__("$f2");
            /* DEBT(REG): Hold the third position component (-0.1) in f0. */
            register float f0 __asm__("$f0");
            /* DEBT(ORDER): Load the first position component before starting the destination address. */
            __asm__("" : "+f"(f1));
            /* DEBT(ORDER): Scheduling fence. Load the first position component before starting the destination address. */
            __asm__ volatile("");
            /* DEBT(ORDER): Keep the destination-address high half before loading the second component. */
            q7190 = (u8 *)0x01B00000; __asm__("" : "+r"(q7190));
            /* DEBT(ORDER): Scheduling fence. Keep the destination-address high half before loading the second component. */
            __asm__ volatile("");
            /* DEBT(ORDER): Load the second component before completing the destination address. */
            f2 = 15.0f; __asm__("" : "+f"(f2));
            /* DEBT(ORDER): Scheduling fence. Load the second component before completing the destination address. */
            __asm__ volatile("");
            /* DEBT(ORDER): Complete the destination address before loading the third component. */
            q7190 += 0x7190; __asm__("" : "+r"(q7190));
            /* DEBT(ORDER): Scheduling fence. Complete the destination address before loading the third component. */
            __asm__ volatile("");
            /* DEBT(ORDER): Make the third component available before the three position stores. */
            f0 = -0.1f; __asm__("" : "+f"(f0));
            /* DEBT(ORDER): Store the first position component before the third. */
            *(float volatile *)&((Obj7230 *)q7190)->f30[0] = f1;
            /* DEBT(ORDER): Store the third position component before the second. */
            *(float volatile *)&((Obj7230 *)q7190)->f30[2] = f0;
            /* DEBT(ORDER): Keep the second position component last before the next scene call. */
            *(float volatile *)&((Obj7230 *)q7190)->f30[1] = f2;
        }
        call_14b40_v(p7430, D_01B00D20);
        {
            float f28 = D_01B1B6E8;
            /* DEBT(REG): Hold the first object-space coordinate (-10) in f1 for the 7430 vector. */
            register float f1 __asm__("$f1") = -10.0f;
            /* DEBT(REG): Hold the second object-space coordinate (-18) in f0 for the 7430 vector. */
            register float f0 __asm__("$f0") = -18.0f;
            /* DEBT(ORDER): Prepare all three spatial components before writing the four-component vector. */
            __asm__("" : "+f"(f1), "+f"(f0), "+f"(f28));
            /* DEBT(ORDER): Write the 7430 vector starting with the first spatial component. */
            *(float volatile *)(p7430 + 0x20) = f1;
            /* DEBT(ORDER): Write the second component between the first and third. */
            *(float volatile *)(p7430 + 0x24) = f0;
            /* DEBT(ORDER): Write the ROM-sourced third component before the homogeneous coordinate. */
            *(float volatile *)(p7430 + 0x28) = f28;
            /* DEBT(ORDER): Finish the vector with its homogeneous coordinate before the attachment call. */
            *(float volatile *)(p7430 + 0x2C) = f1_0;
        }
        call_156a8_v(p7790, D_01B00D20);
        call_16360_7790(p7790, D_01B00D20, p7430, p7790, D_01B00A60);
        call_15010(p7230, D_01B00D20, p7fa0);
        {
            /* DEBT(REG): Hold the first source component in f2 across the other two vector loads. */
            /* DEBT(ORDER): Preserve the source-vector load order before the destination is updated. */
            register float f2 __asm__("$f2") = *(float volatile *)(p7430 + 0x20);
            /* DEBT(REG): Hold the second source component in f0 across the third vector load. */
            /* DEBT(ORDER): Preserve the source-vector load order before the destination is updated. */
            register float f0 __asm__("$f0") = *(float volatile *)(p7430 + 0x24);
            /* DEBT(REG): Hold the third source component in f1 while writing the destination vector. */
            /* DEBT(ORDER): Preserve the source-vector load order before the destination is updated. */
            register float f1 __asm__("$f1") = *(float volatile *)(p7430 + 0x28);
            /* DEBT(ORDER): Write the copied first coordinate before the other two. */
            *(float volatile *)&p7230->f30[0] = f2;
            /* DEBT(ORDER): Keep the copied second coordinate between the first and third stores. */
            *(float volatile *)&p7230->f30[1] = f0;
            /* DEBT(ORDER): Complete the copied vector before calling 15010. */
            *(float volatile *)&p7230->f30[2] = f1;
        }
        call_15010_v(p71e0, D_01B00D20, p80f0);
        p71e0->f30 = 0.0f;
        p71e0->f34 = 0.0f;
        p71e0->f38 = m40;
        call_0e4c0(p5310, D_01B00D20, 786.0f);
        call_0e090(p5310, 0);
        call_0dff0(p5310, p7230);
        call_0e010(p5310, p71e0);
        {
            /* DEBT(REG): Stage the final camera position Z value in f0 before loading X and Y. */
            register float f0 __asm__("$f0") = 11.155029296875f;
            /* DEBT(REG): Carry the final camera position X value in f3 until the vector store. */
            register float f3 __asm__("$f3");
            /* DEBT(REG): Carry the final camera position Y value in f1 until the vector store. */
            register float f1 __asm__("$f1");
            /* DEBT(REG): Hold the vertical offset (-14) in f2 across the camera position writes. */
            register float f2 __asm__("$f2");
            /* DEBT(ORDER): Write the final Z coordinate before preparing X and Y. */
            *(float volatile *)&p7230->f30[2] = f0;
            f3 = -2.04531002044677734375f;
            f1 = -35.2983856201171875f;
            /* DEBT(ORDER): Clear the 80F0 object flag between the position constants and the vector stores. */
            *(u8 volatile *)&p80f0->b14C = 0;
            f2 = -14.0f;
            p7230->f30[0] = f3;
            p7230->f30[1] = f1;
            *(float *)(p7430 + 0x20) = 0.0f;
            *(float *)(p7430 + 0x24) = f2;
            *(float *)(p7430 + 0x28) = 0.0f;
            p71e0->f38 = m40;
            /* DEBT(ORDER): Publish the attachment after writing the camera position and vertical offset. */
            *(void *volatile *)&p7230->p40 = p7fa0;
        }
        p7790->w20 = -0x3000;
        p7790->w24 = 0x1000;
        p7790->w28 = 0;
        p71e0->f30 = 0.0f;
        p71e0->f34 = 0.0f;
        {
            s32 cntA0;
            list = func_001E4F58(0x10, &cntA0);
            for (i = 0; i < cntA0; list++, i++) {
                s32 id = *list;
                if (id != D_01B0090C) {
                    s32 n = p5450->count;
                    s32 j;
                    for (j = 0; j < n; j++) {
                        if (id == ((Elem5450 *)((u8 *)p5450 + j * 0x290))->w104) {
                            goto next_chr;
                        }
                    }
                    switch (func_001B4E18(id)) {
                    case 0x106A:
                    case 0x10F8:
                    case 0x10FA:
                        break;
                    default:
                        func_001B5810(*list, 0);
                        break;
                    }
                }
next_chr:
                ;
            }
        }
        s3->state++;
        /* fallthrough */
    }
    case 411:
        s3->w38 = 0;
        s3->state++;
        /* fallthrough */
    case 412:
        p71e0->f38 -= 1.0f;
        if (s3->w38 >= 40) {
            s3->state++;
        }
        break;

    case 413:
        break;

    case 400:
        do_400_init(p71e0, p7430, p7790, p5310, p52d0, vec40);
        s3->state++;
        break;

    case 401:
        call_0e0a8_f(p5310, 0.9f);
        s3->state++;
        /* fallthrough */
    case 402:
        p52d0->f34 += 7.0f;
        if (p52d0->w38 & 1) {
            p7230->p40 = D_01B00AC0;
            func_002DD0B0(p7230->f30, p52d0->f20);
            call_0dff0(p5310, p7230);
            s3->state++;
        }
        break;
    case 403:
        break;

    case 700: {
        float *f80;
        call_0e0a8(p5310, 0);
        f80 = p71e0->f80;
        func_002DD0B0(f80, p6e00 + 0x20);
        call_10f60_p(p70a0, vec40);
        p7230->f30[1] = vec40[1] - 20.0f;
        func_002DCF48(mat00, (u8 *)p80f0 - 0xB0);
        func_002DCE08(p7430 + 0x20, mat00, f80);
        p7790->w20 = 0x2000;
        p7790->w24 = -0x1000;
        p7790->w28 = 0;
        p71e0->f38 = 150.0f;
        p71e0->f34 = 0.0f;
        p71e0->f30 = 0.0f;
        s3->state++;
        break;
    }

    case 701:
        break;

    case 10000: {
        void *mA4 = p5310;
        void *mA8;
        void *mAC;
        func_01B0EBD0(&mA4);
        mA8 = p5310;
        func_01B0E5D0(&mA8);
        mAC = s0->p0;
        func_01B1A390(&mAC);
        break;
    }
    }

    s3->w38++;
    s3->w34++;
}
