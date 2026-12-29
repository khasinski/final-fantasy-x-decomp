/* Effect 09420: event scene effect with Tidus and a monster in four timelines that start on effect flags 1 to 4 of
 * the event script; flag 5 ends it. The first shows a crash, falling rocks, water and smoke, the third a splash. The
 * last shows poles, smoke at Tidus, then an "absorb" effect that follows a bone of the monster, and two swim
 * splashes. No battle command uses it. */
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "particle_frame.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

extern u8 g_particle_heap_mgr[];
extern int g_s0_tt_scene[];
extern int g_s1_tt_scene[];
extern int g_s2_tt_scene[];
extern int g_s3_tt_scene[];

extern char g_msg_s0_time[];
extern char g_msg_s1_time[];
extern char g_msg_s2_time[];
extern char g_msg_s3_time[];
extern char g_msg_effect_terminate[];

int effect_debug_log(char *, ...);
int effect_debug_screen_print(char *, ...);
void effect_debug_screen_locate(int, int);
int timed_effect_ring_update(void *);
int timed_effect_ring_end_quiet(void *);

int geosgano_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    g_anim_particle_packet_ptr = g_anim_particle_packet_buf;
    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_screen_locate(0x20, 0x1A);
        effect_debug_screen_print(g_msg_s0_time, g_s0_tt_scene[0]);
        timed_effect_ring_update(g_s0_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        effect_debug_screen_locate(0x20, 0x1B);
        effect_debug_screen_print(g_msg_s1_time, g_s1_tt_scene[0]);
        timed_effect_ring_update(g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(3) != 0) {
        effect_debug_screen_locate(0x20, 0x1C);
        effect_debug_screen_print(g_msg_s2_time, g_s2_tt_scene[0]);
        timed_effect_ring_update(g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(4) != 0) {
        effect_debug_screen_locate(0x20, 0x1D);
        effect_debug_screen_print(g_msg_s3_time, g_s3_tt_scene[0]);
        timed_effect_ring_update(g_s3_tt_scene);
    }
    if (AtelGetEffectFlag(5) != 0) {
        timed_effect_ring_end_quiet(g_s0_tt_scene);
        timed_effect_ring_end_quiet(g_s1_tt_scene);
        timed_effect_ring_end_quiet(g_s2_tt_scene);
        timed_effect_ring_end_quiet(g_s3_tt_scene);
        effect_debug_log(g_msg_effect_terminate, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
