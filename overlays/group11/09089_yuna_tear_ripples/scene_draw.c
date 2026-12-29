/* EE Battle-Effect Overlay: group 0x11, file 09089
 * .text: 0x01B01AC0..0x01B01BE8 (1 function).
 */
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "particle_timelines.h"
extern void *g_pppPacketPtr;
extern void *g_ppp_packet_buf;
extern char g_msg_effect_terminate_time[];

extern int effect_debug_log(char *, ...);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
int spring_effect_draw(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(g_tear_tt_scene);
        timed_effect_ring_update(g_hamon2_tt_scene);
    }
    if (AtelGetEffectFlag(4) != 0) {
        timed_effect_ring_update(g_hamon_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(g_tear_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(g_tear2_tt_scene);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_end(g_tear2_tt_scene);
        timed_effect_ring_end(g_hamon2_tt_scene);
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
