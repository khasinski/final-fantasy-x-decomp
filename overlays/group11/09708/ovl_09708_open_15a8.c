#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float g_legmove_surface_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern Slot80 g_legmove_parts[];
extern char g_msg_s1_legmove_init[];


extern int effect_debug_log(char *, ...);

int macalania_spring1_legmove_init(Slot80 *p)
{
    int idx;

    effect_debug_log(g_msg_s1_legmove_init, g_effect_frame);
    idx = p - g_legmove_parts;
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    if (idx == 0) {
        p->pose.position.x = 78.0f;
        p->pose.position.y = 0.0f;
        p->pose.position.z = 7.0f;
        p->pose.position.w = 0.0f;
    } else {
        p->pose.position.x = 85.0f;
        p->pose.position.y = 0.0f;
        p->pose.position.z = 8.0f;
        p->pose.position.w = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.157597005f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int macalania_spring1_legmove_update(Slot80 *p)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v0[4];

    if (p - g_legmove_parts == 0) {
        chr_get_elem_mtx_normalized(g_tidus_chr, 0xBA, m1);
    } else {
        chr_get_elem_mtx_normalized(g_tidus_chr, 0xBE, m1);
    }
    sceVu0CopyVector(v0, m1[0]);
    v0[1] = 0.0f;
    mtx_look_dir(m0, v0);
    sceVu0CopyVector(m0[3], m1[3]);
    m0[3][1] = g_legmove_surface_y;
    mtx_make_scale_uniform(m2, p->pose.scale[0]);
    sceVu0MulMatrix(m0, m0, m2);
    sceVu0CopyMatrix(&g_pppWorldMatrix, m0);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
