#include "p8_particle_setup.h"
/* Battle-effect overlay 09584: 0x01B01AD8..0x01B01F38 */
#include "particle_runtime.h"
#include "ffx/op_timed.h"

#include "ovl_resident.h"
extern void *g_pppPacketPtr;

extern T6_PrOps g_particle_prop_ops[];
extern int g_before_ot_cb_registered;
extern u8 g_dark_effect_timeline[];
extern u8 g_charge_effect_timeline[];
extern u8 g_swarm_fadeout_seymour_effect_timeline[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern int g_before_ot_hook_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern void *g_scene_chrs[9];
extern u8 g_dark_tt_scene[];
extern u8 g_charge_tt_scene[];
extern u8 g_swarm_fadeout_seymour_tt_scene[];
extern char g_msg_op_effect_init[];
extern char g_msg_pc_kimahri[];
extern char g_msg_monster3[];
extern char g_msg_monster4[];
extern char g_msg_monster5[];
extern char g_msg_monster6[];
extern char g_msg_monster7[];
extern char g_msg_monster8[];
extern char g_msg_pc_seymour[];
extern char g_msg_monster2[];
extern char g_msg_effect_terminate_time[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

void seymour_pyrefly_before_ot_cb(void *arg0, void *arg1);
int effect_debug_log(char *, ...);
void effect_debug_error(char *, ...);
void timed_effect_ring_init(void *, void *, int);
int timed_effect_ring_update(void *);
int timed_effect_ring_end(void *);
struct Chr;
struct Chr *AtelGetCharHandleFromBindPC2(int id);
int seymour_pyrefly_effect_init(int effectId)
{
    u8 *mem;

    effect_debug_log(g_msg_op_effect_init);
    mem = g_work_mem;
    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x80000;
    g_effect_oef2 = g_effect_oef2_data;
    g_effect_id = effectId;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(g_dark_tt_scene, g_dark_effect_timeline, 2);
    timed_effect_ring_init(g_charge_tt_scene, g_charge_effect_timeline, 1);
    timed_effect_ring_init(g_swarm_fadeout_seymour_tt_scene, g_swarm_fadeout_seymour_effect_timeline, 10);
    g_scene_chrs[0] = AtelGetCharHandleFromBindPC2(3);
    if (g_scene_chrs[0] == 0) effect_debug_error(g_msg_pc_kimahri);
    g_scene_chrs[1] = AtelGetCharHandleFromBindPC2(0x16);
    if (g_scene_chrs[1] == 0) effect_debug_error(g_msg_monster3);
    g_scene_chrs[2] = AtelGetCharHandleFromBindPC2(0x17);
    if (g_scene_chrs[2] == 0) effect_debug_error(g_msg_monster4);
    g_scene_chrs[3] = AtelGetCharHandleFromBindPC2(0x18);
    if (g_scene_chrs[3] == 0) effect_debug_error(g_msg_monster5);
    g_scene_chrs[4] = AtelGetCharHandleFromBindPC2(0x19);
    if (g_scene_chrs[4] == 0) effect_debug_error(g_msg_monster6);
    g_scene_chrs[5] = AtelGetCharHandleFromBindPC2(0x1A);
    if (g_scene_chrs[5] == 0) effect_debug_error(g_msg_monster7);
    g_scene_chrs[6] = AtelGetCharHandleFromBindPC2(0x1B);
    if (g_scene_chrs[6] == 0) effect_debug_error(g_msg_monster8);
    g_scene_chrs[7] = AtelGetCharHandleFromBindPC2(7);
    if (g_scene_chrs[7] == 0) effect_debug_error(g_msg_pc_seymour);
    g_scene_chrs[8] = AtelGetCharHandleFromBindPC2(0x15);
    if (g_scene_chrs[8] == 0) effect_debug_error(g_msg_monster2);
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
#include "shared/func_01B01A08_09089.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int seymour_pyrefly_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(3) != 0) {
        if (g_before_ot_cb_registered == 0) {
            g_before_ot_hook_id = op_func_before_ot_set(seymour_pyrefly_before_ot_cb, 0, 0, 0);
            g_before_ot_cb_registered++;
        }
    }
    if (AtelGetEffectFlag(3) != 0) {
        timed_effect_ring_update(g_charge_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_update(g_swarm_fadeout_seymour_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        op_func_before_ot_free(g_before_ot_hook_id);
        timed_effect_ring_end(g_dark_tt_scene);
        timed_effect_ring_end(g_charge_tt_scene);
        timed_effect_ring_end(g_swarm_fadeout_seymour_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
