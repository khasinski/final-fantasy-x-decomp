#include "shared/particle/particle_tracker.h"

/* Position of the path at `sampleTime`. */
void EgoThCst_sample_pos(ParticlePositionQuery *arg)
{
    ParticleNode *particle = arg->particle;
    int index = (int)(arg->sampleTime / particle->timing->samplePeriod);
    ParticlePath *path = particle->pathState.path;

    if (path != 0) {
        int last = (int)path->lastSample;
        float *sample;

        if (index >= last) {
            arg->atEnd = 1;
            sample = path->samples[last];
        } else {
            arg->atEnd = 0;
            sample = path->samples[index];
        }
        arg->position[0] = sample[0];
        arg->position[1] = sample[1];
        arg->position[2] = sample[2];
    }
}
