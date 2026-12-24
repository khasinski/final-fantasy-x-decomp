#include "ffx/particle_step.h"
/* EE Battle-Effect Overlay: group 0x11, file 09534
 * Load base: 0x01B00000, .text: 0x01B00598..0x01B00E4C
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
extern Slot80 g_splash_part;
extern void *g_wakka_chr;
extern char g_msg_splash_hd[];
void *AtelGetCharHandleFromBindPC2(int);
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_splash_close[];
extern char g_msg_effect_init[];
extern char g_msg_frame[];
extern char g_msg_effect_terminate_time[];
extern char g_msg_tt_scene_init[];
extern char g_msg_tt_scene_end[];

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
int timed_effect_ring_end_quiet(TtRing *r);

int effect_unused_stub_return_1(void)
{
    return 1;
}

int ss_liki_splash_part0_start(void)
{
    Slot80 *p = &g_splash_part;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = 76.98818969726562f;
    p->pose.position.y = 1.8793909549713135f;
    p->pose.position.z = 289.6595764160156f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = -0x4E00;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.12100200355052948f;
    p->pose.scale[1] = 0.12100200355052948f;
    p->pose.scale[2] = 0.12100200355052948f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int ss_liki_splash_part0_update(void)
{
    pppSetMatrix(&g_splash_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(&g_splash_part, PARTICLE_STEP_CALLBACKS) == 0;
}

int ss_liki_splash_part0_end(void)
{
    effect_debug_log(g_msg_splash_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_splash_part);
    return 1;
}

int ss_liki_splash_init(int a)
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
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 1);
    g_wakka_chr = AtelGetCharHandleFromBindPC2(4);
    if (g_wakka_chr == 0) {
        effect_debug_error(g_msg_splash_hd);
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

#define SHARED_FN ss_liki_splash_ready_check
#define SHARED_S1 g_cue_done
#define SHARED_S2 g_ready_sent
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/func_01B03510_09420.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_atel_main_update
#define SHARED_S1 g_motion_ready
#define SHARED_S2 g_particle_heap_mgr
#define SHARED_S3 g_ppp_packet_buf
#define SHARED_S4 effect_debug_screen_locate
#define SHARED_S5 effect_debug_screen_print
#define SHARED_S6 g_msg_frame
#define SHARED_S7 g_tt_scene
#define SHARED_S8 timed_effect_ring_update
#define SHARED_S9 timed_effect_ring_end_quiet
#define SHARED_S10 effect_debug_log
#define SHARED_S11 g_msg_effect_terminate_time
#define SHARED_S12 g_effect_frame
#define SHARED_S13 g_effect_id
#include "shared/func_01B00990_09337.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
#undef SHARED_S11
#undef SHARED_S12
#undef SHARED_S13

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

void func_01B00B70(void)
{
}

void func_01B00B78(void)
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
#define SHARED_S2 g_msg_tt_scene_end
#include "shared/func_01B01098_09336.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
