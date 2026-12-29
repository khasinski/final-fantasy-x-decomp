#include "shared/particle/particle_step.h"
#include "shared/particle/particle_config.h"
/* EE Battle-Effect Overlay: group 0x11, file 09583
 * .text: 0x01B00FB8..0x01B013B0 (6 functions: two ppp part init/run/free triples).
 */
#include "shared/particle/looping_particle.h"

#include "shared/battle/resident_api.h"

extern T6_PrOps g_storm_particle_prop_ops[];
extern void *g_particle_heap_buf;
extern void *g_effect_oef2;
extern HeapCfg *g_storm_particle_cfg;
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
    SetPartPosition(o, 977.0f, -31.0f, -1463.5f);
    SetPartAngles(o, 0, 0x8400, 0);
    SetPartScale(o, 0.0625f);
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
    return FreePart(o);
}

void evrae_pyreflies_part1_start(void)
{
    HeapCfg *c;

    effect_debug_log(g_msg_s2_storm_init, g_effect_frame);
    g_effect_oef2 = g_storm_oef2_data;
    op_oef2_set2(g_storm_oef2_data);
    op_oef2_tex_clut_cue_multi(g_effect_oef2, 0, 1000, 0x2000);
    op_oef2_tex_clut_cue_trans(0x2000);
    g_storm_particle_cfg = P8ParticleConfig(g_effect_oef2, 0);
    _pppInitData(g_storm_particle_cfg, g_storm_particle_prop_ops);
    pppInitEnv(&g_particle_heap_mgr, g_storm_particle_cfg, g_particle_heap_buf, 0x80000);
    c = g_storm_particle_cfg;
    BindParticleResources(&g_particle_heap_mgr, c);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(&g_storm_part, 0x1000, PARTICLE_PART(c->parts, 0), 1);
    SetPartPosition(&g_storm_part, 1153.0f, -30.0f, -1444.0f);
    SetPartAngles(&g_storm_part, 0, 0, 0);
    SetPartScale(&g_storm_part, 0.1f);
}

int evrae_pyreflies_part1_update(void)
{
    return RunPart(&g_storm_part);
}

int evrae_pyreflies_part1_end(void)
{
    effect_debug_log(g_msg_s1_storm_close, g_effect_frame);
    return FreePart(&g_storm_part);
}
