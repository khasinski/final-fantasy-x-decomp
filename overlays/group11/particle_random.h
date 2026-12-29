#ifndef FFX_PARTICLE_RANDOM_H
#define FFX_PARTICLE_RANDOM_H

#include "shared/draw/vu0_overlay.h"

/* DEBT(ORDER): Keep the VU read and FPU transfer together.
 * VU0_RAND_UNIT leaves the transfer to the scheduler. */
#define PARTICLE_RANDOM_FLOAT(out) \
    OVL_RANDOM_FLOAT(out)

#endif
