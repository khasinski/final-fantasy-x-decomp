/* Overlay 09755: vector and matrix helpers, the compiled-out debug output and the ring of timed effects without messages. */
#define VECTOR_HELPERS_COPY_ROW2
#include "shared/math/vector_and_view_matrix.inc.c"

void func_01B01258(void)
{
}

void func_01B01260(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

void func_01B01270(void)
{
}

void func_01B01278(void)
{
}

void func_01B01280(void)
{
}

#define TT_RING_FN_INIT timed_effect_ring_init_quiet
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END timed_effect_ring_end_quiet
#include "timed_effect_ring.inc.c"
