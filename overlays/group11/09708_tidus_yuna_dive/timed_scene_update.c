/* Effect 09708: water effects around Tidus and Yuna, at the fixed height of the water surface. While Atel effect flag
 * 0 is set, a timeline draws ripples around Yuna, then effects at the legs of Tidus, and then lights and ripples
 * around both. Flag 2 plays the dive effect at Tidus, flag 1 ends everything. No battle command uses this effect. */
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "packet_state.h"
extern int g_motion_ready;
extern u8 g_particle_heap_mgr;
extern u8 g_tt_scene;
extern char g_msg_effect_terminate_time[];

extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

extern int effect_debug_log(char *, ...);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
int macalania_spring1_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&g_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(&g_dive_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(&g_tt_scene);
        timed_effect_ring_end(&g_dive_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
