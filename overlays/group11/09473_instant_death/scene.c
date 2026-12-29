#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "shared/task/timed/motion_heap_globals.h"
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern int g_effect_frame;
extern unsigned char g_tt_scene[];
extern void *g_pppPacketPtr;
extern void effect_debug_screen_locate(int, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);
#ifdef FFX_EFFECT_JP
extern char g_msg_s0time[];
extern int effect_debug_screen_print(char *, ...);
#endif
int instant_death_update(void) {
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    effect_debug_screen_locate(32, 26);
#ifdef FFX_EFFECT_JP
    effect_debug_screen_print(g_msg_s0time, *(int *)g_tt_scene);
#endif
    if (timed_effect_ring_update(g_tt_scene) == 0) {
        timed_effect_ring_end_quiet(g_tt_scene);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
