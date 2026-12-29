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

#include "shared/task/timed/timed_effect_ready_poll.inc.c"

#define SHARED_FN timed_effect_flag_update
#include "shared/task/timed/atel_ring_flags.inc.c"
#undef SHARED_FN

int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}
