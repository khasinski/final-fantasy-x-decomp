#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 *f1C;
    u8 pad20[0x0C];
    int f2C;
    int f30;
    int f34;
    u8 f38[8][0x38];
} ObjC780;

typedef struct {
    void *f00;
    ObjC780 *obj;
} MsgC780;

extern void *D_01B00848;
extern u8 D_01B00A20[];
extern u8 D_01B00AB0[];
extern u8 D_01B00CF0[];
extern u8 D_01B00D30[];
extern u8 D_01B09260[];
extern u8 D_01B09560[];
extern u8 D_01B0A040[];
extern u8 D_01B0B0C0[];
extern u8 D_01B1E340[];
extern void *D_01B1E36C;

extern void func_01B17790(void *);
extern void func_01B13BB0(void *);
extern float MsGetChrWidth(int);
extern void func_01B18FB0(void *);
extern void func_01B1BF88(void *);
extern void func_01B1B718(void *);
extern void func_01B1B6E0(void *);
extern void func_01B1CFE0(void *);

typedef struct {
    void *w[6];
} Msg6C780;

void func_01B0C780(MsgC780 *a0)
{
    union {
        void *m0[6];
        struct {
            void *pad[4];
            Msg6C780 m1;
        } s;
        void *pad_all[12];
    } u;
    void *m2[1];
    ObjC780 *s7 = a0->obj;
    u8 *base = s7->f1C;
    u32 state = s7->state;
    /* DEBT(REG): Retail compares the state with 20 held in v1. */
    register u32 k20 __asm__("$3") = 20;

    if (state == k20) {
        goto case_20;
    }
    if (state < 21) {
        if (state == 10) {
            goto case_10;
        }
        if (state < 11) {
            if (state == 0) {
                goto case_0;
            }
            goto end_sw;
        }
        if (state == 11) {
            goto case_11;
        }
        goto end_sw;
    } else {
        if (state == 30) {
            goto case_30;
        }
        if (state < 31) {
            if (state == 21) {
                goto case_21;
            }
            goto end_sw;
        }
        if (state == 32) {
            goto end_sw;
        }
        if (state < 32) {
            goto case_31;
        }
        if (state == 10000) {
            goto case_10000;
        }
        goto end_sw;
    }

case_0:
    s7->state = 1;
    goto end_sw;

case_30:
    s7->f30 = 0;
    s7->state = 31;
case_31:
    if (s7->f30 >= 0x14) {
        s7->state++;
    }
    goto end_sw;

case_10:
    s7->f30 = 0;
    s7->state = 11;
case_11:
    if (s7->f30 >= 0x5A) {
        s7->state++;
    }
    goto end_sw;

case_20:
    s7->f34 = 7;
    s7->state = 21;
case_21:
        {
            int i;
            for (i = 0; i < *(int *)(base + 0x1720); i++) {
                int off = i * 0x290 + 0xC0;
                u8 *s6 = base + off;
                if (((s7->f34 >> i) & 1) && *(s16 *)(s6 + 0x284) != 0) {
                    u8 *s0 = D_01B09260 + i * 0x30;
                    u8 *s1 = D_01B09260 + 0x180 + i * 0x30;
                    /* DEBT(REG): Retail scales the index by 0x150 in s2, then adds the D_01B0A040 base. */
                    register int off2 __asm__("$18") = i * 0x150;
                    u8 *s2 = off2 + D_01B0A040;
                    u8 *pB0C0 = D_01B0B0C0 + (i << 8);
                    int stride;

                    u.m0[0] = s0;
                    u.m0[1] = D_01B00CF0;
                    func_01B17790(u.m0);

                    u.m0[0] = s6;
                    u.m0[1] = s0 + 0x20;
                    func_01B13BB0(u.m0);
                    stride = 0x38;

                    *(float *)(s0 + 0x24) -= 1.0f;
                    *(float *)(s0 + 0x2C) = 1.0f;

                    u.m0[0] = s1;
                    u.m0[1] = D_01B00CF0;
                    func_01B17790(u.m0);

                    *(float *)(s1 + 0x20) = 1.0f;
                    *(float *)(s1 + 0x24) = 1.0f;
                    *(float *)(s1 + 0x28) = 1.0f;
                    {
                        float w = MsGetChrWidth(*(int *)(s6 + 0x54));
                        float inv60 = (1.0f / 60.0f);
                        Msg6C780 *p;
                        u8 *d560;
                        Msg6C780 *a0_p;
                        /* DEBT(ORDER): Keep the returned width and 1/60 in FPRs before writing the new message. */
                        __asm__("" : "+f"(w), "+f"(inv60) : : "memory");
                        p = &u.s.m1;
                        u.s.m1.w[0] = s2;
                        w = w * inv60;
                        {
                            u8 *ab0 = D_01B00AB0;
                            /* DEBT(ORDER): Keep the scaled width live and reserve a2 for D_01B09560 after the word-2 store. */
                            __asm__("" : "+f"(w) : : "$6");
                            p->w[2] = ab0;
                        }
                        /* DEBT(ORDER): Keep the width live past the word-2 store and exclude v0/a1 from the next address calculation. */
                        __asm__("" : "+f"(w) : "m"(p->w[2]) : "$2", "$5");
                        u.s.m1.w[3] = s0;
                        d560 = D_01B09560;
                        /* DEBT(ORDER): Keep the message base live through the word-3 store before writing the scaled width. */
                        __asm__("" : "+r"(p) : "m"(u.s.m1.w[3]));
                        *(float *)(s1 + 0x2C) = w;
                        a0_p = p;
                        /* DEBT(ORDER): Keep the width store before the final link fields, with the message base live for word 1. */
                        __asm__("" : "+r"(p) : : "memory");
                        u.s.m1.w[5] = s1;
                        p->w[1] = D_01B00CF0;
                        u.s.m1.w[4] = d560;
                        func_01B18FB0(a0_p);
                    }

                    u.m0[0] = pB0C0;
                    u.m0[1] = D_01B00D30;
                    u.m0[2] = s2;
                    u.m0[3] = D_01B1E36C;
                    u.m0[4] = D_01B1E340;
                    u.m0[5] = (void *)1;
                    func_01B1BF88(u.m0);

                    u.m0[0] = (u8 *)s7 + i * stride + 0x38;
                    u.m0[1] = D_01B00CF0;
                    u.m0[2] = s2;
                    u.m0[3] = D_01B00A20;
                    u.m0[4] = D_01B00848;
                    u.m0[5] = (void *)4;
                    func_01B1B718(u.m0);

                    /* DEBT(ORDER): Retail recomputes the 0x38-stride record address for the second callback. */
                    __asm__("" : "+r"(stride));
                    u.m0[0] = (u8 *)s7 + i * stride + 0x38;
                    u.m0[1] = 0;
                    func_01B1B6E0(u.m0);

                    s7->f34 &= ~(1 << i);
                }
            }
            if (s7->f34 == 0) {
                s7->state++;
            }
        }
        goto end_sw;

case_10000:
    m2[0] = a0->f00;
    func_01B1CFE0(m2);

end_sw:
    s7->f30++;
    s7->f2C++;
}
