/* Effect 09337: smoke at one fixed place of the map, for an event scene; the log string calls it s1_smoke. It is a
 * timed list with one entry: from frame 5 on particle part 0 is drawn until it ends. The event script controls it
 * with two effect flags: flag 0 lets the list run, flag 1 stops it and ends the effect. */
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09337
 * Load base: 0x01B00000, .text: 0x01B00618..0x01B00EB4
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/looping_particle.h"

#include "shared/math/vector_normalization.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_smoke_part;
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_smoke_close[];
extern char g_msg_effect_init[];
extern char g_msg_s0_time[];
extern char g_msg_effect_terminate_time[];

extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
int effect_debug_screen_print(char *fmt, ...);
void effect_debug_screen_locate(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int effect_unused_stub_return_1(void)
{
    return 1;
}

int landing_part0_start(void)
{
    Slot80 *p = &g_smoke_part;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    particle_pose_set(p, 393.8070068359375f, -300.0f, 3130.027099609375f, 0.26499900221824646f);
}

int landing_part0_update(void)
{
    return RunPart(&g_smoke_part);
}

int landing_part0_end(void)
{
    effect_debug_log(g_msg_smoke_close, g_effect_frame);
    return FreePart(&g_smoke_part);
}

#define SHARED_INIT_MESSAGE g_msg_effect_init
#include "shared/task/timed/timed_effect_single_ring_init.inc.c"
#undef SHARED_INIT_MESSAGE

int effect_release_stub(void)
{
    return 1;
}

int effect_callback08_stub(void)
{
    return 1;
}

#include "shared/task/timed/timed_effect_ready_poll.inc.c"

#define SHARED_TIME_MESSAGE g_msg_s0_time
#define SHARED_RING_END timed_effect_ring_end_quiet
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

#include "shared/debug/effect_debug_output.inc.c"

void func_01B00BD8(void)
{
}

void func_01B00BE0(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

#include "shared/task/timed/timed_effect_ring_debug_init.inc.c"
