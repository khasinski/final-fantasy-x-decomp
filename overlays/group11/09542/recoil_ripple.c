/* Effect 09542: two particle effects of an event scene, at two fixed places close to each other. The log strings call
 * them s1_hamon (ripple) and s1_nokezori (bending backwards). Both start at frame 60 of a timed list. The list runs
 * while effect flag 0 of the event script is set; flag 1 ends the effect. */
/* EE Battle-Effect Overlay: group 0x11, file 09542
 * Load base: 0x01B00000, .text: 0x01B008D0..0x01B016B4
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/looping_particle.h"
#include "shared/particle/particle_scene_setup.h"
#include "shared/math/vector_normalization.h"
extern char g_msg_s1_hamon_init[];
extern char g_msg_s1_hamon_close[];

extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern char g_msg_s1_nokezori_init[];
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern char g_msg_s1_nokezori_close[];
extern char g_msg_op_effect_init[];
extern char g_msg_s0_time[];
extern char g_msg_effect_terminate_time[];

extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
int effect_debug_screen_print(char *fmt, ...);
void effect_debug_screen_locate(int x, int y);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int bevelle_fayth_recoil_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_nokezori_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    SetPartPosition(p, 0.0f, -7.999999f, -26.20008f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.011298f);
}

int bevelle_fayth_recoil_update(Slot80 *p)
{
    return RunPart(p);
}

int bevelle_fayth_recoil_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_nokezori_close, g_effect_frame);
    return FreePart(p);
}

int bevelle_fayth_ripple_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hamon_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    SetPartPosition(p, 1.799998f, -7.79998f, -24.099463f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.091498f);
}

int bevelle_fayth_ripple_update(Slot80 *p)
{
    return RunPart(p);
}

int bevelle_fayth_ripple_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_hamon_close, g_effect_frame);
    return FreePart(p);
}

int bevelle_fayth_effect_init(int effect_id)
{
    effect_debug_log(g_msg_op_effect_init);
    SetupSceneParticles(effect_id);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 2);
    return 1;
}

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
#define SHARED_S9 timed_effect_ring_end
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

#include "shared/math/vector_and_view_matrix.inc.c"

void func_01B013C0(void)
{
}

void func_01B013C8(void)
{
}

void effect_debug_screen_locate(int x, int y)
{
}

void func_01B013D8(void)
{
}

#include "shared/task/timed/timed_effect_ring_debug.inc.c"
