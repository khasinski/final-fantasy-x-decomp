#ifndef FFX_09314_SCENE_H
#define FFX_09314_SCENE_H

#include "shared/battle/effect_types.h"

/* Per-target hit spark emitter state of Mana Beam (09314). */
typedef struct {
    s32 targetIndex;
    s32 framesLeft;
} ManaBeamHitEmitter;

#endif
