#define TT_RING_STR_INIT D_01B04560
#define TT_RING_STR_END D_01B04570
#define TT_RING_FN_LOG func_01B02910
#define TT_RING_FN_ERR func_01B02940
#define TT_RING_LOG_END 1

#define TT_RING_FN_INIT timed_effect_ring_init
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END func_01B03450

#include "../../timed_effect_ring.inc.c"
