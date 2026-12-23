/* PAL 0x01B03BF8..0x01B04398 (1,952 B), MATCHED. Antigravity effect dispatcher. */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern s32 MsEffectCheckMotion(s32 a0);
typedef struct Sub0D0 {
    u8 pad00[0x20];
    u8 sub20[0xC];
    float f2C;
} Sub0D0; /* size 0x30 */

typedef struct Sub100_09629 {
    u8 pad00[0x20];
    u8 sub20[0x10];
} Sub100_09629; /* size 0x30 */

typedef struct Sub130_09629 {
    u8 pad00[0x20];
    s32 w20;
    float f24;
    float f28;
    float f2C;
} Sub130_09629; /* size 0x30 */

typedef struct Sub160 {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} Sub160; /* size 0x30 */

typedef struct Sub190 {
    u8 pad00[0x20];
    u8 sub20[0x10];
} Sub190; /* size 0x30 */

typedef struct Sub1C0 {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
} Sub1C0; /* size 0x30 */

typedef struct Sub590 {
    u8 pad00[0x2C];
    u32 w2C;
    u8 pad30[0x8];
} Sub590; /* size 0x38 */

typedef struct Sub1660 {
    u8 data[0x44];
} Sub1660;

typedef struct Obj3BF8 {
    u8 pad00[0x18];
    u32 state; /* 0x18 */
    s32 timer; /* 0x1C */
    s32 cnt;   /* 0x20 */
    u8 pad24[0xC];
    u8 sub030[0xA0];  /* 0x30 */
    Sub0D0 sub0D0;    /* 0xD0 */
    Sub100_09629 sub100;    /* 0x100 */
    Sub130_09629 sub130;    /* 0x130 */
    Sub160 sub160;    /* 0x160 */
    Sub190 sub190;    /* 0x190 */
    Sub1C0 sub1C0;    /* 0x1C0 */
    u8 sub1F0[0x150]; /* 0x1F0 */
    u8 sub340[0x150]; /* 0x340 */
    u8 sub490[0x100]; /* 0x490 */
    Sub590 sub590;    /* 0x590 */
    u8 sub5C8[0x38];  /* 0x5C8 */
    u8 sub600[0xE6C]; /* 0x600 */
    s32 w146C;        /* 0x146C */
    u8 pad1470[0x10];
    u8 sub1480[0x100];  /* 0x1480 */
    u8 sub1580[0xE0];   /* 0x1580 */
    Sub1660 sub1660[8]; /* 0x1660..0x187F */
    u8 sub1880[0x40];   /* 0x1880 */
} Obj3BF8;

typedef struct Arg3BF8 {
    void *p00;
    Obj3BF8 *p04;
} Arg3BF8;

typedef struct Msg6018 {
    void *p00;
    void *p04;
    s32 w08;
    u8 b0C;
    u8 pad0D[3];
} Msg6018;

extern s32 D_01B00664;
extern u8 D_01B00780[];
extern u8 D_01B00810[];
extern u8 D_01B0E470[];
extern void *D_01B0E49C;
extern u8 D_01B0E4A0[];

struct Chr;
extern struct Chr *MsGetChrHandle(s32 id);
extern s32 Ch_SetCalcNorm(struct Chr *chr, s32 v);
extern s32 MsSetChrVisible(s32 a0, s32 a1);
extern u8 *MsGetBattleList(s32 a0, s32 *a1);

extern void draws_sword_blade_trail_start(void *a0, void *a1);
extern void draws_sword_fp_enable_start(void *a0, s32 a1);
extern void draws_sword_aura_fp_start(void *a0);
extern void draws_sword_chr_glow_start(void *a0, void *a1, void *a2, void *a3, s32 a4);
extern void draws_sword_light_pulse_start(void *a0, void *a1, void *a2);
extern void func_01B05720(void *msg);
extern void func_01B05C60(void *msg);
extern void func_01B05FA8(void *msg);
extern void func_01B06018(void *msg);
extern void func_01B060B8(void *msg);
extern void func_01B061C0(void *msg);
extern void func_01B08DB8(void *msg);
extern void func_01B09288(void *msg);
extern void func_01B09F40(void *msg);
extern void func_01B0C0A0(void *msg);

