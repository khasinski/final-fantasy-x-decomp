/* Effect 09581: particle effect of an event scene at two fixed points of the map; the log strings call the part
 * "s1_shitai". The first copy starts at frame 65, the second at frame 120, each with a random size, and a copy that
 * ends starts again. The event script drives it: effect flag 0 lets the timeline run, flag 1 stops both copies and
 * ends the effect. The callbacks of the part are in pyrefly_motion.c. */
/* EE Battle-Effect Overlay: group 0x11, file 09337
 * Load base: 0x01B00000, .text: 0x01B00618..0x01B00EB4
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "shared/particle/particle_scene_setup.h"
#include "ffx/oef2.h"
#include "shared/task/timed/timed_effect.h"

extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern char g_msg_op_effect_init[];

extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

void home_pyreflies_lerp_origin(void);

int home_pyreflies_init(int effectId)
{
    home_pyreflies_lerp_origin();
    effect_debug_log(g_msg_op_effect_init);
    SetupSceneParticles(effectId);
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
#include "shared/battle/resident_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

extern int g_effect_frame;
extern char g_msg_time[];
extern char g_msg_effect_terminate_time[];
int effect_debug_screen_print(char *fmt, ...);
void effect_debug_screen_locate(int, int);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int home_pyreflies_update(void)
{
    /* DEBT(PADDING): unused local matching original 0x30 stack frame. */
    int pad[4];
    (void)pad;
    if (Sg_GetCurExecFrames() == 0 || g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(0x820, 0x80E);
        effect_debug_screen_print(g_msg_time, g_tt_scene.frame);
        timed_effect_ring_update(&g_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end_quiet(&g_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
