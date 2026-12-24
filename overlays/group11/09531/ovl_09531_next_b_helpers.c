/* Battle-effect overlay 09531: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *memset(void *, int, int);
double fptodp(float);
double sqrt(double);
float dptofp(double);
extern char g_msg_tt_scene_init[];
extern char g_msg_tt_scene_end[];
#define SHARED_FN vec3_normalize_len
#include "shared/func_01B00F60_09528.inc.c"
#undef SHARED_FN

int effect_debug_log(char *fmt, ...)
{
    return 0;
}

void effect_debug_error(char *fmt, ...)
{
}

int effect_debug_screen_print(char *fmt, ...)
{
    return 0;
}

void func_01B01218(void)
{
}

void func_01B01220(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 effect_debug_log
#define SHARED_S2 g_msg_tt_scene_init
#define SHARED_S3 effect_debug_error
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
#define SHARED_S1 effect_debug_error
#define SHARED_S2 g_msg_tt_scene_end
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
