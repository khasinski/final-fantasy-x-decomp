/* Effect 09336: one particle at a fixed place of the map, not tied to a character; its log texts call it s1_elec. No
 * battle command uses it, the event script controls it with two flags: while flag 0 is set the timeline runs, which
 * starts the particle at frame 200 and restarts it whenever it is over, and flag 1 closes the timeline and ends the
 * effect. */
#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09336
 * Load base: 0x01B00000, .text: 0x01B007D8..0x01B01154
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_vec_helpers.h"
#include "ovl_resident.h"
extern int D_01B005D0;
extern int D_01B005D4;
extern int g_motion_ready;
extern u8 *g_particle_heap_buf;
extern u8 *g_ppp_packet_buf;
extern int g_effect_id;
extern Oef2Hdr *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_elec_part;
extern float g_map_obj_pos[4];
extern char g_msg_elec_init[];
void *AtelGetEffectParam(int idx);
void yiGetMatrixDObj(void *, void *);
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_elec_close[];
extern char g_msg_effect_init[];
extern char g_msg_s1_time[];
extern char g_msg_effect_terminate[];
extern char D_01B011C0[];
extern char D_01B011D0[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
int effect_debug_screen_print(char *fmt, ...);
void effect_debug_screen_locate(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int cage_part0_start(void)
{
    float matrix[16];
    Slot80 *p;
    float one = 1.0f;
    int flag = 1;
    effect_debug_log(g_msg_elec_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    p = &g_elec_part;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = 0; p->pose.position.y = 0; p->pose.position.z = 0; p->pose.position.w = one;
    p->pose.angles[0] = 0; p->pose.angles[1] = 0; p->pose.angles[2] = 0; p->pose.angles[3] = flag;
    p->pose.scale[0] = 0.25f; p->pose.scale[1] = 0.25f; p->pose.scale[2] = 0.25f; p->pose.scale[3] = one;
    yiGetMatrixDObj(AtelGetEffectParam(0), matrix);
    sceVu0CopyVector(g_map_obj_pos, matrix + 12);
    g_map_obj_pos[1] += 20.0f;
    p->pose.position.x = 840.8070068359375f; p->pose.position.y = -330.510986328125f; p->pose.position.z = 2760.027099609375f; p->pose.position.w = one;
    p->pose.angles[0] = 0; p->pose.angles[1] = 0; p->pose.angles[2] = 0; p->pose.angles[3] = flag;
    p->pose.scale[0] = 0.2619990110397339f; p->pose.scale[1] = 0.2619990110397339f; p->pose.scale[2] = 0.2619990110397339f; p->pose.scale[3] = one;
    return 1;
}

int cage_part0_update(void)
{
    float matrix[16];
    pppSetMatrix(&g_elec_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(&g_elec_part, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(&g_elec_part);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(&g_elec_part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    }
    return 1;
}

int cage_part0_end(void)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_elec_part);
    effect_debug_log(g_msg_elec_close, g_effect_frame);
    return 1;
}

int effect_unused_stub_return_1(void) { return 1; }

int cage_init(int a)
{
    u8 *base;
    HeapCfg *c;

    effect_debug_log(g_msg_effect_init);
    g_effect_id = a;
    base = g_work_mem;
    g_particle_heap_buf = base;
    g_ppp_packet_buf = base + 0x80000;
    g_effect_oef2 = (Oef2Hdr *)g_effect_oef2_data;
    op_oef2_set2(g_effect_oef2);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = op_oef2_a_get(g_effect_oef2, OEF2_TABLE_PARTICLES, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    c = g_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, c);
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 1);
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
#define SHARED_S1 D_01B005D0
#define SHARED_S2 D_01B005D4
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int cage_update(void)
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
        effect_debug_screen_print(g_msg_s1_time, g_tt_scene.frame);
        timed_effect_ring_update(&g_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_log(g_msg_effect_terminate);
        timed_effect_ring_end_quiet(&g_tt_scene);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame = g_effect_frame + 1;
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

float vec3_normalize_len(float *v)
{
    OVL_VEC3_NORMALIZE_LEN_BODY(v);
}

int effect_debug_log(char *fmt, ...)
{
    return 0;
}

void effect_debug_error(char *fmt, ...)
{
}

int effect_debug_screen_print(char *fmt, ...)
{
    return 0;
}

void func_01B00E78(void)
{
}

void func_01B00E80(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 effect_debug_log
#define SHARED_S2 D_01B011C0
#define SHARED_S3 effect_debug_error
#include "shared/func_01B02158_09089.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

int timed_effect_ring_update(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN timed_effect_ring_end_quiet
#define SHARED_S1 effect_debug_error
#define SHARED_S2 D_01B011D0
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
