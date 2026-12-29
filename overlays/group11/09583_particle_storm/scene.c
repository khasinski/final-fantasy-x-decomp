/* Effect 09583: particle effects of an event scene at two fixed points of the map, driven by the effect flags of the
 * event script. While flag 0 is set, the part "s1_genko" plays at the first point, a second copy from frame 200 on.
 * Flag 1 starts the second timeline: at its frame 31 the genko parts stop, and at frame 32 "s2_storm" starts at the
 * other point with its own resource file. Flag 2 ends the effect. The parts are in pyreflies.c. */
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
extern TtRing g_s1_tt_scene;
extern TtEnt g_s1_effect_timeline[];
extern char g_msg_op_effect_init[];

extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

extern TtRing g_s2_tt_scene;
extern TtEnt g_s2_effect_timeline[];

int evrae_pyreflies_init(int effectId)
{
    effect_debug_log(g_msg_op_effect_init);
    SetupSceneParticles(effectId);
    timed_effect_ring_init(&g_s1_tt_scene, g_s1_effect_timeline, 2);
    timed_effect_ring_init(&g_s2_tt_scene, g_s2_effect_timeline, 1);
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

int evrae_pyreflies_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(0x20, 0x1A);
        effect_debug_screen_locate(0x20, 0);
        effect_debug_screen_print(g_msg_time, g_s1_tt_scene.frame);
        timed_effect_ring_update(&g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_screen_locate(0x20, 1);
        effect_debug_screen_print(g_msg_time, g_s2_tt_scene.frame);
        timed_effect_ring_update(&g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_end_quiet(&g_s1_tt_scene);
        timed_effect_ring_end_quiet(&g_s2_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
