#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float g_dive_surface_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern char g_msg_s1_dive_init[];


extern int effect_debug_log(char *, ...);
struct Chr;
struct Vec4;
extern void Ch_ElemGetPos(struct Chr *chr, int bone, struct Vec4 *in, struct Vec4 *out);

void lake_build_surface_mtx_bone3(void *out, struct Chr *a1, float f0, float f1)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v0[4];

    chr_get_elem_mtx_normalized(a1, 3, m1);
    sceVu0CopyVector(v0, m1[1]);
    v0[1] = 0.0f;
    mtx_look_dir(m0, v0);
    sceVu0CopyVector(m0[3], m1[3]);
    m0[3][1] = f0;
    mtx_make_scale_uniform(m2, f1);
    sceVu0MulMatrix(out, m0, m2);
}

int macalania_spring1_dive_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_dive_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 6), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0354500003f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int macalania_spring1_dive_update(Slot80 *p)
{
    Ch_ElemGetPos(g_tidus_chr, 3, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = g_dive_surface_y;
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &g_particle_heap_mgr;
        _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 6), 1);
    }
    return 1;
}
