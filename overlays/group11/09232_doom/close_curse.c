/* Overlay 09232: optional callbacks and particle cleanup. */
#include "shared/particle/looping_particle.h"

int particle_free_pobject_done(Slot80 *p)
{
    return FreePart(p);
}
