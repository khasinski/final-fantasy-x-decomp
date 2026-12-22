#include "ego.h"

typedef struct {
    u8 pad00[0x94];
    u16 h94;
} Sub34;

typedef struct {
    EgoTask task;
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

extern int D_01B005C8;
extern u8 D_01B00780[];
extern u8 D_01B009A8[];

extern void func_01B097E8(void *);
extern void func_01B068C0(void *);
extern void func_01B0C260(void *);
extern void func_01B0C228(void *);
extern void func_01B0DB28(EgoListItm **);

void func_01B03150(EgoTaskCall *call)
{
    State3150 *st = call->context;
    union {
        u32 w[6];
        struct {
            u32 pad[4];
            u32 w1[6];
        } s;
    } u;
    EgoListItm *link;

    if (st->state == 0) {
        if (st->p34->h94 & 0x400) {
            u.w[0] = (u32)st->sub70;
            u.w[1] = (u32)D_01B009A8;
            func_01B097E8(u.w);

            u.w[0] = (u32)st->p34;
            u.w[1] = (u32)st->sub90;
            func_01B068C0(u.w);

            {
                int c5c8 = D_01B005C8;
                u8 *d780 = D_01B00780;
                u32 *p = u.s.w1;
                int one = 1;
                p[1] = (u32)D_01B009A8;
                p[2] = (u32)d780;
                u.s.w1[3] = (u32)st->sub70;
                u.s.w1[4] = (u32)c5c8;
                p[5] = one;
                u.s.w1[0] = (u32)st->sub38;
                func_01B0C260(p);
            }

            {
                int q = st->w60 / st->w30;
                u.w[0] = (u32)st->sub38;
                st->w60 = q;
            }
            u.w[1] = 0;
            func_01B0C228(u.w);

            link = &call->task->link;
            func_01B0DB28(&link);
        }
    }
    st->timer++;
}
