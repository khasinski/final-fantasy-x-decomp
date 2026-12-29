/* timed_effect_ring.inc.c with its debug messages at the start and at the end. The functions behind the messages are the empty ones of
 * vector_and_view_matrix.inc.c. */
#define TT_RING_STR_INIT g_msg_tt_scene_init
#define TT_RING_STR_END g_msg_tt_scene_close
#define TT_RING_FN_LOG effect_debug_log
#define TT_RING_FN_ERR effect_debug_error
#define TT_RING_LOG_END 1

#define TT_RING_FN_INIT timed_effect_ring_init
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END timed_effect_ring_end

#include "timed_effect_ring.inc.c"
