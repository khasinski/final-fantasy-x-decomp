/* Effect 09685: windows and a ball trail for a ball minigame, driven by Atel effect flags. While flag 9 is set, flags
 * 0 to 8 open and close nine window particles that stay fixed in front of the camera; a window that closes plays a
 * closing particle, but not when flag 10 closes all of them. While flag 11 is set, a particle trail follows the ball.
 * Flag 12 ends the effect, flag 13 ends it when the minigame is failed. No battle command uses this effect. */
/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B02260..0x01B02458 (2 functions).
 */
#include "common.h"
#include "ffx/op_timed.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "window_timeline.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern void *g_anim_particle_packet_ptr;
extern u8 g_particle_heap_mgr[];
extern char g_msg_minigame_fail_effect_shutdown[];
extern char g_msg_effect_terminate_time[];

extern int effect_debug_log(const char *, ...);
extern int timed_effect_ring_update(TtRing *);
extern int timed_effect_ring_end(TtRing *);

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 g_cue_done
#define SHARED_S2 g_ready_sent
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/task/timed/timed_effect_ready_preincrement.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int jecht_shot_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    g_anim_particle_packet_ptr = g_anim_particle_packet_buf;
    if (AtelGetEffectFlag(0xD) != 0) {
        timed_effect_ring_end(&g_s1_tt_scene);
        op_func_before_wot_free((u32)g_window_draw_hook_id);
        op_wot_triger(0);
        effect_debug_log(g_msg_minigame_fail_effect_shutdown);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    if (AtelGetEffectFlag(0xB) != 0) {
        timed_effect_ring_update(&g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(0xC) != 0) {
        timed_effect_ring_end(&g_s1_tt_scene);
        timed_effect_ring_end(&g_s2_tt_scene);
        op_func_before_wot_free((u32)g_window_draw_hook_id);
        op_wot_triger(0);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
