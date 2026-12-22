#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
typedef float sceVu0FMATRIX[4][4];
typedef float sceVu0FVECTOR[4];

extern float D_01B00724;
extern HeapMgr D_01B00768;
extern void *D_01B008B0;
extern int D_01B008BC;
extern float D_01B008C0[4];


extern void func_01B01760(void *, float);
extern void func_01B02A18(void *, float);

int func_01B00DB0(Slot80 *arg)
{
    sceVu0FMATRIX m0;
    sceVu0FMATRIX m1;
    sceVu0FVECTOR pad;
    (void)pad;

    if (D_01B008BC == 0) {
        return 0;
    }
    arg->pose.scale[0] = D_01B00724;
    arg->pose.scale[1] = D_01B00724;
    arg->pose.scale[2] = D_01B00724;
    arg->pose.scale[3] = 1.0f;
    func_00107378(D_01B008B0, m0);
    func_01B01760(m1, 1000.0f);
    func_002DCE38(m0, m0, m1);
    func_002DD0B0(m0[3], D_01B008C0);
    func_01B02A18(m0, 10.0f);
    func_01B01760(m1, D_01B00724);
    func_002DCE38(m0, m0, m1);
    func_002DD0C0(D_006A3930, m0);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    SelectParticleHeap(&D_01B00768);
    return func_00267FA0(arg, PARTICLE_STEP_CALLBACKS) == 0;
}
