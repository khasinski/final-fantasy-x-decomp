#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
extern float D_01B007D0;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00BC0[];
extern int D_01B012C0;
extern int D_01B012C8;
extern char D_01B04C70[];


extern void chr_get_elem_mtx_normalized(int, int, void *);
extern void mtx_make_scale_uniform(void *, float);
extern void mtx_look_dir(void *, void *);
extern int func_01B03970(char *, ...);
extern void func_01B04860(void *, float);

int macalania_spring3_floatmove_init(Slot80 *p)
{
    func_01B03970(D_01B04C70, D_01B012C0);
    g_PppCurrentHeapMgr = &D_01B00808;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 10), 1);
    if (p - D_01B00BC0 == 0) {
        p->pose.position.x = 0.0f;
        p->pose.position.y = 0.0f;
        p->pose.position.z = 2.0f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.01253399998f;
        p->pose.scale[3] = 1.0f;
    } else {
        p->pose.position.x = 0.0f;
        p->pose.position.y = 0.0f;
        p->pose.position.z = -3.000025988f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.003748999909f;
        p->pose.scale[3] = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}

int macalania_spring3_floatmove_update(Slot80 *p)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v0[4];
    float v1[4];

    if (p - D_01B00BC0 == 0) {
        chr_get_elem_mtx_normalized(D_01B012C8, 0x64, m1);
        sceVu0CopyVector(v0, m1[1]);
        sceVu0ScaleVectorXYZ(v0, v0, -1.0f);
    } else {
        chr_get_elem_mtx_normalized(D_01B012C8, 7, m1);
        sceVu0CopyVector(v0, m1[0]);
        sceVu0ScaleVectorXYZ(v0, v0, -1.0f);
    }
    v0[1] = 0.0f;
    mtx_look_dir(m0, v0);
    sceVu0CopyVector(m0[3], m1[3]);
    m0[3][1] = D_01B007D0;
    sceVu0ApplyMatrix(v1, m0, &p->pose.position.x);
    sceVu0CopyVector(m0[3], v1);
    func_01B04860(m0, 20.0f);
    mtx_make_scale_uniform(m2, p->pose.scale[0]);
    sceVu0MulMatrix(m0, m0, m2);
    sceVu0CopyMatrix(&g_pppWorldMatrix, m0);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00808;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00808;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00808;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 10), 1);
    }
    return 1;
}
