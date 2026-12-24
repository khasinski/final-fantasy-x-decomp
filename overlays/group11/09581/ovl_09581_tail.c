/* Overlay 9581: scalar normalization, debug stubs and timed callbacks. */

#include "timed_effect.h"
extern char g_msg_tt_scene_init[];
extern char g_msg_tt_scene_close[];

void *memset(void *p, int v, __SIZE_TYPE__ n);
double fptodp(float f);
double sqrt(double d);
float dptofp(double d);

int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}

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

void func_01B01010(void)
{
}

void func_01B01018(void)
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
#define SHARED_S2 g_msg_tt_scene_close
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
