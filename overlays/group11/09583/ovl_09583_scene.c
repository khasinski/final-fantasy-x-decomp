/* EE Battle-Effect Overlay: group 0x11, file 09337
 * Load base: 0x01B00000, .text: 0x01B00618..0x01B00EB4
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern TtRing g_s1_tt_scene;
extern TtEnt g_s1_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_op_effect_init[];

extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

extern TtRing g_s2_tt_scene;
extern TtEnt g_s2_effect_timeline[];

int evrae_pyreflies_init(int a)
{
    u8 *base;
    HeapCfg *c;

    effect_debug_log(g_msg_op_effect_init);
    base = g_work_mem;
    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x80000;
    g_effect_id = a;
    g_effect_oef2 = (Oef2Hdr *)g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    c = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, c);
    timed_effect_ring_init(&g_s1_tt_scene, g_s1_effect_timeline, 2);
    timed_effect_ring_init(&g_s2_tt_scene, g_s2_effect_timeline, 1);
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
#include "shared/func_01B010A0_09299.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

extern int g_effect_frame;
extern char g_msg_time[];
extern char g_msg_effect_terminate_time[];
int effect_debug_screen_print(char *fmt, ...);
void effect_debug_screen_locate(int, int);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int evrae_pyreflies_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(0x20, 0x1A);
        effect_debug_screen_locate(0x20, 0);
        effect_debug_screen_print(g_msg_time, g_s1_tt_scene.frame);
        timed_effect_ring_update(&g_s1_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_screen_locate(0x20, 1);
        effect_debug_screen_print(g_msg_time, g_s2_tt_scene.frame);
        timed_effect_ring_update(&g_s2_tt_scene);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_end_quiet(&g_s1_tt_scene);
        timed_effect_ring_end_quiet(&g_s2_tt_scene);
        effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
