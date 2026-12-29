/* Effect 09299: Particle effect of an event with a monster, driven by the effect flags of the event script. While
 * flag 0 is set, a timeline runs: from frame 35 the part "s1_blur" follows node 0x20 of the monster, from frame 290
 * the part "s1_genko" plays at a fixed point, which flag 2 changes. Flag 1 ends the effect. The parts themselves are
 * in pyreflies_and_blur.c. */
#include "ffx/oef2.h"
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/particle_scene_setup.h"
#include "shared/battle/effect_api.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern void *g_monster4_chr;
extern char g_msg_monster4[];
void *AtelGetCharHandleFromBindPC2(int);
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern char g_msg_op_effect_init[];
extern char g_msg_effect_terminate_time[];

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern void *g_pppPacketPtr;

void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_end(TtRing *r);

int event_death_effect_init(int a)
{
    effect_debug_log(g_msg_op_effect_init);
    SetupSceneParticles(a);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 2);
    g_monster4_chr = AtelGetCharHandleFromBindPC2(23);
    if (g_monster4_chr == 0) {
        effect_debug_error(g_msg_monster4);
    }
    return 1;
}

int effect_release_stub(void)
{
    return 1;
}

int effect_callback08_stub(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 g_cue_done
#define SHARED_S2 g_ready_sent
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/task/timed/timed_effect_ready_poll.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_flag_update
#define SHARED_S1 g_motion_ready
#define SHARED_S2 g_particle_heap_mgr
#define SHARED_S3 g_ppp_packet_buf
#define SHARED_S4 timed_effect_ring_update
#define SHARED_S5 g_tt_scene
#define SHARED_S6 timed_effect_ring_end
#define SHARED_S7 effect_debug_log
#define SHARED_S8 g_msg_effect_terminate_time
#define SHARED_S9 g_effect_frame
#define SHARED_S10 g_effect_id
#include "shared/task/timed/atel_ring_flags.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10

int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}
