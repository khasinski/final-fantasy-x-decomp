/* EE battle-effect overlay 09531: byte-exact C.
 * .text 0x01B00F40..0x01B010BC (1 function).
 */
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "effect_runtime.h"
extern int g_motion_ready;
extern HeapMgr g_particle_heap_mgr;
extern float g_ball_pos_history[][4];
extern TtRing g_s1_tt_scene;
extern TtRing g_s0_tt_scene;
extern char g_msg_s0_time[];
extern char g_msg_s1_time[];
extern char g_msg_effect_terminate[];

extern void *g_pppPacketPtr;

struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

int effect_debug_log(char *fmt, ...);
int effect_debug_screen_print(char *fmt, ...);
void effect_debug_screen_locate(int a, int b);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int besaid_swim_update(void)
{
    int i;
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    for (i = 8; i >= 0; i--) {
        g_ball_pos_history[i + 1][0] = g_ball_pos_history[i][0];
        g_ball_pos_history[i + 1][1] = g_ball_pos_history[i][1];
        g_ball_pos_history[i + 1][2] = g_ball_pos_history[i][2];
    }
    Ch_ElemGetPos(g_ball_chr, 0, 0, (struct Vec4 *)g_ball_pos_history);
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(0x20, 0x1A);
        effect_debug_screen_print(g_msg_s0_time, g_s0_tt_scene.frame);
        timed_effect_ring_update(&g_s0_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_screen_locate(0x20, 0x1B);
        effect_debug_screen_print(g_msg_s1_time, g_s1_tt_scene.frame);
        timed_effect_ring_update(&g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_end_quiet(&g_s0_tt_scene);
        timed_effect_ring_end_quiet(&g_s1_tt_scene);
        effect_debug_log(g_msg_effect_terminate);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
