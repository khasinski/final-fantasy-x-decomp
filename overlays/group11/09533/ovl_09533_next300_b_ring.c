#define TT_RING_STR_INIT D_01B03978
#define TT_RING_STR_END D_01B03988
#define TT_RING_FN_LOG func_01B02BC0
#define TT_RING_FN_ERR func_01B02BF0

#define TT_RING_FN_INIT timed_effect_ring_init
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END timed_effect_ring_end_quiet

#include "../../timed_effect_ring.inc.c"
