#include "particle_tracker.h"

void EgoThCst_sample_pos(ParticlePositionQuery *args)
{
    ParticleNode *obj = args->particle;
    int idx = (int)(args->sampleTime / obj->p40->samplePeriod);
    ParticlePath *path = obj->pathState.path;

    if (path != 0) {
        int maxIdx = (int)path->lastSample;
        float *src;

        if (idx >= maxIdx) {
            args->atEnd = 1;
            src = path->samples[maxIdx];
        } else {
            args->atEnd = 0;
            src = path->samples[idx];
        }
        args->position[0] = src[0];
        args->position[1] = src[1];
        args->position[2] = src[2];
    }
}
