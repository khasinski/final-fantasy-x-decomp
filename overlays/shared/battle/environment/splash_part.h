#ifndef OVERLAYS_SPLASH_PART_H
#define OVERLAYS_SPLASH_PART_H

#include "shared/particle/looping_particle.h"

extern HeapCfg *g_particle_cfg;

/* Starts one particle of the effect file at the origin; the update sets its place.
 * The caller has selected g_particle_heap_mgr: the order of the original code needs it outside of this function. */
static inline void start_splash_part(Slot80 *part, int index, float scale)
{
    _pppStartPart(part, 0x1000, PARTICLE_PART(g_particle_cfg->parts, index), 1);
    part->pose.position.x = 0.0f;
    part->pose.position.y = 0.0f;
    part->pose.position.z = 0.0f;
    part->pose.position.w = 1.0f;
    part->pose.angles[0] = 0;
    part->pose.angles[1] = 0;
    part->pose.angles[2] = 0;
    part->pose.angles[3] = 1;
    part->pose.scale[2] = part->pose.scale[1] = part->pose.scale[0] = scale;
    part->pose.scale[3] = 1.0f;
}

#endif
