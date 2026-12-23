/* Overlay 9581: scalar normalization, debug stubs and timed callbacks. */

#include "timed_effect.h"
extern char D_01B01360[];
extern char D_01B01370[];

void *func_002EF0D0(void *p, int v, int n);
double func_002ED038(float f);
double func_002E9290(double d);
float func_002EC440(double d);

int func_01B00EB8(void)
{
    return 1;
}

int func_01B00EC0(void)
{
    return 1;
}

#define SHARED_FN vec3_normalize_len
#include "shared/func_01B00F60_09528.inc.c"
#undef SHARED_FN

int func_01B00F88(char *fmt, ...)
{
    return 0;
}

void func_01B00FB8(char *fmt, ...)
{
}

int func_01B00FE0(char *fmt, ...)
{
    return 0;
}

void func_01B01010(void)
{
}

void func_01B01018(void)
{
}

void func_01B01020(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B00F88
#define SHARED_S2 D_01B01360
#define SHARED_S3 func_01B00FB8
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int timed_effect_ring_update(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN timed_effect_ring_end_quiet
#define SHARED_S1 func_01B00FB8
#define SHARED_S2 D_01B01370
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
