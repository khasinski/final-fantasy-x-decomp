/* Effect 09571: one particle effect that follows a node of Tidus in an event; the log strings call it s1_elec. No
 * battle command uses it. The event script drives it: while effect flag 0 is set its timeline runs and starts the
 * particle at frame 62, flag 1 ends the effect. The start function is in sphere_start.c. */
#include "shared/particle/particle_step.h"
#include "shared/particle/particle_config.h"
/* EE Battle-Effect Overlay: group 0x11, file 09571
 * .text: 0x01B007E0..0x01B00D60 (12 functions: tt_scene main + ppp part + delay loop).
 */
#include "shared/particle/particle_resource_bindings.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
#include "shared/task/timed/timed_effect.h"
extern void *g_pppPacketPtr;

extern T6_PrOps g_particle_prop_ops[];
extern TtEnt g_effect_timeline[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern int g_effect_frame;
extern void *g_effect_oef2;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_elec_part;
extern void *g_tidus_chr;
extern TtRing g_tt_scene;
extern char g_msg_s1_elec_close[];
extern char g_msg_op_effect_init[];
extern char g_msg_pc_tidus[];
extern char g_msg_effect_terminate[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

extern int effect_debug_log(char *, ...);
extern void effect_debug_error(char *, ...);
extern void timed_effect_ring_init(TtRing *, TtEnt *, int);
extern int timed_effect_ring_update(TtRing *);
extern int timed_effect_ring_end_quiet(TtRing *);

struct Chr;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);
extern void *AtelGetCharHandleFromBindPC2(int);

void celestial_sphere_busy_wait(void)
{
    int i;
    /* Five separate busy waits. EE GCC emits the loop delay slots. */
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
    i = 100000;
    do { i--; } while (i != 0);
}

int celestial_sphere_part0_update(void)
{
    float pos[4];

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    Ch_ElemGetPos(g_tidus_chr, 0x2B, 0, (struct Vec4 *)pos);
    g_elec_part.pose.position.x = pos[0];
    g_elec_part.pose.position.y = pos[1];
    g_elec_part.pose.position.z = pos[2];
    pppSetMatrix(&g_elec_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(&g_elec_part, PARTICLE_STEP_CALLBACKS) == 0;
}

int celestial_sphere_part0_end(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_elec_part);
    effect_debug_log(g_msg_s1_elec_close, g_effect_frame);
    return 1;
}

int effect_unused_stub_return_1(void)
{
    return 1;
}

int celestial_sphere_init(int id)
{
    HeapCfg *config;

    effect_debug_log(g_msg_op_effect_init);
    g_effect_id = id;
    g_particle_heap_buf = g_work_mem;
    g_ppp_packet_buf = g_particle_heap_buf + 0x100000;
    g_effect_oef2 = g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x3E8, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x100000);
    config = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, config);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 1);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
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

int celestial_sphere_update(void)
{
    if (Sg_GetCurExecFrames() == 0 || g_motion_ready == 0) {
        return 0;
    }
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&g_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end_quiet(&g_tt_scene);
        effect_debug_log(g_msg_effect_terminate);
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
