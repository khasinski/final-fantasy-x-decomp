#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    s32 state;          /* 0x018 */
    s32 w1C;            /* 0x01C */
    s32 timer;          /* 0x020 */
    u8 pad24[0x0C];
    u8 sub30[0x150];    /* 0x030 */
    u8 sub180[0x150];   /* 0x180 */
    u8 sub2D0[0x24];    /* 0x2D0 */
    float f2F4;         /* 0x2F4 */
    u8 pad2F8[0x5C];
    float f354;         /* 0x354 */
    u8 pad358[0x68];
    u8 sub3C0[0xE8];    /* 0x3C0 */
    u32 w4A8;           /* 0x4A8 */
    u8 pad4AC[0x14];
    u8 sub4C0[0xD6];    /* 0x4C0 */
    s16 h596;           /* 0x596 */
    u8 pad598[0x10];
    u32 w5A8;           /* 0x5A8 */
    u8 pad5AC[0x14];
    u8 sub5C0[0x10];    /* 0x5C0 */
} Obj5478;

typedef struct {
    void *p00;          /* 0x00 */
    Obj5478 *obj;       /* 0x04 */
} Arg5478;

typedef struct {
    void *p[5];
    s32 w5;
} Msg5478;

extern int g_ptr_0508;
extern u8 g_byte_0518;

extern void func_01B0F910(void *m);

void razzia_target_hit_task(Arg5478 *arg)
{
    register void *r3 __asm__("$3");
    register void *r4 __asm__("$4");
    register s32 r5 __asm__("$5");
    register void *r6 __asm__("$6");
    Obj5478 *o = arg->obj;
    float col[4];           /* sp+0x00 (col[3] = sp+0x0C) */
    Msg5478 m0;             /* sp+0x10 */
    void *m1[1];            /* sp+0x30 */
    s32 st;
    s32 tmr;

retry:
    st = o->state;
    if (st != 1) {
        if (st != 0) {
            if (st == 2) {
                goto state2; /* DEBT(GOTO): manual switch dispatch; switch likely original */
            }
            if (st == 10000) {
                goto state10000; /* DEBT(GOTO): manual switch dispatch; switch likely original */
            }
            tmr = o->timer;
            goto done; /* DEBT(GOTO): manual switch dispatch; switch likely original */

        }
        {
            s32 next;
            __asm__ volatile("" : "+r"(st) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            o->timer = 0x23;
            tmr = 0x23;
            next = st + 1;
            o->state = next;
        }
        goto done; /* DEBT(GOTO): manual switch dispatch; switch likely original */

    }
    tmr = o->timer;
    if (tmr <= 0) {
        Msg5478 *p0;
        void *sub5c0;
        {
            void *p500 = g_ptr_0500;
            u8 *s06c0;
            r4 = g_sym_08e8;
            s06c0 = g_sym_06c0;
            p0 = &m0;
            p0->p[1] = r4;
            p0->p[2] = s06c0;
            sub5c0 = o->sub5C0;
            r3 = o->sub2D0;
            m0.p[4] = p500;
            m0.p[3] = r3;
            m0.p[0] = sub5c0;
            p0->w5 = st;
            func_01B0F0A0(p0);
        }

        m0.p[0] = sub5c0;
        m0.p[1] = 0;
        func_01B0F068(p0);

        if (o->w1C != 0) {
            u8 *s0908;
            u8 *s1cb0;
            float f;
            {
                void *sub3c0 = o->sub3C0;
                void *sub30;
                r6 = g_ptr_1cdc;
                sub30 = o->sub30;
                s0908 = g_sym_0908;
                s1cb0 = g_sym_1cb0;
                m0.p[0] = sub3c0;
                m0.p[2] = sub30;
                m0.p[3] = r6;
                r5 = 2;
                {
                    Msg5478 *a0r = p0;
                    __asm__("" : "+r"(a0r));
                    p0->w5 = r5;
                    p0->p[1] = s0908;
                    p0->p[4] = s1cb0;
                    func_01B0F910(a0r);
                }
            }

            {
                void *sub4c0 = o->sub4C0;
                void *ptr = g_ptr_1cdc;
                void *sub180 = o->sub180;
                m0.p[0] = sub4c0;
                p0->p[1] = s0908;
                r5 = 7;
                m0.p[2] = sub180;
                m0.p[3] = ptr;
                p0->p[4] = s1cb0;
                p0->w5 = r5;
                func_01B0F910(p0);
            }

            f = 1.0f - (o->f2F4 - o->f354) / -65.0f;
            col[3] = f;
            if (f < 0.0f) {
                col[3] = 0.0f;
            }
            {
                float f2 = col[3];
                o->h596 = (s16)(f2 * 4096.0f);
            }
        } else {
            {
                void *ptr = g_ptr_1cdc;
                void *sub3c0;
                u8 *s1cb0;
                r3 = g_sym_0908;
                __asm__("");
                sub3c0 = o->sub3C0;
                m0.p[0] = sub3c0;
                s1cb0 = g_sym_1cb0;
                r6 = o->sub30;
                p0->p[1] = r3;
                m0.p[2] = r6;
                r4 = p0;
                m0.p[3] = ptr;
                p0->p[4] = s1cb0;
                p0->w5 = st;
                func_01B0F910(r4);
            }
        }
        MsSetDamage(g_ptr_0508, g_byte_0518, 0);
        o->state++;
        tmr = o->timer;
    }
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

state2:
    if (o->w4A8 & 4) {
        if (o->w1C == 0 || (o->w5A8 & 4)) {
            o->state = 10000;
            goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        goto done_load; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    tmr = o->timer;
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

state10000:
    m1[0] = arg->p00;
    EgoListItm_unlink(m1);
    tmr = o->timer;
    o->state = 20000;
    goto done; /* DEBT(GOTO): manual switch dispatch; switch likely original */

done_load:
    tmr = o->timer;
done:
    o->timer = tmr - 1;
}
