/* Overlay 09142: optional callbacks and particle cleanup. */
#include "shared/looping_particle.h"

int particle_free_pobject_done(Slot80 *p)
{
    return FreePart(p);
}
