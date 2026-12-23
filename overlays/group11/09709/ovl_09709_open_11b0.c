#include "particle_step.h"
/* Battle-effect overlay 09709: 0x01B011B0..0x01B013BC */
#include "particle_runtime.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern float D_01B00620;
extern float D_01B00628;
extern HeapCfg *D_01B00654;
extern HeapMgr D_01B00658;
extern Slot80 D_01B00790[];
extern struct Chr *D_01B00A98;
extern char D_01B02598[];

int func_01B02170(char *, ...);
void lake_build_surface_mtx_bone(float (*)[4], void *, int, float, float);

int macalania_spring2_ripple_init(Slot80 *p)
{
    func_01B02170(D_01B02598, D_01B00A90);
    g_PppCurrentHeapMgr = &D_01B00658;
    _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00654->parts, 13), 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    if (p - D_01B00790 == 0) {
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0555990003f;
        p->pose.scale[3] = 1.0f;
    } else {
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0588990003f;
        p->pose.scale[3] = 1.0f;
    }
    return 1;
}

int macalania_spring2_ripple_update(Slot80 *p)
{
    float m[4][4];

    if (p - D_01B00790 == 0) {
        lake_build_surface_mtx_bone(m, D_01B00A98, 3, D_01B00620, p->pose.scale[0]);
    } else {
        lake_build_surface_mtx_bone(m, D_01B00A94, 3, D_01B00628, p->pose.scale[0]);
    }
    sceVu0CopyMatrix(g_pppWorldMatrix, m);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00658;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00658;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00658;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00654->parts, 13), 1);
    }
    return 1;
}
