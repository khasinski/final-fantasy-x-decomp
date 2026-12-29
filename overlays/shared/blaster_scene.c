#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "attack_state.h"
typedef unsigned char u8;

extern int g_motion_ready;
extern void *g_ppp_packet_buf;
extern u8 g_particle_heap_mgr[];
extern int g_effect_frame;

extern void *g_pppPacketPtr;

#ifdef FFX_EFFECT_JP
extern int effect_debug_screen_print(char *, ...);
extern char g_msg_s0time[];
#endif
extern void effect_debug_screen_locate(int, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);

int blaster_update(void)
{
    int r;

    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    effect_debug_screen_locate(0x20, 0x1A);
#ifdef FFX_EFFECT_JP
    effect_debug_screen_print(g_msg_s0time, *(int *)g_motion_177_tt_scene);
#endif
    if (g_caster_motion_variant == 0) {
        r = timed_effect_ring_update(g_motion_177_tt_scene);
    } else {
        r = timed_effect_ring_update(g_motion_185_tt_scene);
    }
    if (r == 0) {
        if (g_caster_motion_variant == 0) {
            timed_effect_ring_end_quiet(g_motion_177_tt_scene);
        } else {
            timed_effect_ring_end_quiet(g_motion_185_tt_scene);
        }
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame += 1;
    return 1;
}
