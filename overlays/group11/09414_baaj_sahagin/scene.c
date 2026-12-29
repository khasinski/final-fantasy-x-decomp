/* Effect 09414: event scene effect with three timelines that start on effect flags 0 to 2 of the event script; flag 3
 * ends it. The first shows smoke, the second a pole and two rocks. The third attaches a particle effect to a bone of
 * monster 4 and lets blood sprites fly from a bone of monster 1. No battle command uses it. */
/* 09414: a sahagin is eaten. One step of the effect: three scenes by the effect flags 0 to 2, flag 3 ends it. */
#include "common.h"
#include "shared/task/timed/timed_effect.h"

#include "shared/battle/resident_api.h"
#include "effect_runtime.h"
extern int g_effect_id;
extern void *g_ppp_packet_buf;
extern void *g_shape_packet_buf;
extern TtRing g_s1_tt_scene;
extern TtRing g_s2_tt_scene;
extern TtRing g_s3_tt_scene;
extern char g_msg_s1_time[];
extern char g_msg_s2_time[];
extern char g_msg_s3_time[];
extern char g_msg_effect_terminate[];

extern void *g_pppPacketPtr;

extern int effect_debug_log(char *, ...);
extern int effect_debug_screen_print(char *, ...);
extern void effect_debug_screen_locate(int, int);
extern int timed_effect_ring_update(TtRing *);
extern int timed_effect_ring_end(TtRing *);

int sahagin_eaten_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_buf;
    g_shape_packet_ptr = g_shape_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(32, 26);
        effect_debug_screen_print(g_msg_s1_time, g_s1_tt_scene.frame);
        timed_effect_ring_update(&g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_screen_locate(32, 27);
        effect_debug_screen_print(g_msg_s2_time, g_s2_tt_scene.frame);
        timed_effect_ring_update(&g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        effect_debug_screen_locate(32, 28);
        effect_debug_screen_print(g_msg_s3_time, g_s3_tt_scene.frame);
        timed_effect_ring_update(&g_s3_tt_scene);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_end(&g_s1_tt_scene);
        timed_effect_ring_end(&g_s2_tt_scene);
        timed_effect_ring_end(&g_s3_tt_scene);
        effect_debug_log(g_msg_effect_terminate);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
