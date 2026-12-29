/* 09549: start of a blitzball match. One step of the effect; flag 2 ends it and loads the old textures again. */
#include "common.h"
#include "shared/task/timed/timed_effect.h"

#include "shared/battle/resident_api.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern void *g_anim_particle_packet_ptr;
extern int g_effect_id;
extern void *g_effect_oef2;
extern int g_effect_frame;
extern TtRing g_s1_tt_scene;
extern TtRing g_s2_tt_scene;
extern char g_msg_texture_restore[];
extern char g_msg_effect_terminate_time[];
extern u8 g_restore_tex_oef2_data;

extern void *g_pppPacketPtr;

extern int effect_debug_log(char *, ...);
extern int timed_effect_ring_update(TtRing *);
extern int timed_effect_ring_end(TtRing *);
extern void op_oef2_tex_clut_cue_trans(int);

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

int blitzoff_effect_update(void)
{
    if (Sg_GetCurExecFrames() == 0 || g_motion_ready == 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_buf;
    g_anim_particle_packet_ptr = g_anim_particle_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_update(&g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_end(&g_s1_tt_scene);
        timed_effect_ring_end(&g_s2_tt_scene);
        effect_debug_log(g_msg_texture_restore, g_effect_frame);
        g_effect_oef2 = &g_restore_tex_oef2_data;
        op_oef2_set2(g_effect_oef2);
        op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
        op_oef2_tex_clut_cue_trans(0x2000);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
