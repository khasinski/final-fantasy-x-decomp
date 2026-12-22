#include "p6_overlay.h"

extern void func_01B09E28(void *);
extern void func_01B0D820(float (*dst)[4], float (*a)[4], float (*b)[4]);
extern float eff_sin_t[];

#define P6_SIN(a) eff_sin_t[((a) & 0xFFFF) >> 4]
#define P6_COS(a) eff_sin_t[((a) + 0x4000 & 0xFFFF) >> 4]

void func_01B0D328(register void *a0, register unsigned char a1)
{
    struct { void *p; unsigned char f4; unsigned char f5; } m;
    m.p = a0;
    m.f5 = a1;
    func_01B09E28(&m);
}

#define SHARED_FN func_01B0D388
#define SHARED_S1 func_01B0D820
#include "shared/func_01B088C8_09047.inc.c"
#undef SHARED_FN
#undef SHARED_S1
