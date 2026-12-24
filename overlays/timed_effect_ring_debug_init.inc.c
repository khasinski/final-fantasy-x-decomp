/* timed_effect_ring.inc.c with its debug message at the start only; the end reports entries that are left over. The text of that report
 * is g_msg_tt_scene_close if the includer does not name another one. */
#define TT_RING_STR_INIT g_msg_tt_scene_init
#ifndef TT_RING_STR_END
#define TT_RING_STR_END g_msg_tt_scene_close
#endif
#define TT_RING_FN_LOG effect_debug_log
#define TT_RING_FN_ERR effect_debug_error

#define TT_RING_FN_INIT timed_effect_ring_init
#define TT_RING_FN_UPDATE timed_effect_ring_update
#define TT_RING_FN_END timed_effect_ring_end_quiet

#include "timed_effect_ring.inc.c"
