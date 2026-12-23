#include "particle_step.h"
/* Battle-effect overlay 09709: 0x01B00FB8..0x01B01160 */
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B0061C;
extern HeapCfg *D_01B00654;
extern HeapMgr D_01B00658;
extern int D_01B00A90;
struct Chr;
extern struct Chr *D_01B00A94;
extern char D_01B02568[];

int func_01B02170(char *, ...);
void lake_build_surface_mtx_bone(float (*)[4], void *, int, float, float);

#define SHARED_FN lake_ripple_light_init
#define SHARED_S1 func_01B02170
#define SHARED_S2 D_01B02568
#define SHARED_S3 D_01B00A90
#define SHARED_S4 D_01B00658
#define SHARED_S5 D_01B00654
#include "shared/func_01B01378_09708.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5

int macalania_spring2_ripple_light_update(Slot80 *p)
{
    float m[4][4];

    lake_build_surface_mtx_bone(m, D_01B00A94, 0x74, D_01B0061C, p->pose.scale[0]);
    sceVu0CopyMatrix(g_pppWorldMatrix, m);
    sceVu0MulMatrix(g_pppWorldViewMatrix, g_pppCameraMatrix, g_pppWorldMatrix);
    sceVu0MulMatrix(g_pppWorldScreenMatrix, g_pppScreenMatrix, g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00658;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00658;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00658;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00654->parts, 5), 1);
    }
    return 1;
}
