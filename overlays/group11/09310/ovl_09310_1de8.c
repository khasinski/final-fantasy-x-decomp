#include "common.h"

extern int D_01B07168;
extern int D_01B0716C;
extern float D_01B07158;
extern u8 *D_01B07154;
extern u8 D_01B0CBD0[];

extern void func_002DD128(float *);
extern void func_01B028C8(int, float *);
extern void func_01B03BC8(int, float *);
extern void func_01B03C28(float *);
extern int func_01B021C0(int);
extern void func_01B00920(void);
extern unsigned long *func_002B49A0(void *, int, int);
extern void func_01B00AF0(int, void *, float *, float *, unsigned long, float, int, float);
extern void func_01B00A00(void);

void func_01B01DE8(void)
{
    float m0[16];
    float m1[16];
    float m2[16];
    float m3[16];
    int alpha;
    int tmp;
    unsigned long *p;

    switch (D_01B07168) {
    case 0:
        {
            int n = 32;
            D_01B0716C--;
            alpha = ((n - D_01B0716C) * 128) / n;
            if (D_01B0716C == 0) {
                /* DEBT(FAKE): Clobber $16 so the timer reload uses the retail register allocation. */
                __asm__("" : : : "$16");
                D_01B0716C = n;
                D_01B07168++;
            }
        }
        break;
    case 1:
        alpha = 128;
        D_01B0716C--;
        if (D_01B0716C == 0) {
            D_01B0716C = 32;
            D_01B07168++;
        }
        break;
    case 2:
        {
            int n = 32;
            D_01B0716C--;
            alpha = (D_01B0716C * 128) / n;
            if (D_01B0716C == 0) {
                D_01B07168++;
            }
        }
        break;
    default:
        return;
    }

    func_002DD128(m3);
    func_01B028C8(-1, m0);
    func_01B03BC8(-1, m1);
    func_01B03C28(m2);
    tmp = func_01B021C0(-1);
    func_01B00920();

    D_01B07158 += 0.02f;
    if (D_01B07158 > 1.0f) {
        D_01B07158 -= 1.0f;
    }

    p = func_002B49A0(D_01B0CBD0, 2, 3);
    func_01B00AF0(tmp, D_01B07154, m0, m3, *p, 0.0f, alpha, D_01B07158);
    func_01B00A00();
}
