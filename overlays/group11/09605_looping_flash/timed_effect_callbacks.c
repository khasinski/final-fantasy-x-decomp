/* EE battle-effect overlay 09605: byte-exact C.
 * .text 0x01B00A78..0x01B00C38.
 * Shared vector/matrix, particle scene, and timed callback helpers.
 */
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern char g_msg_s0_time[];
extern char g_msg_effect_terminate_time[];

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
int effect_debug_screen_print(char *fmt, ...);
void effect_debug_screen_locate(int a, int b);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int effect_callback08_stub(void)
{
    return 1;
}

#include "shared/task/timed/timed_effect_ready_poll.inc.c"

#define SHARED_TIME_MESSAGE g_msg_s0_time
#define SHARED_RING_END timed_effect_ring_end
#include "shared/task/timed/atel_timed_effect_update.inc.c"
#undef SHARED_TIME_MESSAGE
#undef SHARED_RING_END

int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}
