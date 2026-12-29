#ifndef FFX_TRACKER_UPDATE_H
#define FFX_TRACKER_UPDATE_H

#include "shared/particle/particle_tracker.h"
#include "shared/ego/node/node_visit.h"

extern void SAMPLE_PARTICLE_POSITION(ParticlePositionQuery *);

static inline void UpdateParticleTracker(EgoIter *visit)
{
    EgoVisitChildren(visit);

    if (visit->done & 1) {
        ParticleTracker *tracker = (ParticleTracker *)visit->cur;
        if (tracker->particle != 0) {
            ParticlePositionQuery m;
            m.particle = tracker->particle;
            m.position = tracker->position;
            m.sampleTime = tracker->sampleTime;
            SAMPLE_PARTICLE_POSITION(&m);
            if (m.atEnd != 0) {
                tracker->flags |= 1;
            } else {
                tracker->flags &= ~1;
            }
        }
    }
}

#endif
