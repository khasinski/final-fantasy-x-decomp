#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B0064C;
extern HeapCfg *D_01B00670;
extern HeapMgr D_01B00678;
extern char D_01B027C8[];


extern int func_01B02430(char *, ...);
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
    func_01B02430(D_01B027C8, D_01B00C30);
    g_PppCurrentHeapMgr = &D_01B00678;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00670->parts, 6), 1);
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
    Ch_ElemGetPos(D_01B00C34, 3, 0, (struct Vec4 *)&p->pose.position.x);
    p->pose.position.y = D_01B0064C;
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00678;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00678;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00678;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00670->parts, 6), 1);
    }
    return 1;
}
