#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
extern int g_s1_tt_scene_ended;
extern int g_s2_tt_scene_ended;
extern int g_motion_ready;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern u8 g_particle_heap_mgr;
extern int g_effect_frame;
extern u8 g_s1_tt_scene;
extern u8 g_s2_tt_scene;
extern u8 g_s3_tt_scene;
extern char g_msg_effect_terminate[];

extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

extern int effect_debug_log(char *, ...);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);

int macalania_spring3_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        if (g_s1_tt_scene_ended == 0) {
            g_s1_tt_scene_ended = 1;
            timed_effect_ring_end(&g_s1_tt_scene);
        }
        timed_effect_ring_update(&g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        if (g_s2_tt_scene_ended == 0) {
            g_s2_tt_scene_ended = 1;
            timed_effect_ring_end(&g_s2_tt_scene);
        }
        timed_effect_ring_update(&g_s3_tt_scene);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_end(&g_s3_tt_scene);
        effect_debug_log(g_msg_effect_terminate, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    } else {
        g_effect_frame++;
    }
    return 1;
}
