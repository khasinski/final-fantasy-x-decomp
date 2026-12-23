#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;          /* 0x018 */
    s32 timer;          /* 0x01C */
    s32 w20;            /* 0x020 */
    u8 pad24[0x41C];
    u8 sub440[0x30];    /* 0x440 */
    u8 sub470[0x150];   /* 0x470 */
    u8 sub5C0[0xE4];    /* 0x5C0 */
    s16 h6A4;           /* 0x6A4 */
    u16 pad6A6;
    u32 w6A8;           /* 0x6A8 */
    u8 pad6AC[0x14];
    u8 sub6C0[0x7E];    /* 0x6C0 */
    s16 h73E;           /* 0x73E */
    u8 pad740[0x10];
    u8 sub750[0x3EC];   /* 0x750 */
    u8 bB3C;            /* 0xB3C */
    u8 padB3D[0x13];
    u8 subB50[0xA8];    /* 0xB50 */
    u32 uBF8;           /* 0xBF8 */
} ObjD1F0;

typedef struct {
    void *p00;          /* 0x00 */
    ObjD1F0 *obj;       /* 0x04 */
} ArgD1F0;


typedef struct {
    void *p00;
    void *p04;
    u16 h08;
    u16 pad0A;
} MsgBC28_09431;

extern void *g_ptr_2e0d4;

extern void func_01B2BC98(void *m);
extern void func_01B2BC28(void *m);
extern void func_01B28DB8(void *m);
extern void func_01B28D10(void *m);
extern void func_01B26338(void *m);
extern void func_01B26240(void *m);
extern void func_01B1F158(void *m);
extern void func_01B1EFF8(void *m);
extern void func_01B205A8(void *m);
extern void func_01B200D0(void *m);
extern void func_01B1F618(void *m);
extern void func_01B1F338(void *m);
extern void EgoListItm_unlink(void *m);
extern void func_01B2CCC8(void *m);

void total_annihilation_laser_task(ArgD1F0 *arg)
{
    ObjD1F0 *o = arg->obj;
    register s32 tmr __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
    s32 w20;
    float col[4];       /* sp+0x00 */
    union {
        void *m0[6];
        MsgBC28_09431 f8;
    } u;                /* sp+0x10 */
    void *c0[1];        /* sp+0x30 */
    void *c1[1];        /* sp+0x34 */
    void *c2[1];        /* sp+0x38 */
    void *c3[1];        /* sp+0x3C */
    void *c4[1];        /* sp+0x40 */
    void *c5[1];        /* sp+0x44 */
    void *c6[1];        /* sp+0x48 */
    void *c7[1];        /* sp+0x4C */
    void *c8[1];        /* sp+0x50 */
    void *c9[1];        /* sp+0x54 */
    void *c10[1];       /* sp+0x58 */
    void *c11[1];       /* sp+0x5C */

retry:
    switch (o->state) {
    case 0:
        if (o->uBF8 >= 0x50) {
            register void *ptr __asm__("$8") = g_ptr_2e0d4; /* DEBT(REG): pin to match ee-gcc register allocation */
            void *sub5c0 = o->sub5C0;
            u8 *s0b28 = (u8 *)0x01B00000;
            register void **p1 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register void *sub470 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *s2e0a8;
            register void *c1 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
            p1 = u.m0;
            __asm__ volatile("" : "+r"(s0b28), "+r"(p1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            u.m0[0] = sub5c0;
            s0b28 += 0xB28;
            sub470 = o->sub470;
            p1[1] = s0b28;
            s2e0a8 = (u8 *)0x01B30000;
            __asm__ volatile("" : "+r"(s2e0a8)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(void * volatile *)&u.m0[2] = sub470;
            s2e0a8 -= 0x1F58;
            *(void * volatile *)&u.m0[3] = ptr;
            c1 = (void *)1;
            {
                void **a0r = p1;
                __asm__ volatile("" : "+r"(a0r), "+r"(c1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p1[5] = c1;
                p1[4] = s2e0a8;
                func_01B2BC98(a0r);
            }
            o->state = 0x10;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x10:
        o->timer = 8;
        o->state = 0x11;
        /* fallthrough */
    case 0x11:
        tmr = o->timer;
        if (tmr <= 0) {
            o->h73E = 1;
            o->state = 0x40;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x40:
        o->state = 0x41;
        o->w20 = 4;
        o->timer = 0;
        /* fallthrough */
    case 0x41:
        if (o->uBF8 >= 0x80) {
            col[0] = 1.0f;
            col[1] = 1.0f;
            col[2] = 1.0f;
            col[3] = 0.0f;
            u.f8.p00 = o->sub5C0;
            u.f8.h08 = 8;
            u.f8.p04 = col;
            func_01B2BC28(&u.f8);
            o->state++;
        }
        /* fallthrough */
    case 0x42:
        if (o->state >= 0x42 && o->h6A4 <= 0) {
            o->h73E = 0;
            o->state++;
        }
        /* fallthrough */
    case 0x43:
        w20 = o->w20;
        if (w20 <= 0) {
            if (o->timer <= 0) {
                o->timer = 2;
                o->bB3C += 3;
            }
            if (o->bB3C >= 0x30) {
                s32 st = o->state;
                tmr = 10;
                o->timer = tmr;
                o->state = st + 1;
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        tmr = o->timer;
        goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x44:
        tmr = o->timer;
        if (tmr <= 0) {
            o->state = 0x1000;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x1000:
        if ((o->uBF8 & 0x2000) == 0) {
            break;
        }
        if (o->w6A8 & 4) {
            c0[0] = o->sub470;
            func_01B28DB8(c0);
            c1[0] = o->sub470;
            func_01B28D10(c1);
            c2[0] = o->sub440;
            func_01B26338(c2);
            c3[0] = o->sub440;
            func_01B26240(c3);
            c4[0] = o->subB50;
            func_01B1F158(c4);
            c5[0] = o->subB50;
            func_01B1EFF8(c5);
            c6[0] = o->sub750;
            func_01B205A8(c6);
            c7[0] = o->sub750;
            func_01B200D0(c7);
            c8[0] = o->sub6C0;
            func_01B1F618(c8);
            c9[0] = o->sub6C0;
            func_01B1F338(c9);
            c10[0] = arg->p00;
            EgoListItm_unlink(c10);
            c11[0] = arg->p00;
            func_01B2CCC8(c11);
            o->state = 0x2000;
            w20 = o->w20;
            tmr = o->timer;
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    }

    tmr = o->timer;
    w20 = o->w20;
done:
    {
        s32 tmr_m1 = tmr - 1;
        register s32 w20_m1 __asm__("$2") = w20 - 1; /* DEBT(REG): pin to match ee-gcc register allocation */
        o->timer = tmr_m1;
        o->w20 = tmr;
    }
}
