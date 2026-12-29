/* Effect 09533: the per-frame update of an event effect that no battle command uses. The event script starts its five
 * scenes with effect flags 0 to 4: splashes at Tidus and at three fixed places, a trail of bubbles and smoke behind a
 * moving monster model, hits on two monster models, dolphin effects that follow two others, and an effect of Sin.
 * Flag 5 ends all of them. */
#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "shared/task/timed/timed_effect.h"
#include "particle_resources.h"

extern s32 g_motion_ready;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern s32 g_effect_id;
extern HeapMgr g_particle_heap_mgr;
extern s32 g_effect_frame;
extern TtRing g_s0_tt_scene;
extern TtRing g_s1_tt_scene;
extern TtRing g_s2_tt_scene;
extern TtRing g_s3_tt_scene;
extern TtRing g_s4_tt_scene;
extern char g_msg_s0_time[];
extern char g_msg_s1_time[];
extern char g_msg_s2_time[];
extern char g_msg_s3_time[];
extern char g_msg_s4_time[];
extern char g_msg_effect_terminate_time[];

extern HeapMgr *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern int effect_debug_screen_print(char *, ...);
extern void effect_debug_screen_locate(s32, s32);
extern int timed_effect_ring_update(TtRing *);
extern int timed_effect_ring_end_quiet(TtRing *);

int ss_liki_effect_update(void)
{
    s32 i;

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
        effect_debug_screen_print(g_msg_s0_time, g_s0_tt_scene.frame);
        timed_effect_ring_update(&g_s0_tt_scene);
    }

    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_screen_locate(0x20, 0x1B);
        effect_debug_screen_print(g_msg_s1_time, g_s1_tt_scene.frame);
        if (g_s1_tt_scene.frame == 0) {
            for (i = 0; i < 10; i++) {
                Ch_ElemGetPos(g_monster4_chr, 0, 0, (struct Vec4 *)g_monster4_pos_history[i]);
            }
        }
        if (g_s1_tt_scene.frame < 0xAA) {
            s32 j;
            for (j = 8; j >= 0; j--) {
                g_monster4_pos_history[j + 1][0] = g_monster4_pos_history[j][0];
                g_monster4_pos_history[j + 1][1] = g_monster4_pos_history[j][1];
                g_monster4_pos_history[j + 1][2] = g_monster4_pos_history[j][2];
            }
            Ch_ElemGetPos(g_monster4_chr, 0, 0, (struct Vec4 *)g_monster4_pos_history[0]);
            timed_effect_ring_update(&g_s1_tt_scene);
        }
    }

    if (AtelGetEffectFlag(2) != 0) {
        effect_debug_screen_locate(0x20, 0x1C);
        effect_debug_screen_print(g_msg_s2_time, g_s2_tt_scene.frame);
        timed_effect_ring_update(&g_s2_tt_scene);
    }

    if (AtelGetEffectFlag(3) != 0) {
        effect_debug_screen_locate(0x20, 0x1D);
        effect_debug_screen_print(g_msg_s3_time, g_s3_tt_scene.frame);
        timed_effect_ring_update(&g_s3_tt_scene);
    }

    if (AtelGetEffectFlag(4) != 0) {
        effect_debug_screen_locate(0x20, 0x1E);
        effect_debug_screen_print(g_msg_s4_time, g_s4_tt_scene.frame);
        timed_effect_ring_update(&g_s4_tt_scene);
    }

    if (AtelGetEffectFlag(5) != 0) {
        timed_effect_ring_end_quiet(&g_s0_tt_scene);
        timed_effect_ring_end_quiet(&g_s1_tt_scene);
        timed_effect_ring_end_quiet(&g_s2_tt_scene);
        timed_effect_ring_end_quiet(&g_s3_tt_scene);
        timed_effect_ring_end_quiet(&g_s4_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    } else {
        g_effect_frame++;
    }

    return 1;
}
