/* Overlay 9250: particle and scene helpers. */
#include "looping_particle.h"
#include "timed_effect.h"


int particle_step_pobject_alive(Slot80 *p)
{
    return RunPart(p);
}
