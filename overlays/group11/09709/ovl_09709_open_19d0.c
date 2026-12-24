#include "p8_particle_setup.h"
/* Battle-effect overlay 09709: 0x01B019D0..0x01B01CC8 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern void *g_pppPacketPtr;

extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_timeline[];
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern struct Chr *g_tidus_chr;
extern struct Chr *g_yuna_chr;
extern u8 g_tt_scene[];
extern char g_msg_op_effect_init[];
extern char g_msg_pc_tidus[];
extern char g_msg_pc_yuna[];
extern char g_msg_effect_terminate_time[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

int effect_debug_log(char *, ...);
void effect_debug_error(char *, ...);
void timed_effect_ring_init(void *, void *, int);
int timed_effect_ring_update(void *);
int timed_effect_ring_end(void *);
struct Chr;
struct Chr *AtelGetCharHandleFromBindPC2(int id);
int macalania_spring2_effect_init(int a0)
{
    u8 *mem;

    effect_debug_log(g_msg_op_effect_init);
    mem = g_work_mem;
    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x80000;
    g_effect_oef2 = g_effect_oef2_data;
    g_effect_id = a0;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    timed_effect_ring_init(g_tt_scene, g_effect_timeline, 9);
    g_tidus_chr = AtelGetCharHandleFromBindPC2(0);
    if (g_tidus_chr == 0) {
        effect_debug_error(g_msg_pc_tidus);
    }
    g_yuna_chr = AtelGetCharHandleFromBindPC2(1);
    if (g_yuna_chr == 0) {
        effect_debug_error(g_msg_pc_yuna);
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
#include "shared/func_01B01A08_09089.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int macalania_spring2_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(g_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(g_tt_scene);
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
