#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;          /* 0x018 */
    s32 timer;          /* 0x01C */
    s32 w20;            /* 0x020 */
    u8 pad24[0x0C];
    u8 sub30[0x150];    /* 0x030 */
    u8 sub180[0x30];    /* 0x180 */
    u8 sub1B0[0x30];    /* 0x1B0 */
    u8 sub1E0[0x30];    /* 0x1E0 */
    u8 sub210[0xE8];    /* 0x210 */
    u32 flags;          /* 0x2F8 */
} Obj40D0;

typedef struct {
    void *p00;          /* 0x00 */
    Obj40D0 *obj;       /* 0x04 */
} Arg40D0;

typedef struct {
    void *p00;
    void *p04;
    u16 h08;
    u16 pad0A;
} MsgF8A0;


extern void func_01B0F910(void *m);
extern void func_01B0F8A0(void *m);
extern void EgoNdPart_free(void *m);
extern void func_01B0F960(void *m);
extern void func_01B0CA30(void *m);
extern void func_01B0C988(void *m);
extern void func_01B0B8F8(void *m);
extern void func_01B0B800(void *m);
extern void func_01B0BD78(void *m);
extern void func_01B0BCD0(void *m);

void razzia_lance_aura_task(Arg40D0 *arg)
{
    Obj40D0 *o = arg->obj;
    float col[4];       /* sp+0x00 */
    union {
        void *m0[6];
        MsgF8A0 f8;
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

retry:
    switch (o->state) {
    case 0:
        o->timer = 12;
        o->state = 1;
        /* fallthrough */
    case 1:
        if (o->timer <= 0) {
            void *ptr = g_ptr_1cdc;
            void *sub210 = o->sub210;
            void **p0;
            register void *s0908 __asm__("$4");
            register void *sub30 __asm__("$6");
            register void *s1cb0 __asm__("$5");
            __asm__("");
            s0908 = g_sym_0908;
            p0 = u.m0;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            u.m0[0] = sub210;
            sub30 = o->sub30;
            p0[1] = s0908;
            s1cb0 = g_sym_1cb0;
            u.m0[2] = sub30;
            u.m0[3] = ptr;
            p0[4] = s1cb0;
            u.m0[5] = 0;
            func_01B0F910(p0);
            o->state++;
            o->timer = o->w20 + 30;
        }
        break;
    case 2:
        if (o->timer <= 0) {
            col[0] = 1.0f;
            col[1] = 1.0f;
            col[2] = 1.0f;
            col[3] = 0.0f;
            u.f8.p00 = o->sub210;
            u.f8.h08 = 20;
            u.f8.p04 = col;
            func_01B0F8A0(&u.f8);
            o->state++;
        }
        break;
    case 3:
        if (!(o->flags & 1)) {
            o->state = 10000;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 10000:
        c0[0] = o->sub210;
        EgoNdPart_free(c0);
        c1[0] = o->sub210;
        func_01B0F960(c1);
        c2[0] = o->sub30;
        func_01B0CA30(c2);
        c3[0] = o->sub30;
        func_01B0C988(c3);
        c4[0] = o->sub1B0;
        func_01B0B8F8(c4);
        c5[0] = o->sub1B0;
        func_01B0B800(c5);
        c6[0] = o->sub180;
        func_01B0B8F8(c6);
        c7[0] = o->sub180;
        func_01B0B800(c7);
        c8[0] = o->sub1E0;
        func_01B0BD78(c8);
        c9[0] = o->sub1E0;
        func_01B0BCD0(c9);
        c10[0] = arg->p00;
        EgoListItm_unlink(c10);
        o->state = 20000;
        break;
    }

    o->timer--;
}
