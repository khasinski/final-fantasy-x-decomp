#ifndef OVL_09421_POLLEN_H
#define OVL_09421_POLLEN_H

#include "ffx/types.h"
#include "shared/battle/effect_types.h"

/* Particle on a target, and the cloud of spores that rises from it. */
typedef struct {
    P8PObj object;
    float cloudPosition[4];     /* 0x130 */
    int cloudDelay;             /* 0x140; frames before the first spore */
    int cloudFrames;            /* 0x144; one spore a frame while it counts down */
} PollenTarget; /* 0x150 */

extern P8PppMgr g_ovl_mgr;

extern ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);

#endif
