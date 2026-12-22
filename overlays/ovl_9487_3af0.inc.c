#include "common.h"

typedef struct {
    int w00;
    int w04;
    int w08;
    u8 pad0C[0x14];
    u8 s20[0x40];
    u8 s60[0x40];
} Elem3AF0;

extern void *OVL_9487_D0;
extern void *OVL_9487_D1;
extern int OVL_9487_D2;
extern int OVL_9487_D3;
extern int OVL_9487_D4;

extern void func_00294968(void *, void *, int);
extern void OVL_9487_FN0(void *);
extern int MsSetDamage(int a, int v, int z);
extern void OVL_9487_FN1(void *);

int OVL_9487_FUNC(Elem3AF0 *a0)
{
    Elem3AF0 *p = a0;
    int i;

    for (i = 0; i < OVL_9487_D4; i++, p++) {
        if (p->w08 != 0) {
            if (p->w08 == 35) {
                func_00294968(OVL_9487_D1, p->s60, 256);
            }
            OVL_9487_FN0(p->s20);
            if (--p->w08 == 20) {
                void *a;
                if (++OVL_9487_D4 > OVL_9487_D3) {
                    OVL_9487_D4 = OVL_9487_D3;
                }
                a = OVL_9487_D0;
                __asm__("" : "+r"(a) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                MsSetDamage((int)a, p->w00, 0);
            }
            if (p->w08 == 0) {
                int dummy = OVL_9487_D4;
                __asm__("" : : "r"(dummy)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                OVL_9487_FN1(p->s20);
            }
        }
    }
    p = a0;
    for (i = 0; i < OVL_9487_D3; i++, p++) {
        if (p->w08 != 0) {
            return 1;
        }
    }
    OVL_9487_D2 = 1;
    return 0;
}
