#include "shared/particle/particle_tracker.h"

/* Position of the path at `distance`. */
void EgoThCst_sample_pos(ParticlePositionQuery *msg)
{
    EgoThCst *particle = msg->particle;
    int index = (int)(msg->distance / particle->timing->stepLength);
    ParticlePath *path = particle->paths.head;

    if (path != 0) {
        int last = (int)path->lastSample;
        float *sample;

        if (index >= last) {
            msg->atEnd = 1;
            sample = path->samples[last];
        } else {
            msg->atEnd = 0;
            sample = path->samples[index];
        }
        msg->position[0] = sample[0];
        msg->position[1] = sample[1];
        msg->position[2] = sample[2];
    }
}
