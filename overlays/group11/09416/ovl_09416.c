#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09416
 * Load base: 0x01B00000, .text: 0x01B00700..0x01B0114C
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_vec_helpers.h"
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
extern void *g_wakka_chr;
extern void *g_tidus_chr;
extern char g_msg_hamon_close[];
extern char g_msg_pc_tidus[];
struct Chr;
void Ch_OptposGetBase(struct Chr *chr, void *dst);
extern char g_msg_pc_wakka[];
void *AtelGetCharHandleFromBindPC2(int);
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_splash_close[];
extern char g_msg_effect_init[];
extern char g_msg_time[];
extern char g_msg_effect_terminate_time[];
extern char g_msg_tt_scene_init[];
extern char g_msg_tt_scene_close[];

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
void effect_debug_error(char *fmt, ...);
int effect_debug_screen_print(char *fmt, ...);
void effect_debug_screen_locate(int a, int b);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);

int effect_unused_stub_return_1(void)
{
    return 1;
}

int besaid_wakka_ripple_init(Slot80 *p)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    Ch_OptposGetBase(g_tidus_chr, &p->pose.position.x);
    p->pose.position.y -= 0.1f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.075f;
    p->pose.scale[1] = 0.075f;
    p->pose.scale[2] = 0.075f;
    p->pose.scale[3] = 1.0f;
}

int besaid_wakka_ripple_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int besaid_wakka_ripple_close(Slot80 *p)
{
    effect_debug_log(g_msg_hamon_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

int besaid_wakka_splash_init(Slot80 *p)
{
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = -398.3934631347656f;
    p->pose.position.y = 54.521873474121094f;
    p->pose.position.z = -412.9638671875f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.075f;
    p->pose.scale[1] = 0.075f;
    p->pose.scale[2] = 0.075f;
    p->pose.scale[3] = 1.0f;
}

int besaid_wakka_splash_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int besaid_wakka_splash_close(Slot80 *p)
{
    effect_debug_log(g_msg_splash_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

int besaid_wakka_effect_init(int a)
{
    u8 *base;
    HeapCfg *c;

    effect_debug_log(g_msg_effect_init);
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
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 2);
    g_wakka_chr = AtelGetCharHandleFromBindPC2(4);
    if (g_wakka_chr == 0) {
        effect_debug_error(g_msg_pc_wakka);
    }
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
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int besaid_wakka_effect_update(void)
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
        effect_debug_screen_print(g_msg_time, g_tt_scene.frame);
        if (timed_effect_ring_update(&g_tt_scene) == 0) {
            effect_debug_log(g_msg_effect_terminate_time, g_effect_frame);
            MsEffectTerminate(g_effect_id);
            return 1;
        }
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

void func_01B00E70(void)
{
}

void func_01B00E78(void)
{
}

void effect_debug_screen_locate(int a, int b)
{
}

#define SHARED_FN timed_effect_ring_init
#define SHARED_S1 effect_debug_log
#define SHARED_S2 g_msg_tt_scene_init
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
#define SHARED_S2 g_msg_tt_scene_close
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
