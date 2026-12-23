#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B00634;
extern HeapCfg *D_01B00670;
extern HeapMgr D_01B00678;
extern Slot80 D_01B00830[];
extern char D_01B02850[];


extern int func_01B02430(char *, ...);

int macalania_spring1_legmove_init(Slot80 *p)
{
    int idx;

    func_01B02430(D_01B02850, D_01B00C30);
    idx = p - D_01B00830;
    g_PppCurrentHeapMgr = &D_01B00678;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00670->parts, 4), 1);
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

    if (p - D_01B00830 == 0) {
        chr_get_elem_mtx_normalized(D_01B00C34, 0xBA, m1);
    } else {
        chr_get_elem_mtx_normalized(D_01B00C34, 0xBE, m1);
    }
    sceVu0CopyVector(v0, m1[0]);
    v0[1] = 0.0f;
    mtx_look_dir(m0, v0);
    sceVu0CopyVector(m0[3], m1[3]);
    m0[3][1] = D_01B00634;
    mtx_make_scale_uniform(m2, p->pose.scale[0]);
    sceVu0MulMatrix(m0, m0, m2);
    sceVu0CopyMatrix(&g_pppWorldMatrix, m0);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00678;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
