#include "particle_step.h"
/* Battle-effect overlay 09709: 0x01B017B0..0x01B0197C */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B00630;
extern HeapCfg *D_01B00654;
extern HeapMgr D_01B00658;
extern char D_01B02620[];

int func_01B02170(char *, ...);
void chr_get_elem_mtx_normalized(void *, int, float (*)[4]);
void mtx_look_dir(float (*)[4], float *);
void mtx_make_scale_uniform(float (*)[4], float);

int macalania_spring2_swimmove_init(Slot80 *p)
{
    func_01B02170(D_01B02620, D_01B00A90);
    g_PppCurrentHeapMgr = &D_01B00658;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00654->parts, 4), 1);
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

    chr_get_elem_mtx_normalized(D_01B00A94, 7, m1);
    sceVu0CopyVector(v, m1[0]);
    v[1] = 0.0f;
    sceVu0ScaleVectorXYZ(v, v, -1.0f);
    mtx_look_dir(m0, v);
    sceVu0CopyVector(m0[3], m1[3]);
    m0[3][1] = D_01B00630;
    mtx_make_scale_uniform(m2, p->pose.scale[0]);
    sceVu0MulMatrix(m0, m0, m2);
    sceVu0CopyMatrix(g_pppWorldMatrix, m0);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00658;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
