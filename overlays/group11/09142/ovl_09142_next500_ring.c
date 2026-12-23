#define TT_RING_STUB_V1 func_01B031E8
#define TT_RING_STUB_V2 func_01B03238
#define TT_RING_STUB_V3 func_01B03280
#define TT_RING_STUB_0 func_01B032D0
#define TT_RING_STUB_1 func_01B032D8
#define TT_RING_STUB_2 func_01B032E0
#define TT_RING_STUB_3 func_01B032E8
#define TT_RING_STUB_4 func_01B032F0
#define TT_RING_STUB_5 func_01B032F8

#define TT_RING_FN_INIT timed_effect_ring_init_quiet
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END timed_effect_ring_end_quiet

#include "../../timed_effect_ring.inc.c"
