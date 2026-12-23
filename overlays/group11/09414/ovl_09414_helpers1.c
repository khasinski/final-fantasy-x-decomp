/* Overlay 09528: particle scene and timed callback helpers. */

#include "timed_effect.h"
extern char D_01B02C20[];
extern char D_01B02C30[];

void *func_002EF0D0(void *p, int v, int n);

int func_01B01EB0(char *fmt, ...);
void func_01B01EE0(char *fmt, ...);

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 func_01B01EB0
#define SHARED_S2 D_01B02C20
#define SHARED_S3 func_01B01EE0
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int timed_effect_ring_update(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN timed_effect_ring_end
#define SHARED_S1 func_01B01EB0
#define SHARED_S2 D_01B02C30
#define SHARED_S3 func_01B01EE0
#include "shared/func_01B02360_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
