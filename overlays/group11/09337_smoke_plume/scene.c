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

#define SHARED_FN timed_effect_single_ring_init
#define SHARED_S1 effect_debug_log
#define SHARED_S2 g_msg_effect_init
#define SHARED_S3 g_work_mem
#define SHARED_S4 g_particle_heap_buf
#define SHARED_S5 g_ppp_packet_buf
#define SHARED_S6 g_effect_id
#define SHARED_S7 g_effect_oef2
#define SHARED_S8 g_effect_oef2_data
#define SHARED_S9 g_particle_cfg
#define SHARED_S10 g_particle_heap_mgr
#define SHARED_S11 timed_effect_ring_init
#define SHARED_S12 g_tt_scene
#define SHARED_S13 g_effect_timeline
#include "shared/task/timed/timed_effect_single_ring_init.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
#undef SHARED_S11
#undef SHARED_S12
#undef SHARED_S13

int effect_release_stub(void)
{
    return 1;
}

int effect_callback08_stub(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 g_cue_done
#define SHARED_S2 g_ready_sent
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/task/timed/timed_effect_ready_poll.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_atel_main_update
#define SHARED_S1 g_motion_ready
#define SHARED_S2 g_particle_heap_mgr
#define SHARED_S3 g_ppp_packet_buf
#define SHARED_S4 effect_debug_screen_locate
#define SHARED_S5 effect_debug_screen_print
#define SHARED_S6 g_msg_s0_time
#define SHARED_S7 g_tt_scene
#define SHARED_S8 timed_effect_ring_update
#define SHARED_S9 timed_effect_ring_end_quiet
#define SHARED_S10 effect_debug_log
#define SHARED_S11 g_msg_effect_terminate_time
#define SHARED_S12 g_effect_frame
#define SHARED_S13 g_effect_id
#include "shared/task/timed/atel_timed_effect_update.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
#undef SHARED_S11
#undef SHARED_S12
#undef SHARED_S13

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
