#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "shared/battle/effect_api.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;
extern s32 g_motion_ready;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern void *g_anim_particle_packet_ptr;
extern int g_effect_id;
extern u8 g_particle_heap_mgr[];
extern s32 g_effect_frame;
extern u8 g_tt_scene[];

s32 mega_death_main_update(void) {
    if (g_motion_ready == 0) {
        return 0;
    }
    g_pppUpdatePaused = 0;
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    g_anim_particle_packet_ptr = g_anim_particle_packet_buf;
    if (timed_effect_ring_update(g_tt_scene) == 0) {
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
