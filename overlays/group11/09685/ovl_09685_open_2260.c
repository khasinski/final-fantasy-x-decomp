/* EE Battle-Effect Overlay: group 0x11, file 09685
 * .text: 0x01B02260..0x01B02458 (2 functions).
 */
#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern void *g_anim_particle_packet_ptr;
extern int g_effect_id;
extern u8 g_particle_heap_mgr[];
extern int g_effect_frame;
extern s32 g_window_draw_hook_id;
extern u8 g_s1_tt_scene[];
extern u8 g_s2_tt_scene[];
extern char g_msg_minigame_fail_effect_shutdown[];
extern char g_msg_effect_terminate_time[];

extern int effect_debug_log(const char *, ...);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end(void *);
#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 g_cue_done
#define SHARED_S2 g_ready_sent
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/func_01B01A08_09089.inc.c"
#include "ovl_globals.h"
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
        timed_effect_ring_end(g_s1_tt_scene);
        op_func_before_wot_free((u32)g_window_draw_hook_id);
        op_wot_triger(0);
        effect_debug_log(g_msg_minigame_fail_effect_shutdown);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    if (AtelGetEffectFlag(0xB) != 0) {
        timed_effect_ring_update(g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(0xC) != 0) {
        timed_effect_ring_end(g_s1_tt_scene);
        timed_effect_ring_end(g_s2_tt_scene);
        op_func_before_wot_free((u32)g_window_draw_hook_id);
        op_wot_triger(0);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
