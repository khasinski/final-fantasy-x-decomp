/* Effect 09702: plays one particle effect at a fixed place in the scene. The debug texts of the original call it
 * "genko". Atel effect flag 0 runs it and flag 1 ends it. No battle command uses this effect. */
/* Overlay 09702: scene; byte-exact C. */
#include "ffx/oef2.h"
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/looping_particle.h"

#include "shared/battle/resident_api.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern Oef2Hdr *g_effect_oef2;
extern char g_msg_s1_genko_init[];
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_s1_genko_close[];
extern char g_msg_op_effect_init[];
extern char g_msg_effect_terminate_time[];

extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int sin_pyrefly_init(Slot80 *slot)
{
    effect_debug_log(g_msg_s1_genko_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    SetPartPosition(slot, 0.0f, -2.0f, -30.59998893737793f);
    SetPartAngles(slot, 0, 0, 0);
    SetPartScale(slot, 0.208064004778862f);
    return 1;
}

int sin_pyrefly_update(Slot80 *slot)
{
    return RunPart(slot);
}

int sin_pyrefly_close(Slot80 *slot)
{
    effect_debug_log(g_msg_s1_genko_close, g_effect_frame);
    return FreePart(slot);
}

#define SHARED_INIT_MESSAGE g_msg_op_effect_init
#include "shared/task/timed/timed_effect_single_ring_init.inc.c"
#undef SHARED_INIT_MESSAGE

int effect_release_stub(void)
{
    return 1;
}

int effect_callback08_stub(void)
{
    return 1;
}

#include "shared/task/timed/timed_effect_ready_poll.inc.c"

#define SHARED_FN sins0300_pyreflies_update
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

void mtx_normalize_3x3(float *m)
{
    sceVu0Normalize(m, m);
    sceVu0Normalize(m + 4, m + 4);
    sceVu0Normalize(m + 8, m + 8);
}

void chr_get_elem_mtx_normalized(void *chr, int bone, float *m)
{
    Ch_ElemGetMatrix(chr, bone, m);
    mtx_normalize_3x3(m);
}
