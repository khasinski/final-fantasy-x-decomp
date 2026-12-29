/* Overlay 09528: two callbacks without work, the compiled-out debug output and the ring of timed effects. */
int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}

#include "shared/debug/effect_debug_output.inc.c"

void func_01B010A8(void)
{
}

void func_01B010B0(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

#define TT_RING_STR_END g_msg_tt_scene_end
#include "shared/task/timed/timed_effect_ring_debug_init.inc.c"
