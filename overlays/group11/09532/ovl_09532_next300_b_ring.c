#define TT_RING_STR_INIT D_01B02010
#define TT_RING_STR_END D_01B02020
#define TT_RING_FN_LOG func_01B01380
#define TT_RING_FN_ERR func_01B013B0

#define TT_RING_FN_INIT timed_effect_ring_init
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END timed_effect_ring_end_quiet

#include "../../timed_effect_ring.inc.c"
