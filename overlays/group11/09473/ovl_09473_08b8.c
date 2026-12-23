#include "particle_runtime.h"
#include "ffx/oef2_sound.h"
extern Oef2SoundCue *g_sound_cue_0;
extern HeapCfg *g_particle_cfg;
extern HeapMgr g_particle_heap_mgr;
extern void *g_target_chr;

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
        HeapCfg *cfg = g_particle_cfg;
        SelectParticleHeap(&g_particle_heap_mgr);
        _pppStartPart(a0, 0x1000, PARTICLE_PART(cfg->parts, 3), 1);
    }
    Ch_OptposGet(g_target_chr, 16, &a0->pose.position.x);
    Ch_GetRootGlobalMatrix(g_target_chr, mat);
    sceVu0CopyVector(vec, mat[3]);

    if ((double)abs((int)(a0->pose.position.y - vec[1])) < 8.996623) {
        a0->pose.position.y = (float)((double)vec[1] - 8.996623);
    }

    cue = &g_sound_cue_0;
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
