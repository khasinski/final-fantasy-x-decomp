/* Battle-effect overlay 09531: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
double func_002ED038(float);
double func_002E9290(double);
float func_002EC440(double);
extern char D_01B015C0[];
extern char D_01B015D0[];
#define SHARED_FN vec3_normalize_len
#include "shared/func_01B00F60_09528.inc.c"
#undef SHARED_FN

int func_01B01190(char *fmt, ...)
{
    return 0;
}

void func_01B011C0(char *fmt, ...)
{
}

int func_01B011E8(char *fmt, ...)
{
    return 0;
}

void func_01B01218(void)
{
}

void func_01B01220(void)
{
}

void func_01B01228(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B01190
#define SHARED_S2 D_01B015C0
#define SHARED_S3 func_01B011C0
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
#define SHARED_S1 func_01B011C0
#define SHARED_S2 D_01B015D0
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
