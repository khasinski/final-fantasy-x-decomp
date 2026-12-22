#include "particle_runtime.h"
extern void *D_01B006A4;
extern HeapCfg *D_01B006AC;
extern HeapMgr D_01B006B0;
extern void *D_01B00760;

extern int abs(int);
extern void func_00108910(void *, int, float *);
extern void *func_00107378(void *, float (*)[4]);
extern void sceVu0CopyVector(float *, float *);
extern void func_00294968(void *, float *, int);

int ovl_09473_08b8(Slot80 *a0) {
    float mat[4][4];
    float vec[4];
    int diff;

    {
        HeapCfg *cfg = D_01B006AC;
        SelectParticleHeap(&D_01B006B0);
        _pppStartPart(a0, 0x1000, cfg->parts[3], 1);
    }
    func_00108910(D_01B00760, 16, &a0->pose.position.x);
    func_00107378(D_01B00760, mat);
    sceVu0CopyVector(vec, mat[3]);

    if ((double)abs((int)(a0->pose.position.y - vec[1])) < 8.996623) {
        a0->pose.position.y = (float)((double)vec[1] - 8.996623);
    }

    {
        /* DEBT(ORDER): preserve the scale stores before initializing angles. */
        volatile Slot80 *ordered = a0;
        float f0 = 0.0728f;
        float f1 = 1.0f;
        /* DEBT(REG): hold the rotation flag in v0 until the last angle store. */
        register int one __asm__("$2");
        float *pa1;
        /* DEBT(ORDER): materialize unit scale before loading the rotation flag. */
        __asm__("" : "+f"(f1) : : "$2");
        one = 1;
        ordered->pose.scale[2] = f0;
        pa1 = &a0->pose.position.x;
        /* DEBT(ORDER): form the position pointer before storing unit scale. */
        __asm__("" : "+f"(f1));
        ordered->pose.scale[3] = f1;
        ordered->pose.scale[0] = f0;
        ordered->pose.scale[1] = f0;
        ordered->pose.angles[0] = 0;
        ordered->pose.angles[1] = 0;
        ordered->pose.angles[2] = 0;
        ordered->pose.angles[3] = one;
        func_00294968(D_01B006A4, pa1, 0x100);
    }
    return 1;
}
