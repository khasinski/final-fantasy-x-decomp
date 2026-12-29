/* Effect 09540 (the port of Kilika): sets up and updates an event effect that no battle command uses. Three timelines run together at
 * fixed places: 23 puffs of smoke (smk_vib in the log texts), one large and eight falling clouds of smoke, and last
 * five splashes and two water ripples. The event script starts them with effect flag 0 and ends them with flag 1. The
 * callbacks of the parts are in the other files of this directory. */
#include "shared/particle/particle_config.h"
#include "shared/particle/particle_resource_bindings.h"
#include "shared/task/timed/timed_effect.h"

#include "shared/battle/resident_api.h"
#include "shared/battle/resident_globals.h"
extern void *g_pppPacketPtr;

extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern T6_PrOps g_particle_prop_ops[];
extern TtEnt g_s3_effect_timeline[];
extern TtEnt g_s2_effect_timeline[];
extern TtEnt g_s1_effect_timeline[];
extern struct Chr *g_tidus_chr;
extern int g_effect_frame;
extern TtRing g_s1_tt_scene;
extern TtRing g_s2_tt_scene;
extern TtRing g_s3_tt_scene;
extern char g_msg_op_effect_init[];
extern char g_msg_smk_vib_hd[];
extern char g_msg_s1_time[];
extern char g_msg_s2_time[];
extern char g_msg_s3_time[];
extern char g_msg_effect_terminate_time[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

int effect_debug_log(char *, ...);
void effect_debug_error(char *, ...);
void effect_debug_screen_print(char *, ...);
void effect_debug_screen_locate(int, int);
void timed_effect_ring_init(TtRing *, TtEnt *, int);
int timed_effect_ring_update(TtRing *);
int timed_effect_ring_end_quiet(TtRing *);
struct Chr *AtelGetCharHandleFromBindPC2(int id);

int kilika_port_effect_init(int effect_id)
{
    HeapCfg *cfg;
    u8 *mem;

    effect_debug_log(g_msg_op_effect_init);
    mem = g_work_mem;
    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x80000;
    g_effect_oef2 = g_effect_oef2_data;
    g_effect_id = effect_id;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(&g_s1_tt_scene, g_s1_effect_timeline, 23);
    timed_effect_ring_init(&g_s2_tt_scene, g_s2_effect_timeline, 9);
    timed_effect_ring_init(&g_s3_tt_scene, g_s3_effect_timeline, 7);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_smk_vib_hd);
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

int timed_effect_ready_poll_ungated(void)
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

int kilika_port_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(32, 26);
        effect_debug_screen_print(g_msg_s1_time, g_s1_tt_scene.frame);
        effect_debug_screen_locate(32, 27);
        effect_debug_screen_print(g_msg_s2_time, g_s2_tt_scene.frame);
        effect_debug_screen_locate(32, 28);
        effect_debug_screen_print(g_msg_s3_time, g_s3_tt_scene.frame);
        timed_effect_ring_update(&g_s1_tt_scene);
        timed_effect_ring_update(&g_s2_tt_scene);
        timed_effect_ring_update(&g_s3_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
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

int effect_callback3c_stub(void)
{
    return 1;
}

int effect_optional_callbacks_stub(void)
{
    return 1;
}
