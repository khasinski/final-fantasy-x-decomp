#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern int g_effect_frame;
extern unsigned char g_tt_scene[];
extern void *g_pppPacketPtr;
extern void effect_debug_screen_locate(int, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);
int instant_death_update(void) {
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    effect_debug_screen_locate(32, 26);
    if (timed_effect_ring_update(g_tt_scene) == 0) {
        timed_effect_ring_end_quiet(g_tt_scene);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
