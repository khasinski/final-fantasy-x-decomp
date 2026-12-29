/* EE Battle-Effect Overlay: group 0x11, file 09541
 * .text: 0x01B00BA0..0x01B00C68 (1 function).
 */
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "transformation_timeline.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern u8 g_particle_heap_mgr[];
extern char g_msg_effect_terminate_time[];

extern int effect_debug_log(const char *, ...);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
int bevelle_transform_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(g_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(g_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
