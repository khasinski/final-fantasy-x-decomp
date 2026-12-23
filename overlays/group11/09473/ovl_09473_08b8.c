#include "particle_runtime.h"
#include "ffx/oef2_sound.h"
extern Oef2SoundCue *D_01B006A4;
extern HeapCfg *D_01B006AC;
extern HeapMgr D_01B006B0;
extern void *D_01B00760;

extern int abs(int);
struct Chr;
extern void Ch_OptposGet(struct Chr *, int, void *);
extern void *Ch_GetRootGlobalMatrix(struct Chr *, void *);
extern void sceVu0CopyVector(float *, float *);

int instant_death_part3_start(Slot80 *a0) {
    float mat[4][4];
    float vec[4];
    int diff;
    Oef2SoundCue **cue;

    {
        HeapCfg *cfg = D_01B006AC;
        SelectParticleHeap(&D_01B006B0);
        _pppStartPart(a0, 0x1000, PARTICLE_PART(cfg->parts, 3), 1);
    }
    Ch_OptposGet(D_01B00760, 16, &a0->pose.position.x);
    Ch_GetRootGlobalMatrix(D_01B00760, mat);
    sceVu0CopyVector(vec, mat[3]);

    if ((double)abs((int)(a0->pose.position.y - vec[1])) < 8.996623) {
        a0->pose.position.y = (float)((double)vec[1] - 8.996623);
    }

    cue = &D_01B006A4;
    a0->pose.scale[0] = 0.0728f;
    a0->pose.scale[1] = 0.0728f;
    a0->pose.scale[2] = 0.0728f;
    a0->pose.scale[3] = 1.0f;
    a0->pose.angles[0] = 0;
    a0->pose.angles[1] = 0;
    a0->pose.angles[2] = 0;
    a0->pose.angles[3] = 1;
    op_oef2_se_3d_on(*cue, &a0->pose.position.x, 0x100);
    return 1;
}
