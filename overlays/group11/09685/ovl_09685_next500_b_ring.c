#define TT_RING_STR_INIT D_01B04560
#define TT_RING_STR_END D_01B04570
#define TT_RING_FN_LOG effect_debug_log
#define TT_RING_FN_ERR effect_debug_error
#define TT_RING_LOG_END 1

#define TT_RING_FN_INIT timed_effect_ring_init
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END timed_effect_ring_end

#include "../../timed_effect_ring.inc.c"
