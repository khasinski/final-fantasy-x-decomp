#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef struct {
    int frame;
    u8 pad04[0x10C];
} TtRing_09419;

extern int g_ppp_packet_buf;
extern int g_anim_particle_packet_buf;
extern u8 g_particle_heap_mgr;
extern TtRing_09419 g_s0_tt_scene;
extern TtRing_09419 g_s1_tt_scene;
extern TtRing_09419 g_s2_tt_scene;
extern TtRing_09419 g_s3_tt_scene;
extern char g_msg_time0[];
extern char g_msg_time1[];
extern char g_msg_time2[];
extern char g_msg_time3[];
extern char g_msg_effect_terminate_time[];

extern void *g_PppCurrentHeapMgr;
extern int g_pppPacketPtr;

extern int effect_debug_log(char *, ...);
extern void effect_debug_screen_print(char *, ...);
extern void effect_debug_screen_locate(int, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);

int geosgano_escape_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    g_anim_particle_packet_ptr = g_anim_particle_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(0x20, 0x1A);
        effect_debug_screen_print(g_msg_time0, g_s0_tt_scene.frame);
        timed_effect_ring_update(&g_s0_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_screen_locate(0x20, 0x1B);
        effect_debug_screen_print(g_msg_time1, g_s1_tt_scene.frame);
        timed_effect_ring_update(&g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        effect_debug_screen_locate(0x20, 0x1C);
        effect_debug_screen_print(g_msg_time2, g_s2_tt_scene.frame);
        timed_effect_ring_update(&g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(3) != 0) {
        effect_debug_screen_locate(0x20, 0x1D);
        effect_debug_screen_print(g_msg_time3, g_s3_tt_scene.frame);
        timed_effect_ring_update(&g_s3_tt_scene);
    }
    if (AtelGetEffectFlag(4) != 0) {
        timed_effect_ring_end_quiet(&g_s0_tt_scene);
        timed_effect_ring_end_quiet(&g_s1_tt_scene);
        timed_effect_ring_end_quiet(&g_s2_tt_scene);
        timed_effect_ring_end_quiet(&g_s3_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
