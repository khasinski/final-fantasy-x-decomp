#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;       /* 0x18 (24) */
    u8 pad1C[0x14];
    s32 i30;         /* 0x30 (48) */
    s32 timer;       /* 0x34 (52) */
    s32 i38;         /* 0x38 (56) */
    s32 i3C;         /* 0x3C (60) */
    s32 i40;         /* 0x40 (64) */
    u8 pad44[0x0C];
    u8 b50[0x7B];    /* 0x50 (80) */
    u8 bCB;          /* 0xCB (203) */
    u8 padCC[0x1C];
    s32 iE8;         /* 0xE8 (232) */
    s32 iEC;         /* 0xEC (236) */
} Obj33B8;

typedef struct {
    void *p00;
    Obj33B8 *p04;
} Arg33B8;

extern void EgoChrOvr_mark_done(void *msg);
extern void EgoListItm_unlink(void *msg);

void draws_sword_chr_glow_task(Arg33B8 *a0)
{
    void *msg[2];
    Obj33B8 *s0 = a0->p04;

retry:
    switch (s0->state) {
        case 0:
            s0->i30 = 200000;
            s0->i3C = 20000;
            s0->i40 = 2000;
            s0->state++;
            s0->i38 = 0;
            /* fallthrough */
        case 1:
            s0->bCB += 4;
            if (s0->bCB == 80) {
                s0->i3C = -5000;
                s0->i40 = -500;
                s0->timer = 60;
                s0->state++;
            }
            break;
        case 2:
            if (s0->timer <= 0) {
                s0->i3C = 10000;
                s0->i40 = 1000;
                s0->timer = 30;
                s0->state++;
            }
            break;
        case 3:
            if (s0->timer <= 0) {
                s0->timer = 240;
                s0->state++;
                s0->i3C = 0;
                s0->i40 = 0;
            }
            break;
        case 4:
            if (s0->timer <= 0) {
                s0->state++;
            }
            break;
        case 5:
            s0->bCB -= 4;
            if (s0->bCB == 0) {
                s0->state = 10;
                goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            break;
        case 10:
            msg[0] = s0->b50;
            EgoChrOvr_mark_done(&msg[0]);
            s0->timer = 2;
            s0->state++;
            /* fallthrough */
        case 11:
            if (s0->timer <= 0) {
                msg[1] = a0->p00;
                EgoListItm_unlink(&msg[1]);
                s0->state = 20000;
            }
            break;
    }

    s0->iE8 -= s0->i30;
    s0->iEC -= s0->i38;
    s0->i30 += s0->i3C;
    s0->i38 += s0->i40;
    s0->timer--;
}
