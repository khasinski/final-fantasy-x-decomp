#include "particle_step.h"
#include "p8_particle_setup.h"
/* EE Battle-Effect Overlay: group 0x11, file 09583
 * .text: 0x01B00FB8..0x01B013B0 (6 functions: two ppp part init/run/free triples).
 */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"

extern T6_PrOps g_storm_particle_prop_ops[];
extern void *g_particle_heap_buf;
extern void *g_effect_oef2;
extern HeapCfg *g_particle_cfg;
extern HeapCfg *g_storm_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_storm_part;
extern int g_effect_frame;
extern int g_s2_tt_scene;
extern char g_msg_s1_genko_init[];
extern char g_msg_s1_genko_close[];
extern char g_msg_s2_storm_init[];
extern char g_msg_s1_storm_close[];
extern u8 g_storm_oef2_data[];

extern int effect_debug_log(char *, ...);
extern void op_oef2_tex_clut_cue_trans(int);

int effect_unused_stub_return_1(void)
{
    return 1;
}

void evrae_pyreflies_part0_start(Slot80 *o)
{
    effect_debug_log(g_msg_s1_genko_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(o, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 0), 1);
    o->pose.position.x = 977.0f;
    o->pose.position.y = -31.0f;
    o->pose.position.z = -1463.5f;
    o->pose.position.w = 1.0f;
    o->pose.angles[0] = 0;
    o->pose.angles[1] = 0x8400;
    o->pose.angles[2] = 0;
    o->pose.angles[3] = 1;
    o->pose.scale[0] = 0.0625f;
    o->pose.scale[1] = 0.0625f;
    o->pose.scale[2] = 0.0625f;
    o->pose.scale[3] = 1.0f;
}

int evrae_pyreflies_part0_update(Slot80 *o)
{
    pppSetMatrix(o);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(o, PARTICLE_STEP_CALLBACKS) != 0) {
        return 0;
    }
    return g_s2_tt_scene != 0x1F;
}

int evrae_pyreflies_part0_end(Slot80 *o)
{
    effect_debug_log(g_msg_s1_genko_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(o);
    return 1;
}

void evrae_pyreflies_part1_start(void)
{
    HeapCfg *c;

    effect_debug_log(g_msg_s2_storm_init, g_effect_frame);
    g_effect_oef2 = g_storm_oef2_data;
    op_oef2_set2(g_storm_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 0x3E8, 0x2000);
    op_oef2_tex_clut_cue_trans(0x2000);
    g_storm_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_storm_particle_cfg, g_storm_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_storm_particle_cfg, g_particle_heap_buf, 0x80000);
    c = g_storm_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, c);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_storm_part, 0x1000, PARTICLE_PART(c->parts, 0), 1);
    g_storm_part.pose.position.x = 1153.0f;
    g_storm_part.pose.position.y = -30.0f;
    g_storm_part.pose.position.z = -1444.0f;
    g_storm_part.pose.position.w = 1.0f;
    g_storm_part.pose.angles[0] = 0;
    g_storm_part.pose.angles[1] = 0;
    g_storm_part.pose.angles[2] = 0;
    g_storm_part.pose.angles[3] = 1;
    g_storm_part.pose.scale[0] = 0.1f;
    g_storm_part.pose.scale[1] = 0.1f;
    g_storm_part.pose.scale[2] = 0.1f;
    g_storm_part.pose.scale[3] = 1.0f;
}

int evrae_pyreflies_part1_update(void)
{
    pppSetMatrix(&g_storm_part);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(&g_storm_part, PARTICLE_STEP_CALLBACKS) == 0;
}

int evrae_pyreflies_part1_end(void)
{
    effect_debug_log(g_msg_s1_storm_close, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppAllFreePObject(&g_storm_part);
    return 1;
}
