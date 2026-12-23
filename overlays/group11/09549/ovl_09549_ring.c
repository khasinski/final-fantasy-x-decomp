#define TT_RING_STR_INIT D_01B070E0
#define TT_RING_STR_END D_01B070F0
#define TT_RING_FN_LOG func_01B063F0
#define TT_RING_FN_ERR func_01B06420
#define TT_RING_LOG_END 1

#define TT_RING_FN_INIT timed_effect_ring_init
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END timed_effect_ring_end

#include "../../timed_effect_ring.inc.c"
