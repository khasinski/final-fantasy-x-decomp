#include "shared/particle/particle_tracker.h"

void EgoThCst_sample_pos(ParticlePositionQuery *a)
{
    ParticleNode *o = a->particle;
    ParticlePath *path = o->pathState.path;
    int idx = (int)(a->sampleTime / o->timing->samplePeriod);
    if (path != 0) {
        int max_idx = (int)path->lastSample;
        float *src;
        if (idx >= max_idx) {
            a->atEnd = 1;
            src = path->samples[max_idx];
        } else {
            a->atEnd = 0;
            src = path->samples[idx];
        }
        a->position[0] = src[0];
        a->position[1] = src[1];
        a->position[2] = src[2];
    }
}
