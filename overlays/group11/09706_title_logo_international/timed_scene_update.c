/* Effect 09706: draws the title logo of the game as a particle that always faces the camera; its textures hold the
 * logo drawing and the lettering INTERNATIONAL. Atel effect flag 0 installs the draw callback, flag 1 removes it and
 * ends the effect. The callback saves two areas of video memory, loads the logo textures, draws and puts the saved
 * areas back. No battle command uses this effect. */
#include "common.h"
#include "ffx/op_timed.h"
#include "shared/battle/resident_api.h"
extern int g_motion_ready, g_flag0_started, g_title_draw_frame, g_draw_hook_id, g_effect_id, g_effect_frame, g_pad_held;
extern void *g_ppp_packet_buf, *g_PppCurrentHeapMgr, *g_pppPacketPtr;
extern void title_vram_swap_draw_cb(void *first, void *second);
extern u8 g_particle_heap_mgr[], g_pppScreenMatrix[], g_pppCameraMatrix[], g_tt_scene[];
extern int TkGetControlerHist(int, int, int);
extern int timed_effect_ring_end_quiet(void *);

#ifdef FFX_EFFECT_JP
extern int effect_debug_log(char *, ...);
extern char g_msg_tt_terminate_time[];
#endif
int title_update(void) {
    if (g_motion_ready == 0) {
        return 0;
    }
    { int *p530 = &g_pad_held; *p530 = TkGetControlerHist(0, 0, 0); }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) && g_flag0_started == 0) {
#if !defined(FFX_EFFECT_EARLY_TITLE) && !defined(FFX_EFFECT_JP)
        g_title_draw_frame = 0;
#endif
        g_draw_hook_id = op_func_before_wot_set(title_vram_swap_draw_cb, 0, 0, 0);
        op_wot_triger(1);
        g_flag0_started++;
    }
    if (AtelGetEffectFlag(1)) {
        op_func_before_wot_free(g_draw_hook_id);
        op_wot_triger(0);
        timed_effect_ring_end_quiet(g_tt_scene);
#ifdef FFX_EFFECT_JP
        effect_debug_log(g_msg_tt_terminate_time, g_effect_frame);
#endif
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
