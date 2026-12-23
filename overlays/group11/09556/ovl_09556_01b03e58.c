#include "common.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad00[0x54];
    s32 p54;            /* 0x54 */
} Sub3E58;

typedef struct {
    u8 pad00[0x18];
    u32 state;          /* 0x18 */
    s32 timer;          /* 0x1C */
    Sub3E58 *p20;       /* 0x20 */
    u8 pad24[0x0C];
    u8 sub30[0x20];     /* 0x30 */
    float v50[4];       /* 0x50 */
    u8 sub60[0x10];     /* 0x60 */
} Obj3E58;

typedef struct {
    void *p00;          /* 0x00 */
    Obj3E58 *obj;       /* 0x04 */
} Arg3E58;


extern void MsEffectEndMotion(s32 a0, s32 a1);
extern void func_01B0B7B0(void *m);

void razzia_sandy_anim_task(Arg3E58 *arg)
{
    Obj3E58 *o = arg->obj;
    Sub3E58 *sub = o->p20;
    u8 pad0[0x10];      /* sp+0x00 */
    void *m0[4];        /* sp+0x10 */
    void *m1[6];        /* sp+0x20 */
    void *m2[1];        /* sp+0x40 */

    (void)pad0;
    switch (o->state) {
    case 0:
        MsEffectSetMotion(sub->p54, 0xB8);
        o->state++;
        break;
    case 1:
        if (MsEffectCheckMotion(sub->p54) != 0) {
            MsEffectSetMotion(sub->p54, 0xB9);
            o->state++;
        }
        break;
    case 10000:
        MsEffectSetMotion(sub->p54, 0xBA);
        o->timer = 0x40;
        o->state++;
        break;
    case 10001:
        if (o->timer <= 0) {
            void **p0 = m0;
            u8 *sub30 = o->sub30;
            register u8 *sub60 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
            m0[0] = sub30;
            p0[1] = g_sym_08e8;
            func_01B0B7B0(p0);

            sub60 = o->sub60;
            m0[0] = o->p20;
            m0[1] = o->v50;
            func_01B079A0(p0);

            {
                void *ptr500 = g_ptr_0500;
                float f1 = 1.0f;
                u8 *s6c0 = (u8 *)0x01B00000;
                register void **p1 __asm__("$2") = m1;
                __asm__ volatile("" : "+r"(s6c0), "+r"(p1));
                s6c0 += 0x6C0;
                o->v50[3] = f1;
                {
                    void **a0r = p1;
                    __asm__ volatile("" : "+r"(a0r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    p1[1] = g_sym_08e8;
                    p1[2] = s6c0;
                    m1[3] = sub30;
                    m1[4] = ptr500;
                    p1[5] = (void *)2;
                    m1[0] = sub60;
                    func_01B0F0A0(a0r);
                }
            }

            m0[0] = sub60;
            m0[1] = 0;
            func_01B0F068(p0);

            o->state++;
        }
        break;
    case 10002:
        if (MsEffectCheckMotion(sub->p54) != 0) {
            MsEffectEndMotion(sub->p54, 0);
            m2[0] = arg->p00;
            EgoListItm_unlink(m2);
            o->state = 20000;
        }
        break;
    case 2:
        break;
    }

    o->timer--;
}
