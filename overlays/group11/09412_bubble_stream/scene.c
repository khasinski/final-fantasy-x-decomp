/* Effect 09412: bubbles at a fixed place of an event scene; the log text of its end function calls them s1_bubble,
 * and no command uses this effect. It is one particle part in a timed list with a single entry. The event script
 * controls it by effect flags: the particles run while flag 0 is set, and flag 1 closes the list and ends the effect. */
/* EE Battle-Effect Overlay: group 0x11, file 09412
 * Load base: 0x01B00000, .text: 0x01B005C0..0x01B00E5C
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
extern Slot80 g_bubble_part;
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_bubble_close[];
extern char g_msg_effect_init[];
extern char g_msg_time[];
extern char g_msg_effect_terminate_time[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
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

int extractor_bubbles_part0_start(void)
{
    Slot80 *p = &g_bubble_part;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    SetPartPosition(p, 13.0f, 70.0f, -57.0f);
    SetPartAngles(p, -0x1600, 0, 0);
    SetPartScale(p, 0.2804970145f);
}

int extractor_bubbles_part0_update(void)
{
    pppSetMatrix(&g_bubble_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(&g_bubble_part, PARTICLE_STEP_CALLBACKS) == 0;
}

int extractor_bubbles_part0_end(void)
{
    effect_debug_log(g_msg_bubble_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_bubble_part);
    return 1;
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

#define SHARED_TIME_MESSAGE g_msg_time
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

void func_01B00B80(void)
{
}

void func_01B00B88(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

#include "shared/task/timed/timed_effect_ring_debug_init.inc.c"
