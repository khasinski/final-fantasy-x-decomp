#include "p8_particle_setup.h"
/* Battle-effect overlay 09705: 0x01B02FD8..0x01B032A0 */
#include "particle_runtime.h"

#include "ovl_resident.h"
typedef struct TtTask_09705_open_2fd8 {
    u8 pad[0x110];
} TtTask_09705_open_2fd8;

extern void *g_pppPacketPtr;

extern T6_PrOps g_particle_prop_ops[];
extern int g_effect_timeline_counts[14];
extern void *g_effect_timelines[14];
extern int D_01B01048;
extern int D_01B0104C;
extern int g_motion_ready;
extern void *g_particle_heap_buf;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern int g_effect_frame;
extern TtTask_09705_open_2fd8 g_tt_scenes[14];
extern char g_msg_op_effect_init[];
extern char g_msg_effect_terminate_time[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];

void celestial_mirror_update_weapon_rings(void);
int effect_debug_log(char *, ...);
void timed_effect_ring_init(void *, void *, int);
int celestial_mirror_effect_init(int a0)
{
    int arg0 = a0;
    u8 *mem;
    int i;

    effect_debug_log(g_msg_op_effect_init);
    mem = g_work_mem;
    g_particle_heap_buf = mem;
    g_ppp_packet_buf = mem + 0x80000;
    g_effect_oef2 = g_effect_oef2_data;
    g_effect_id = arg0;
    op_oef2_set2(g_effect_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    g_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_particle_cfg, g_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_particle_cfg, g_particle_heap_buf, 0x80000);
    BindParticleResources(&g_particle_heap_mgr, g_particle_cfg);
    for (i = 0; i < 14; i++) {
        timed_effect_ring_init(&g_tt_scenes[i], g_effect_timelines[i], g_effect_timeline_counts[i]);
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
#define SHARED_S1 D_01B01048
#define SHARED_S2 D_01B0104C
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/func_01B01A08_09089.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int celestial_mirror_effect_update(void)
{
    if (g_motion_ready == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    celestial_mirror_update_weapon_rings();
    if (AtelGetEffectFlag(0x1C) != 0) {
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
