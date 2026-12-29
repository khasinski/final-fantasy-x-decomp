#include "shared/particle/particle_resource_bindings.h"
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

#ifdef FFX_EFFECT_JP
extern void effect_debug_print_vec(char *, float *);
extern char g_msg_jimen[], g_msg_hit[], g_msg_change[];
#define DEATH_SCALE 0.072799995f
#else
#define DEATH_SCALE 0.0728f
#endif
int instant_death_part3_start(Slot80 *part) {
    float rootMatrix[4][4];
    float rootPosition[4];
    int diff;
#ifdef FFX_EFFECT_JP
    Oef2SoundCue *sound;
#else
    Oef2SoundCue **cue;
#endif

    {
        HeapCfg *cfg = g_particle_cfg;
        SelectParticleHeap(&g_particle_heap_mgr);
        _pppStartPart(part, 0x1000, PARTICLE_PART(cfg->parts, 3), 1);
    }
    Ch_OptposGet(g_target_chr, 16, &part->pose.position.x);
    Ch_GetRootGlobalMatrix(g_target_chr, rootMatrix);
    sceVu0CopyVector(rootPosition, rootMatrix[3]);

#ifdef FFX_EFFECT_JP
    effect_debug_print_vec(g_msg_jimen, rootPosition);
    effect_debug_print_vec(g_msg_hit, &part->pose.position.x);
#endif
    if ((double)abs((int)(part->pose.position.y - rootPosition[1])) < 8.996623) {
        part->pose.position.y = (float)((double)rootPosition[1] - 8.996623);
#ifdef FFX_EFFECT_JP
        effect_debug_print_vec(g_msg_change, &part->pose.position.x);
#endif
    }

#ifdef FFX_EFFECT_JP
    sound = g_sound_cue_0;
#else
    cue = &g_sound_cue_0;
#endif
    part->pose.scale[0] = DEATH_SCALE;
    part->pose.scale[1] = DEATH_SCALE;
    part->pose.scale[2] = DEATH_SCALE;
    part->pose.scale[3] = 1.0f;
    part->pose.angles[0] = 0;
    part->pose.angles[1] = 0;
    part->pose.angles[2] = 0;
    part->pose.angles[3] = 1;
#ifdef FFX_EFFECT_JP
    op_oef2_se_3d_on(sound, &part->pose.position.x, 0x100);
#else
    op_oef2_se_3d_on(*cue, &part->pose.position.x, 0x100);
#endif
    return 1;
}
