#include "ffx/particle_step.h"
/* Overlay 09528: particle scene and timed callback helpers. */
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
extern void *g_lulu_chr;
extern char g_msg_pc_lulu[];
void *AtelGetCharHandleFromBindPC2(int);
extern int g_effect_frame;
extern TtRing g_tt_scene;
extern TtEnt g_effect_timeline[];
extern T6_PrOps g_particle_prop_ops[];
extern u8 g_effect_oef2_data[];
extern u8 g_work_mem[];
extern char g_msg_op_effect_init[];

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

extern int g_flash_alpha;
extern float g_light_rise_speed;
extern float g_light_radius;
extern float g_light_last_pos[4];
extern char g_msg_s1_light_init[], g_msg_radius[], g_msg_s1_light_close[], g_msg_s1_flash_init[], g_msg_s1_flash_close[], g_msg_s0time[], g_msg_s1time[], g_msg_tt_ms_effect_terminate_time[];
void Sg_PLightAllocate(int);
void Sg_PLightDefine(int idx, float x, float y, float z, float w, int a, int b, int c, int d);
int Sg_FilterAdd(int,int,int,int);

int effect_unused_stub_return_1(void)
{
    return 1;
}

void salvage_light_part0_start(Slot80 *p)
{
    effect_debug_log(g_msg_s1_light_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 0.237697f;
    p->pose.scale[1] = 0.237697f;
    p->pose.scale[2] = 0.237697f;
    p->pose.scale[3] = 1.0f;
    Sg_PLightAllocate(1);
    Sg_PLightDefine(0, 0.0f, 0.0f, 0.0f, 1000.0f, 0xFF, 0, 0, 0);
    Ch_PLightSetEnable(g_lulu_chr, 4);
}

int salvage_light_part0_update(Slot80 *p)
{
    if (g_tt_scene.frame < 0x9C) {
        float pos[4];
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 1500.0f;
        pos[3] = 1.0f;
        Ch_ElemGetPos(g_lulu_chr, 0x5D, pos, &p->pose.position.x);
        Sg_PLightDefine(0, p->pose.position.x, p->pose.position.y, p->pose.position.z, g_light_radius, 0xDC, 0xC8, 0xA0, 2);
        g_light_radius += 2.0f / 7.0f;
        if (g_light_radius > 10.0f) {
            g_light_radius = 10.0f;
        }
        effect_debug_log(g_msg_radius, (double)g_light_radius);
    } else {
        p->pose.position.y -= g_light_rise_speed;
        g_light_rise_speed -= 0.3f;
        sceVu0CopyVector(g_light_last_pos, &p->pose.position.x);
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    }
    return 1;
}

int salvage_light_part0_end(Slot80 *p)
{
    effect_debug_log(g_msg_s1_light_close, g_effect_frame);
    Sg_PLightDispose();
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

int salvage_light_part1_start(Slot80 *p)
{
    effect_debug_log(g_msg_s1_flash_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    sceVu0CopyVector(&p->pose.position.x, g_light_last_pos);
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[0] = 1.3193949460983276f;
    p->pose.scale[1] = 1.3193949460983276f;
    p->pose.scale[2] = 1.3193949460983276f;
    p->pose.scale[3] = 1.0f;
}

int salvage_light_part1_update(Slot80 *p)
{
    pppSetMatrix(p);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 1), 1);
    }
    Sg_FilterAdd(160, 150, 139, g_flash_alpha);
    g_flash_alpha -= 6;
    if (g_flash_alpha < 0) { g_flash_alpha = 0; }
    return 1;
}

int salvage_light_part1_end(Slot80 *p)
{
    effect_debug_log(g_msg_s1_flash_close, g_effect_frame);
    Sg_PLightDispose();
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(p);
    return 1;
}

int salvage_light_init(int a)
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
    timed_effect_ring_init(&g_tt_scene, g_effect_timeline, 2);
    g_lulu_chr = AtelGetCharHandleFromBindPC2(5);
    if (g_lulu_chr == 0) {
        effect_debug_error(g_msg_pc_lulu);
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

int salvage_light_update(void)
{
    if (g_motion_ready == 0) { return 0; }
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = g_ppp_packet_buf;
    if (AtelGetEffectFlag(0) != 0) {
        effect_debug_screen_locate(0x20, 0x1A);
        effect_debug_screen_print(g_msg_s0time, g_tt_scene.frame);
        timed_effect_ring_update(&g_tt_scene);
    }
    if (AtelGetEffectFlag(1) != 0) {
        effect_debug_screen_locate(0x20, 0x1A);
        effect_debug_screen_print(g_msg_s1time, g_tt_scene.frame + 1);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_end_quiet(&g_tt_scene);
        effect_debug_log(g_msg_tt_ms_effect_terminate_time, g_effect_frame);
        MsEffectTerminate(g_effect_id);
        return 1;
    }
    g_effect_frame++;
    return 1;
}
