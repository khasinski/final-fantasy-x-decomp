#define SAMPLE_PARTICLE_POSITION ego_particle_sample_position
#include "shared/particle/path/particle_tracker_update.h"

void EgoThLine_visit(EgoIter *visit)
{
    UpdateParticleTracker(visit);
}
