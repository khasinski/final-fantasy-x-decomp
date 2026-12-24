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

int instant_death_part3_start(Slot80 *part) {
    float rootMatrix[4][4];
    float rootPosition[4];
    int diff;
    Oef2SoundCue **cue;

    {
        HeapCfg *cfg = g_particle_cfg;
        SelectParticleHeap(&g_particle_heap_mgr);
        _pppStartPart(part, 0x1000, PARTICLE_PART(cfg->parts, 3), 1);
    }
    Ch_OptposGet(g_target_chr, 16, &part->pose.position.x);
    Ch_GetRootGlobalMatrix(g_target_chr, rootMatrix);
    sceVu0CopyVector(rootPosition, rootMatrix[3]);

    if ((double)abs((int)(part->pose.position.y - rootPosition[1])) < 8.996623) {
        part->pose.position.y = (float)((double)rootPosition[1] - 8.996623);
    }

    cue = &g_sound_cue_0;
    part->pose.scale[0] = 0.0728f;
    part->pose.scale[1] = 0.0728f;
    part->pose.scale[2] = 0.0728f;
    part->pose.scale[3] = 1.0f;
    part->pose.angles[0] = 0;
    part->pose.angles[1] = 0;
    part->pose.angles[2] = 0;
    part->pose.angles[3] = 1;
    op_oef2_se_3d_on(*cue, &part->pose.position.x, 0x100);
    return 1;
}
