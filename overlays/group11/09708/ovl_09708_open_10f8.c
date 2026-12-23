#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern int D_01B00C40;
extern float D_01B00644;
extern float D_01B00648;
extern HeapCfg *D_01B00670;
extern HeapMgr D_01B00678;
extern Slot80 D_01B00A30[];
extern char D_01B027F0[];


extern int func_01B02430(char *, ...);

int macalania_spring1_ripple2_init(Slot80 *p)
{
    func_01B02430(D_01B027F0, D_01B00C30);
    g_PppCurrentHeapMgr = &D_01B00678;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00670->parts, 13), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    if (p - D_01B00A30 == 0) {
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0762439966f;
        p->pose.scale[3] = 1.0f;
    } else {
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0494199991f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}

int macalania_spring1_ripple2_update(Slot80 *p)
{
    float m[4][4];

    if (p - D_01B00A30 == 0) {
        lake_build_surface_mtx_bone3(m, D_01B00C34, D_01B00644, p->pose.scale[0]);
        if (D_01B00C40 >= 0xB91) {
            if (FadeParticleAlpha(p, 0x199) <= 0) {
                return 0;
            }
        }
    } else {
        lake_build_surface_mtx_bone3(m, D_01B00C38, D_01B00648, p->pose.scale[0]);
    }
    sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00678;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00678;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00678;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00670->parts, 13), 1);
    }
    return 1;
}
