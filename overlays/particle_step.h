#ifndef FFX_OVERLAY_PARTICLE_STEP_H
#define FFX_OVERLAY_PARTICLE_STEP_H

#include "ffx/particle_step.h"
#include "ffx/types.h"

/* Particle step runtime prototypes shared by overlays. */
void pppSetMatrix(Slot80 *slot);
int _pppRunPart(Slot80 *slot, int flags);
void _pppAllFreePObject(Slot80 *slot);

#endif
