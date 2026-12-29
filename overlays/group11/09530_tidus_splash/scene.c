/* Effect 09530: an event effect of bubbles and splashes at Tidus that no battle command uses. Effect flag 1 shows
 * bubbles that follow one of his bones for 32 frames. Flag 2 plays a small splash and 28 frames later a second one,
 * each at the place where he is when it starts, and flag 3 ends the effect. The flags are set by the event script. */
#include "shared/particle/particle_step.h"
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/environment/splash_part.h"
extern void *g_pppPacketPtr;

extern T6_PrOps g_particle_prop_ops[];
extern u8 g_s1_effect_timeline[];
extern u8 g_s2_effect_timeline[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern void *g_anim_particle_packet_ptr;
extern int g_effect_id;
extern void *g_effect_oef2;
extern Slot80 g_bubble_part;
extern Slot80 g_smallsplash_part;
extern Slot80 g_splash_part;
extern struct Chr *g_tidus_chr;
extern int g_effect_frame;
extern u8 g_s1_tt_scene[];
extern u8 g_s2_tt_scene[];
extern float g_bubble_pos[4];
extern float g_smallsplash_base_pos[4];
extern float g_splash_base_pos[4];
extern char g_msg_s1_bubble_init[];
extern char g_msg_s1_bubble_close[];
extern char g_msg_s2_smallsplash_init[];
extern char g_msg_s2_smallsplash_close[];
extern char g_msg_s2_splash_init[];
extern char g_msg_s2_splash_close[];
extern char g_msg_op_effect_init[];
extern char g_msg_pc_tidus[];
extern char g_msg_effect_terminate_time[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

int effect_debug_log(char *, ...);
void effect_debug_error(char *, ...);
void timed_effect_ring_init(void *, void *, int);
void timed_effect_ring_update(void *);
int timed_effect_ring_end_quiet(void *);
struct Chr;
void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
struct Chr *AtelGetCharHandleFromBindPC(int id);
int effect_unused_stub_return_1(void)
{
    return 1;
}

#define SHARED_FN oasis_splash_part0_start
#include "shared/battle/environment/splash_bubble_init.inc.c"
#undef SHARED_FN

#define SPLASH_BUBBLE_UPDATE oasis_splash_part0_update
#include "shared/battle/environment/splash_bubble_update.inc.c"
#undef SPLASH_BUBBLE_UPDATE

int oasis_splash_part0_end(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_bubble_part);
    effect_debug_log(g_msg_s1_bubble_close, g_effect_frame);
    return 1;
}

int oasis_splash_part1_start(void)
{
    effect_debug_log(g_msg_s2_smallsplash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    start_splash_part(&g_smallsplash_part, 1, 0.03125f);
    Ch_OptposGet(g_tidus_chr, 6, g_smallsplash_base_pos);
    return 1;
}

int oasis_splash_part1_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_smallsplash_part.pose.position.x = g_smallsplash_base_pos[0];
    g_smallsplash_part.pose.position.y = g_smallsplash_base_pos[1] - 0.5f + 0.2f;
    g_smallsplash_part.pose.position.z = g_smallsplash_base_pos[2] + 1.0f;
    RunPart(&g_smallsplash_part);
    return 1;
}

int oasis_splash_part1_end(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_smallsplash_part);
    effect_debug_log(g_msg_s2_smallsplash_close);
    return 0;
}

int oasis_splash_part2_start(void)
{
    effect_debug_log(g_msg_s2_splash_init);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    start_splash_part(&g_splash_part, 2, 0.0234375f);
    Ch_OptposGet(g_tidus_chr, 6, g_splash_base_pos);
    return 1;
}

int oasis_splash_part2_update(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_splash_part.pose.position.x = g_splash_base_pos[0];
    g_splash_part.pose.position.y = g_splash_base_pos[1] - 0.2f - 0.1f;
    g_splash_part.pose.position.z = g_splash_base_pos[2] + 1.0f;
    RunPart(&g_splash_part);
    return 1;
}

int oasis_splash_part2_end(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_splash_part);
    effect_debug_log(g_msg_s2_splash_close);
    return 0;
}

int oasis_splash_init(int effect_id)
{
    u8 *mem = g_work_mem;

    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x80000;
    g_anim_particle_packet_buf = (u8 *)g_ppp_packet_buf + 0x80000;
    effect_debug_log(g_msg_op_effect_init);
    g_effect_id = effect_id;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(g_s1_tt_scene, g_s1_effect_timeline, 1);
    timed_effect_ring_init(g_s2_tt_scene, g_s2_effect_timeline, 2);
    g_tidus_chr = AtelGetCharHandleFromBindPC(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_pc_tidus);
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

int oasis_splash_ready_check(void)
{
    if (g_cue_done == 0) {
        if (op_et_cue_busy_check(0x2000) != 0) {
            return 1;
        }
        g_cue_done++;
    }
    if (g_ready_sent == 0) {
        g_ready_sent = 1;
        MsEffectReady(g_effect_id, 0);
    }
    if (g_motion_ready == 0) {
        if (MsEffectMotionLevel(g_effect_id) > 0) {
            return ++g_motion_ready;
        }
        return 1;
    }
    return g_motion_ready;
}

void oasis_splash_busy_wait(void)
{
    int i;

    /* Five separate busy waits. EE GCC emits the loop delay slots. */
    i = 1000000;
    do { i--; } while (i != 0);
    i = 1000000;
    do { i--; } while (i != 0);
    i = 1000000;
    do { i--; } while (i != 0);
    i = 1000000;
    do { i--; } while (i != 0);
    i = 1000000;
    do { i--; } while (i != 0);
}

int oasis_splash_update(void)
{
    int pad[4]; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them; the same in 09581 */
    if (Sg_GetCurExecFrames() == 0 || g_motion_ready == 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_buf;
    g_anim_particle_packet_ptr = g_anim_particle_packet_buf;
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_update(g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_end_quiet(g_s1_tt_scene);
        timed_effect_ring_end_quiet(g_s2_tt_scene);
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
