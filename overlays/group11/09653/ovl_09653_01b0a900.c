#include "common.h"
#include "ffx/oef2.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 *f1C;
    u8 pad20[0x0C];
    int f2C;
    int f30;
    int f34;
    u8 f38[8][0x38];
} ObjA900;

typedef struct {
    void *f00;
    ObjA900 *obj;
} MsgA900;

extern void *D_01B00848;
extern void *D_01B00848_b;
extern u8 D_01B00AC0[];
extern u8 D_01B00D40[];
extern u8 D_01B07460[];
extern u8 D_01B07760[];
extern u8 D_01B08240[];
extern u8 D_01B092C0[];

extern void EgoTgts_start_fall(void *);
extern void func_01B14B40(void *);
extern void func_01B10F60(void *);
extern float MsGetChrWidth(int);
extern void func_01B16360(void *);
extern void func_01B19338(void *);
extern void func_01B18AC8(void *);
extern void func_01B18A90(void *);

typedef struct {
    void *w[6];
} Msg6A900;

/* DEBT(TYPE): pinned $3 holds pointers and bitmask int; unpinned local drops $6 allocation. */
typedef union {
    u8 *p;
    int i;
} RegA900;

void thors_hammer_short_hits_task(MsgA900 *a0)
{
    register RegA900 b __asm__("$3");
    register u8 *d760 __asm__("$2");
    struct {
        union {
            void *m0[6];
            struct {
                void *pad[4];
                Msg6A900 m1;
            } s;
            void *pad_all[12];
        } u;
        void *m2[1];
        u8 *base;
        int saved_mask;
    } frame;
    register ObjA900 *s5 __asm__("$21") = a0->obj; /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *base;
    u8 *p16E0;

    base = s5->f1C;

    frame.base = base;
    /* DEBT(ORDER): keep frame.base store before s5->state load and allow switch root 21 hoisting */
    __asm__("" : "+m"(frame.base), "+r"(base), "+r"(s5));
    p16E0 = base + 0x16E0;
    switch (s5->state) {
    case 0:
        break;

    case 30:
        s5->f30 = 0;
        s5->state = 31;
        break;

    case 31:
        break;

    case 10:
        *(int *)(p16E0 + 0x20) -= 0x200;
        *(int *)(p16E0 + 0x24) -= 0x200;
        break;

    case 20:
        {
            void **a0_c20 = frame.u.m0;

            *(float *)&frame.u.m0[2] = 0.5f;
            b.p = frame.base;

            frame.u.m0[0] = b.p;
            __asm__ volatile("" : "+r"(a0_c20)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            frame.u.m0[1] = 0;
            EgoTgts_start_fall(a0_c20);
        }
        s5->f34 = 7;
        s5->state++;
        /* fallthrough */

    case 21:
    {
        register u8 *walk __asm__("$6");
        int i;
        int limit;
        walk = frame.base;
        limit = *(int *)(walk + 0x1710);
        for (i = 0; i < limit; i++) {
            int off = i * 0x290 + 0xB0;
            u8 *s7;
            walk = frame.base;
            s7 = walk + off;
            if (((s5->f34 >> i) & 1) && *(s16 *)(s7 + 0x284) != 0) {
                u8 *s0 = D_01B07460 + i * 0x30;
                u8 *s1 = D_01B07460 + 0x180 + i * 0x30;
                register int off2 __asm__("$18") = i * 0x150; /* DEBT(REG): pin to match ee-gcc register allocation */
                u8 *s2 = off2 + D_01B08240;
                u8 *s6 = D_01B092C0 + (i << 8);
                int stride;

                frame.u.m0[0] = s0;
                frame.u.m0[1] = D_01B00D00;
                func_01B14B40(frame.u.m0);
                stride = 0x38;

                frame.u.m0[0] = s7;
                frame.u.m0[1] = s0 + 0x20;
                func_01B10F60(frame.u.m0);

                *(float *)(s0 + 0x24) -= 1.0f;
                *(float *)(s0 + 0x2C) = 1.0f;

                frame.u.m0[0] = s1;
                frame.u.m0[1] = D_01B00D00;
                func_01B14B40(frame.u.m0);

                *(float *)(s1 + 0x20) = 1.0f;
                *(float *)(s1 + 0x24) = 1.0f;
                *(float *)(s1 + 0x28) = 1.0f;
                *(float *)(s1 + 0x2C) = MsGetChrWidth(*(int *)(s7 + 0x54)) * (1.0f / 60.0f);
                {
                    Msg6A900 *p = &frame.u.s.m1;
                    frame.u.s.m1.w[0] = s2;
                    p->w[2] = D_01B00AC0;
                    frame.u.s.m1.w[3] = s0;
                    d760 = D_01B07760;
                    __asm__("" : "+r"(d760), "+r"(s7) : "r"(p), "m"(*(float *)(s1 + 0x2C)));
                    frame.u.s.m1.w[5] = s1;
                    p->w[1] = D_01B00D00;
                    frame.u.s.m1.w[4] = d760;
                    func_01B16360(p);
                }

                {
                    register u8 *d6f0 __asm__("$5");
                    void **a0_0;
                    walk = D_01B1B71C;
                    b.p = D_01B00D40;
                    frame.u.m0[1] = b.p;
                    __asm__("" : "+r"(walk));
                    d6f0 = D_01B1B6F0;
                    b.p = (u8 *)1;
                    __asm__("" : "+r"(d6f0), "+r"(walk) : "r"(b.p));
                    frame.u.m0[0] = s6;
                    a0_0 = frame.u.m0;

                    frame.u.m0[3] = walk;
                    frame.u.m0[4] = d6f0;
                    __asm__(""
                            : "+r"(a0_0), "+r"(b.p)
                            : "m"(frame.u.m0[3]), "m"(frame.u.m0[4])
                            : "memory");
                    frame.u.m0[2] = s2;

                    frame.u.m0[5] = b.p;
                    func_01B19338(a0_0);
                }

                {
                    void *v848;
                    __asm__("" : : : "$2", "$3", "$5", "$7", "$8"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    v848 = D_01B00848;
                    TkSetVibrateStream(7, 2, op_oef2_a_get(v848, 5, 0));
                }

                {
                    void *four = (void *)4;
                    void **a0_1 = frame.u.m0;
                    u8 *p0 = (u8 *)s5 + i * stride;
                    void *v848;
                    frame.u.m0[1] = D_01B00D00;
                    frame.u.m0[2] = s2;
                    frame.u.m0[5] = four;

                    v848 = D_01B00848_b;
                    p0 += 0x38;

                    frame.u.m0[0] = p0;
                    d760 = D_01B00A30;

                    frame.u.m0[4] = v848;
                    frame.u.m0[3] = d760;
                    func_01B18AC8(a0_1);
                }

                __asm__("" : "+r"(stride)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                frame.u.m0[0] = (u8 *)s5 + i * stride + 0x38;
                frame.u.m0[1] = 0;
                func_01B18A90(frame.u.m0);

                {
                    b.i = 1 << i;
                    frame.saved_mask = b.i;
                    /* DEBT(TYPE): union on pinned $6 hoists frame.base to $4; unpinned int reuses $3 instead of $6. */
                    walk = (u8 *)(sptr)~b.i;
                    {
                        int bits = s5->f34 & (sptr)walk;
                        s5->f34 = bits;
                        __asm__("" : "+m"(frame.base) : "m"(s5->f34)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                        {
                            u8 *reload = frame.base;
                            limit = *(int *)(reload + 0x1710);
                        }
                    }
                }
            }
        }
        if (s5->f34 == 0) {
            s5->state++;
        }
    }
        break;

    case 22:
        break;

    case 10000:
        frame.m2[0] = a0->f00;
        EgoListItm_unlink(frame.m2);
        break;
    }

    s5->f2C++;
    s5->f30++;
}
