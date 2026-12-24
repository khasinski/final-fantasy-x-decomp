#define TT_RING_STR_INIT g_msg_tt_scene_init
#define TT_RING_STR_END g_msg_tt_scene_close
#define TT_RING_FN_LOG effect_debug_log
#define TT_RING_FN_ERR effect_debug_error
#define TT_RING_LOG_END 1

#define TT_RING_STUB_0 func_01B01198
#define TT_RING_STUB_1 func_01B011A0
#define TT_RING_STUB_2 func_01B011A8
#define TT_RING_STUB_3 func_01B011B0
#define TT_RING_STUB_4 func_01B011B8
#define TT_RING_STUB_5 func_01B011C0

#define TT_RING_FN_INIT timed_effect_ring_init
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END timed_effect_ring_end

#include "../../timed_effect_ring.inc.c"
