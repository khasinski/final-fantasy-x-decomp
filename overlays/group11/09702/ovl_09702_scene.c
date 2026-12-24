#include "ffx/particle_step.h"
/* Overlay 09702: scene; byte-exact C. */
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

extern u8 g_pppWorldMatrix[];
extern u8 g_pppCameraMatrix[];
extern u8 g_pppWorldViewMatrix[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppWorldScreenMatrix[];
extern void *g_pppPacketPtr;

int effect_debug_log(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int sin_pyrefly_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_genko_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = -2.0f;
    p->pose.position.z = -30.59998893737793f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.208064004778862f;
    p->pose.scale[1] = 0.208064004778862f;
    p->pose.scale[2] = 0.208064004778862f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int sin_pyrefly_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int sin_pyrefly_close(Slot80 *p)
{
    effect_debug_log(g_msg_s1_genko_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

#define SHARED_FN timed_effect_single_ring_init
#define SHARED_S1 effect_debug_log
#define SHARED_S2 g_msg_op_effect_init
#define SHARED_S3 g_work_mem
#define SHARED_S4 g_particle_heap_buf
#define SHARED_S5 g_ppp_packet_buf
#define SHARED_S6 g_effect_id
#define SHARED_S7 g_effect_oef2
#define SHARED_S8 g_effect_oef2_data
#define SHARED_S9 g_particle_cfg
#define SHARED_S10 g_particle_heap_mgr
#define SHARED_S11 timed_effect_ring_init
#define SHARED_S12 g_tt_scene
#define SHARED_S13 g_effect_timeline
#include "shared/func_01B007B0_09337.inc.c"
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

#define SHARED_FN sins0300_pyreflies_update
#define SHARED_S1 g_motion_ready
#define SHARED_S2 g_particle_heap_mgr
#define SHARED_S3 g_ppp_packet_buf
#define SHARED_S4 timed_effect_ring_update
#define SHARED_S5 g_tt_scene
#define SHARED_S6 timed_effect_ring_end
#define SHARED_S7 effect_debug_log
#define SHARED_S8 g_msg_effect_terminate_time
#define SHARED_S9 g_effect_frame
#define SHARED_S10 g_effect_id
#include "shared/func_01B01158_09299.inc.c"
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
