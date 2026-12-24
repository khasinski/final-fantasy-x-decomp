#include "particle_step.h"
/* Battle-effect overlay 09709: 0x01B017B0..0x01B0197C */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float g_swimmove_surface_y;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern char g_msg_s1_swimmove_init[];

int effect_debug_log(char *, ...);
void chr_get_elem_mtx_normalized(void *, int, float (*)[4]);
void mtx_look_dir(float (*)[4], float *);
void mtx_make_scale_uniform(float (*)[4], float);

int macalania_spring2_swimmove_init(Slot80 *p)
{
    effect_debug_log(g_msg_s1_swimmove_init, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 4), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.230594993f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int macalania_spring2_swimmove_update(Slot80 *p)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v[4];

    chr_get_elem_mtx_normalized(g_tidus_chr, 7, m1);
    sceVu0CopyVector(v, m1[0]);
    v[1] = 0.0f;
    sceVu0ScaleVectorXYZ(v, v, -1.0f);
    mtx_look_dir(m0, v);
    sceVu0CopyVector(m0[3], m1[3]);
    m0[3][1] = g_swimmove_surface_y;
    mtx_make_scale_uniform(m2, p->pose.scale[0]);
    sceVu0MulMatrix(m0, m0, m2);
    sceVu0CopyMatrix(g_pppWorldMatrix, m0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
