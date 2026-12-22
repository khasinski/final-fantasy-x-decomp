#ifndef FFX_OVERLAY_PARTICLE_STEP_H
#define FFX_OVERLAY_PARTICLE_STEP_H

#include "ffx/particle_step.h"
#include "ffx/types.h"

/* Overlay relocation names for pppSetMatrix, _pppRunPart and _pppAllFreePObject. */
void pppSetMatrix(Slot80 *slot);
int func_00267FA0(Slot80 *slot, int flags);
void _pppAllFreePObject(Slot80 *slot);

#endif
