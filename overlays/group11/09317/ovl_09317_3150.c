#include "common.h"

typedef struct {
    u8 pad00[0x94];
    u16 h94;
} Sub34;

typedef struct {
    u8 pad00[0x18];
    int state;
    u8 pad1C[0x10];
    int timer;
    int w30;
    Sub34 *p34;
    u8 sub38[0x28];
    int w60;
    u8 pad64[0x0C];
    u8 sub70[0x20];
    u8 sub90[1];
} State3150;

typedef struct {
    void *w00;
    State3150 *st;
} Ctx3150;

typedef struct {
    void *p0;
    void *p1;
    void *p2;
    void *p3;
    int w4;
    int w5;
} MsgC260;

typedef struct {
    void *p0;
    int w1;
} MsgC228;

extern int D_01B005C8;
extern u8 D_01B00780[];
extern u8 D_01B009A8[];

extern void func_01B097E8(void *);
extern void func_01B068C0(void *);
extern void func_01B0C260(void *);
extern void func_01B0C228(void *);
extern void func_01B0DB28(void *);

void func_01B03150(Ctx3150 *a0)
{
    State3150 *st = a0->st;
    union {
        void *w[2];
        MsgC228 c228;
        struct {
            void *pad[4];
            MsgC260 c260;
        } s;
    } u;
    void *arg30;

    if (st->state == 0) {
        if (st->p34->h94 & 0x400) {
            u.w[0] = st->sub70;
            u.w[1] = D_01B009A8;
            func_01B097E8(u.w);

            u.w[0] = st->p34;
            u.w[1] = st->sub90;
            func_01B068C0(u.w);

            {
                int c5c8 = D_01B005C8;
                u8 *d780 = D_01B00780;
                MsgC260 *p = &u.s.c260;
                int one = 1;
                p->p1 = D_01B009A8;
                p->p2 = d780;
                u.s.c260.p3 = st->sub70;
                u.s.c260.w4 = c5c8;
                p->w5 = one;
                u.s.c260.p0 = st->sub38;
                func_01B0C260(p);
            }

            {
                int q = st->w60 / st->w30;
                u.c228.p0 = st->sub38;
                st->w60 = q;
            }
            u.c228.w1 = 0;
            func_01B0C228(&u.c228);

            arg30 = a0->w00;
            func_01B0DB28(&arg30);
        }
    }
    st->timer++;
}
