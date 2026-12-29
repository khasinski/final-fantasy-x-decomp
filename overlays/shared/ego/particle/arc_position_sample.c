#include "shared/particle/particle_tracker.h"

void EgoThCst_sample_pos(ParticlePositionQuery *msg)
{
    EgoThCst *o = msg->particle;
    ParticlePath *path = o->paths.head;
    int idx = (int)(msg->distance / o->timing->stepLength);
    if (path != 0) {
        int max_idx = (int)path->lastSample;
        float *src;
        if (idx >= max_idx) {
            msg->atEnd = 1;
            src = path->samples[max_idx];
        } else {
            msg->atEnd = 0;
            src = path->samples[idx];
        }
        msg->position[0] = src[0];
        msg->position[1] = src[1];
        msg->position[2] = src[2];
    }
}
