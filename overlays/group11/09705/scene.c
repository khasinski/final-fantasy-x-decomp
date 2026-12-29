/* Effect 09705: a light show for 14 weapon numbers, one timeline each. Atel effect flag 2n starts the timeline of
 * weapon n and flag 2n+1 ends it; flag 28 ends the effect. A timeline plays a light, a flash and one or two sparkles
 * at the place stored for the weapon, and all but the last two also flash the whole screen. Odd weapon numbers use a
 * second set of particles. No battle command uses this effect. */
#include "shared/particle/particle_scene_setup.h"
#include "shared/task/timed/timed_effect.h"

extern void *g_pppPacketPtr;

extern int g_effect_timeline_counts[14];
extern void *g_effect_timelines[14];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_frame;
extern TtRing g_tt_scenes[14];
extern char g_msg_op_effect_init[];
extern char g_msg_effect_terminate_time[];

void celestial_mirror_update_weapon_rings(void);
int effect_debug_log(char *, ...);
void timed_effect_ring_init(TtRing *, void *, int);
int celestial_mirror_effect_init(int effectId)
{
    int i;

    effect_debug_log(g_msg_op_effect_init);
    SetupSceneParticles(effectId);
    for (i = 0; i < 14; i++) {
        timed_effect_ring_init(&g_tt_scenes[i], g_effect_timelines[i], g_effect_timeline_counts[i]);
    }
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
#include "shared/task/timed/timed_effect_ready_preincrement.inc.c"
#include "shared/battle/resident_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int celestial_mirror_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    celestial_mirror_update_weapon_rings();
    if (AtelGetEffectFlag(0x1C) != 0) {
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}

int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}
