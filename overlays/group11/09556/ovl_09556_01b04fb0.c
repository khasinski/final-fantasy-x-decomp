#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;          /* 0x018 */
    s32 w1C;            /* 0x01C */
    s32 timer;          /* 0x020 */
    s32 w24;            /* 0x024 */
    float f28;          /* 0x028 */
    u32 pad2C;
    u8 sub30[0x160];    /* 0x030 */
    u8 sub190[0x1F0];   /* 0x190 */
    u8 sub380[0x100];   /* 0x380 */
    u8 sub480[0xD6];    /* 0x480 */
    s16 h556;           /* 0x556 */
} Obj4FB0;

typedef struct {
    void *p00;          /* 0x00 */
    Obj4FB0 *obj;       /* 0x04 */
} Arg4FB0;


extern void func_01B0F910(void *m);
extern void func_01B0F830(void *m);

void razzia_slash_arc_task(Arg4FB0 *arg)
{
    Obj4FB0 *o = arg->obj;
    float col[4];           /* sp+0x00 (col[3] = sp+0x0C) */
    void *m0[6];            /* sp+0x10 */
    void *m1[1];            /* sp+0x30 */

retry:
    switch (o->state) {
    case 0:
        o->state = 1;
        /* fallthrough */
    case 1:
        if (o->timer <= 0) {
            if (o->w1C != 0) {
                void *(*new_var)[6];
                void **p0 = *(new_var = &m0);
                float f;

                m0[0] = o->sub380;
                m0[2] = o->sub30;
                m0[3] = g_ptr_1cdc;
                p0[5] = (void *)4;
                p0[1] = g_sym_0908;
                p0[4] = g_sym_1cb0;
                func_01B0F910(p0);

                p0[1] = g_sym_0908;
                m0[2] = o->sub190;
                m0[3] = g_ptr_1cdc;
                p0[4] = g_sym_1cb0;
                p0[5] = (void *)6;
                m0[0] = o->sub480;
                func_01B0F910(p0);

                {
                    void *c1 = (void *)1;
                    m0[0] = o->sub480;
                    p0[1] = c1;
                    __asm__("" : : "m"(p0[1]));
                    func_01B0F830(p0);
                }

                f = 1.0f - o->f28 / -30.0f;
                col[3] = f;
                if (f < 0.0f) {
                    col[3] = 0.0f;
                }
                o->h556 = (s16)(col[3] * 4096.0f);
            } else {
                void *ptr = g_ptr_1cdc;
                void *sub380 = o->sub380;
                u8 *s0908;
                register void **p0 __asm__("$2");
                void *sub30;
                u8 *s1cb0;
                register void *c3 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
                void **a0r;
                s0908 = (u8 *)0x01B00000;
                p0 = m0;
                __asm__ volatile("" : "+r"(s0908), "+r"(p0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                m0[0] = sub380;
                s0908 += 0x908;
                s1cb0 = (u8 *)0x01B10000;
                __asm__ volatile("" : "+r"(s1cb0) : "r"(s0908)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p0[1] = s0908;
                sub30 = o->sub30;
                *(void * volatile *)&m0[2] = sub30;
                s1cb0 += 0x1CB0;
                *(void * volatile *)&m0[3] = ptr;
                c3 = (void *)3;
                a0r = p0;
                __asm__ volatile("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p0[4] = s1cb0;
                __asm__("" : "+r"(c3) : "r"(sub30), "r"(ptr));
                p0[5] = c3;
                func_01B0F910(a0r);
            }
            o->state++;
            o->timer = o->w24 + 30;
        }
        break;
    case 2:
        if (o->timer <= 0) {
            o->state = 3;
            col[0] = 1.0f;
            col[1] = 1.0f;
            col[2] = 1.0f;
            col[3] = 0.0f;
            if (0) {
                func_01B0F830(col);
            }
        }
        break;
    case 3:
        o->state = 10000;
        goto retry; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 10000:
        m1[0] = arg->p00;
        EgoListItm_unlink(m1);
        o->state = 20000;
        break;
    }

    o->timer--;
}