static __inline__ void call_6018(void *p0, void *p1, s32 p2, u8 p3)
{
    Msg6018 m;
    m.p04 = p1;
    m.w08 = p2;
    m.p00 = p0;
    m.b0C = p3;
    func_01B06018(&m);
}

static __inline__ void call_8db8(void *p0, void *p1)
{
    void *m[2];
    m[0] = p0;
    m[1] = p1;
    func_01B08DB8(m);
}

static __inline__ void call_5c60(void *p0, void *p1)
{
    void *m[2];
    m[0] = p0;
    m[1] = p1;
    func_01B05C60(m);
}

static __inline__ void call_9288(void *p0, void *p1)
{
    void *m[2];
    m[0] = p0;
    m[1] = p1;
    func_01B09288(m);
}

static __inline__ void call_5fa8(void *p0, void *p1)
{
    void *m[2];
    m[0] = p0;
    m[1] = p1;
    func_01B05FA8(m);
}

static __inline__ void call_5720(void *p0, void *p1)
{
    void *m[2];
    m[0] = p0;
    m[1] = p1;
    func_01B05720(m);
}

static __inline__ void call_9f40(void *p0, void *p1, void *p2, void *p3, void *p4, void *p5)
{
    void *m[6];
    m[0] = p0;
    m[3] = p3;
    m[4] = p4;
    m[5] = p5;
    m[1] = p1;
    m[2] = p2;
    func_01B09F40(m);
}

static __inline__ void call_b830(void *p0, void *p1, void *p2, void *p3, void *p4, void *p5)
{
    void *m[6];
    m[2] = p2;
    m[3] = p3;
    m[4] = p4;
    m[0] = p0;
    m[1] = p1;
    m[5] = p5;
    func_01B0B830(m);
}

static __inline__ void call_b7f8(void *p0, void *p1)
{
    void *m[2];
    m[0] = p0;
    m[1] = p1;
    func_01B0B7F8(m);
}

static __inline__ void call_c0a0(void *p0, void *p1, void *p2, void *p3, void *p4, void *p5)
{
    void *m[6];
    m[1] = p1;
    m[0] = p0;
    m[2] = p2;
    m[3] = p3;
    m[4] = p4;
    m[5] = p5;
    func_01B0C0A0(m);
}

static __inline__ void call_61c0(void *p0)
{
    void *m[1];
    m[0] = p0;
    func_01B061C0(m);
}

static __inline__ void call_60b8(void *p0)
{
    void *m[1];
    m[0] = p0;
    func_01B060B8(m);
}

static __inline__ void call_d0f8(void *p0)
{
    void *m[1];
    m[0] = p0;
    EgoListItm_unlink(m);
}

