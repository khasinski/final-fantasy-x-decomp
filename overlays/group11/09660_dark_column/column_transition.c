/* Effect 09660: one particle effect at a fixed place of an event scene; the log strings call it s1_trans. It is a
 * timed list with a single entry that starts at frame 0 and draws particle part 0 until it ends; then the effect ends
 * too. The list runs only while the event script has effect flag 1 set. The init looks for Lulu in the scene, but
 * only to report when she is missing. */
/* Overlay 09660: a dome and a column of light, one particle part that the list of timed effects starts, runs and closes. */
#include "ffx/oef2.h"
#include "shared/task/timed/timed_effect.h"
#include "shared/particle/looping_particle.h"

#include "shared/math/vector_normalization.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern Oef2Hdr *g_effect_oef2;
extern char g_msg_s1_trans_init[];
extern void *g_lulu_chr;
extern char g_msg_pc_lulu[];
void *AtelGetCharHandleFromBindPC2(int);
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_s1_trans_close[];
extern char g_msg_op_effect_init[];
extern char g_msg_s0_time[];
extern char g_msg_effect_terminate_time[];

extern void *g_pppPacketPtr;

#define PARTICLE_HEAP_SIZE 0x80000   /* the packets follow behind it */

int effect_debug_log(char *fmt, ...);
void effect_debug_error(char *fmt, ...);
int effect_debug_screen_print(char *fmt, ...);
void effect_debug_screen_locate(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int dome_column_trans_init(Slot80 *slot)
{
    effect_debug_log(g_msg_s1_trans_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    particle_pose_set(slot, 0.0f, 1e-06f, 9.799854f, 0.0113f);
}

int dome_column_trans_update(Slot80 *slot)
{
    return RunPart(slot);
}

int dome_column_trans_close(Slot80 *slot)
{
    effect_debug_log(g_msg_s1_trans_close, g_effect_frame);
    return FreePart(slot);
}

int dome_column_effect_init(int id)
{
    u8 *base;
    HeapCfg *config;

    effect_debug_log(g_msg_op_effect_init);
    base = g_work_mem;
    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + PARTICLE_HEAP_SIZE;
    g_effect_id = id;
    g_effect_oef2 = (Oef2Hdr *)g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, PARTICLE_HEAP_SIZE);
    config = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, config);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 1);
    g_lulu_chr = AtelGetCharHandleFromBindPC2(5);
    if (g_lulu_chr == 0) {
        effect_debug_error(g_msg_pc_lulu);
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

int dome_column_effect_update(void)
{
    int running = 1;

    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_screen_locate(32, 26);
        effect_debug_screen_print(g_msg_s0_time, g_tt_scene.frame);
        running = timed_effect_ring_update(&g_tt_scene);
    }
    if (running == 0) {
        timed_effect_ring_end(&g_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}

int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}

#include "shared/math/vector_and_view_matrix.inc.c"

void func_01B01070(void)
{
}

void func_01B01078(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

void func_01B01088(void)
{
}

#include "shared/task/timed/timed_effect_ring_debug.inc.c"
