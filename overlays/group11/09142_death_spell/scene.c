#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "families/death_magic/reaper_scene_globals.h"
extern void *g_pppPacketPtr;
extern s32 g_motion_ready;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern struct PtrHolder8 *g_sound_cue_0;
extern u8 g_particle_heap_mgr[];
extern s32 g_effect_frame;
extern s32 g_target_dies;
extern s32 g_target_dies_tt_scene[];
extern s32 g_target_survives_tt_scene[];

extern s32 timed_effect_ring_update(void *);
extern void timed_effect_ring_end_quiet(void *);
s32 death_main_update(void) {
    s32 ret;

    if (g_motion_ready == 0) {
        return 0;
    }
    g_pppUpdatePaused = 0;
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    }
    {
        void *h = g_particle_heap_mgr;
        *(void **)&g_PppCurrentHeapMgr = h;
    }
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (g_target_dies != 0) {
        ret = timed_effect_ring_update(g_target_dies_tt_scene);
    } else {
        ret = timed_effect_ring_update(g_target_survives_tt_scene);
    }
    if (ret == 0) {
        if (g_target_dies != 0) {
            timed_effect_ring_end_quiet(g_target_dies_tt_scene);
        } else {
            timed_effect_ring_end_quiet(g_target_survives_tt_scene);
        }
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    if (g_target_dies != 0) {
        if (g_target_dies_tt_scene[0] == 5) {
            op_oef2_se_3d_on(g_sound_cue_0, g_reaper_pos, 0x100);
        }
    } else {
        if (g_target_survives_tt_scene[0] == 5) {
            op_oef2_se_3d_on(g_sound_cue_0, g_reaper_pos, 0x100);
        }
    }
    g_effect_frame++;
    return 1;
}