void draws_sword_scene_task(Arg3BF8 *a0)
{
    register void *r_3_1 __asm__("$3");
    register void *r_5_1 __asm__("$5");
    union {
        struct {
            u8 pad00[0x10];
            union {
                Msg6018 m6018;
                void *w[6];
            } m10;
        } a;
        struct {
            u8 pad00[0x20];
            void *w[6];
        } m20;
    } st;
    s32 cnt0;
    s32 cnt10;
    s32 cnt10000_a;
    s32 cnt10000_b;
    void *m1[1];
    void *m2[1];
    void *m3[1];
    Obj3BF8 *fp = a0->p04;

retry:
    switch (fp->state) {
    case 0: {
        void **s0 = st.a.m10.w;

        ((Msg6018 *)s0)->p04 = D_01B00A38;
        st.a.m10.m6018.w08 = D_01B00664;
        {
        Sub0D0 *p0d0 = &fp->sub0D0;
        Sub190 *p190 = &fp->sub190;
        st.a.m10.m6018.p00 = fp->sub030;
        st.a.m10.m6018.b0C = 0;
        func_01B06018(s0);

        st.a.m10.w[0] = p0d0;
        s0[1] = D_01B00A38;
        func_01B08DB8(s0);

        st.a.m10.w[0] = fp->sub030;
        st.a.m10.w[1] = fp->sub0D0.sub20;
        func_01B05C60(s0);
        {
        float f20 = 1.0f;
        fp->sub0D0.f2C = f20;

        st.a.m10.w[0] = p190;
        s0[1] = D_01B00A38;
        func_01B09288(s0);

        st.a.m10.w[0] = fp->sub030;
        st.a.m10.w[1] = fp->sub190.sub20;
        func_01B05FA8(s0);

        st.a.m10.w[0] = &fp->sub100;
        s0[1] = D_01B00A38;
        func_01B08DB8(s0);

        st.a.m10.w[0] = fp->sub030;
        st.a.m10.w[1] = fp->sub100.sub20;
        func_01B05720(s0);

        {
            register void *s2p __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
            {
                void **v0 = st.m20.w;
                void *t = fp->sub1F0;
                s2p = D_01B00810;
                st.m20.w[0] = t;
                __asm__("" : "+r"(s2p) : "r"(v0), "r"(&fp->sub100), "m"(st.m20.w[0]));
                st.m20.w[3] = p0d0;
                st.m20.w[4] = p190;
                st.m20.w[5] = &fp->sub100;
                v0[1] = D_01B00A38;
                v0[2] = s2p;
                func_01B09F40(v0);
            }

            st.a.m10.w[0] = &fp->sub130;
            s0[1] = D_01B00A38;
            func_01B08DB8(s0);
            {
                float f1 = -30.0f;
                float f0 = 5.0f;
                fp->sub130.w20 = 0;
                __asm__("" : "+f"(f1), "+f"(f0) : "m"(fp->sub130.f2C)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                fp->sub130.f2C = f20;
                fp->sub130.f24 = f1;
                fp->sub130.f28 = f0;
            }

            st.a.m10.w[0] = &fp->sub1C0;
            s0[1] = D_01B00A38;
            func_01B09288(s0);
            fp->sub1C0.w20 = 0;
            fp->sub1C0.w24 = 0;
            fp->sub1C0.w28 = 0;

            st.a.m10.w[0] = &fp->sub160;
            s0[1] = D_01B00A38;
            func_01B08DB8(s0);
            {
                float f0 = 8.0f;
                void *v1p;
                r_5_1 = D_01B00618;
                __asm__("" : "+r"(r_5_1) : "f"(f0));
                v1p = D_01B00780;
                s0[2] = s2p;
                __asm__("" : "+f"(f20) : "r"(r_5_1), "m"(s0[2]));
                fp->sub160.f28 = f20;
                fp->sub160.f20 = f20;
                fp->sub160.f24 = f20;
                __asm__("" : "+f"(f20), "+f"(f0) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                fp->sub160.f2C = f0;
                s0[3] = v1p;
                st.a.m10.w[4] = r_5_1;
                st.a.m10.w[0] = &fp->sub590;
                s0[1] = D_01B00A38;
                st.a.m10.w[5] = 0;
                func_01B0B830(s0);
            }
        }
        }
        }
        {
            s32 v0w = fp->sub590.w2C;
            st.a.m10.w[0] = &fp->sub590;
            fp->sub590.w2C = v0w | 6;
            st.a.m10.w[1] = 0;
            func_01B0B7F8(s0);
        }

        s0[1] = D_01B00A38;
        st.a.m10.w[0] = fp->sub340;
        st.a.m10.w[2] = fp->sub1F0;
        st.a.m10.w[3] = &fp->sub130;
        st.a.m10.w[4] = &fp->sub1C0;
        st.a.m10.w[5] = &fp->sub160;
        func_01B09F40(s0);

        {
            u8 *p;
            s32 i;
            p = MsGetBattleList(11, &cnt0);
            for (i = 0; i < cnt0; i++) {
                Ch_SetCalcNorm(MsGetChrHandle(*p++), 1);
            }
        }

        fp->state = 40;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }

    case 40:
        draws_sword_fp_enable_start(&fp->sub1660[0], 0);
        fp->cnt = 30;
        fp->state++;
        break;

    case 41:
        if (fp->cnt <= 0) {
            draws_sword_fp_enable_start(&fp->sub1660[1], 1);
            fp->cnt = 30;
            fp->state++;
        }
        break;

    case 42:
        if (fp->cnt <= 0) {
            draws_sword_fp_enable_start(&fp->sub1660[2], 2);
            fp->cnt = 30;
            fp->state++;
        }
        break;

    case 43:
        if (fp->cnt <= 0) {
            draws_sword_fp_enable_start(&fp->sub1660[3], 3);
            fp->cnt = 30;
            fp->state++;
        }
        break;

    case 44:
        if (fp->cnt <= 0) {
            draws_sword_fp_enable_start(&fp->sub1660[4], 4);
            fp->cnt = 30;
            fp->state++;
        }
        break;

    case 45:
        if (fp->cnt <= 0) {
            draws_sword_fp_enable_start(&fp->sub1660[5], 5);
            fp->cnt = 30;
            fp->state++;
        }
        break;

    case 46:
        if (fp->cnt <= 0) {
            draws_sword_fp_enable_start(&fp->sub1660[6], 6);
            fp->cnt = 30;
            fp->state++;
        }
        break;

    case 47:
        if (fp->cnt <= 0) {
            draws_sword_fp_enable_start(&fp->sub1660[7], 7);
            fp->cnt = 50;
            fp->state++;
        }
        break;

    case 48:
        if (fp->cnt <= 0) {
            draws_sword_aura_fp_start(fp->sub1880);
            fp->cnt = 70;
            fp->state = 10;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10:
        if (fp->cnt <= 0) {
            u8 *p;
            s32 i;

            draws_sword_chr_glow_start(fp->sub1480, fp->sub030, fp->sub1F0, D_01B0E4A0, 0x60000);
            draws_sword_light_pulse_start(fp->sub1580, fp->sub030, fp->sub1F0);
            p = MsGetBattleList(9, &cnt10);
            for (i = 0; i < cnt10; i++) {
                MsSetChrVisible(*p++, 0);
            }
            MsEffectSetMotion(D_01B00664, 0xDA);
            fp->cnt = 100;
            fp->state++;
        }
        /* fallthrough */

    case 11:
        if (fp->cnt <= 0) {
            void **s0;
            {
                register void *a2p __asm__("$6");
                void *sub5c8 = fp->sub5C8;
                void *sub340 = fp->sub340;
                s0 = st.a.m10.w;
                r_3_1 = D_01B00A38;
                r_5_1 = D_01B00780;
                a2p = D_01B00618;
                s0[1] = r_3_1;
                s0[3] = r_5_1;
                st.a.m10.w[4] = a2p;
                s0[5] = (void *)2;
                st.a.m10.w[0] = sub5c8;
                st.a.m10.w[2] = sub340;
                func_01B0B830(s0);

                st.a.m10.w[0] = sub5c8;
                st.a.m10.w[1] = 0;
                func_01B0B7F8(s0);

                a2p = D_01B0E49C;
                s0[1] = D_01B00A58;
                st.a.m10.w[0] = fp->sub490;
                r_5_1 = D_01B0E470;
                st.a.m10.w[2] = sub340;
                st.a.m10.w[3] = a2p;
                s0[4] = r_5_1;
                st.a.m10.w[5] = 0;
                func_01B0C0A0(s0);
            }

            draws_sword_blade_trail_start(fp->sub600, fp->sub030);
            fp->cnt = 120;
            fp->state++;
        }
        break;

    case 12:
        if (fp->cnt <= 0) {
            fp->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        if (MsEffectCheckMotion(D_01B00664) != 0) {
            u8 *p;
            s32 i;

            fp->w146C = 10000;
            p = MsGetBattleList(9, &cnt10000_a);
            for (i = 0; i < cnt10000_a; i++) {
                MsSetChrVisible(*p++, 1);
            }
            p = MsGetBattleList(11, &cnt10000_b);
            for (i = 0; i < cnt10000_b; i++) {
                Ch_SetCalcNorm(MsGetChrHandle(*p++), 0);
            }
            m1[0] = fp->sub030;
            func_01B061C0(m1);
            m2[0] = fp->sub030;
            func_01B060B8(m2);
            m3[0] = a0->p00;
            EgoListItm_unlink(m3);
        }
        break;
    }

    fp->cnt--;
    fp->timer++;
}
