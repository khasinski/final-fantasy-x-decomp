#include "shared/script/opus/lists_draw.h"
#include "shared/draw/orbit_particles.h"

void opus_orbit_particles_init(OpusOrbitPool *list, u32 n)
{
    OpusOrbitParticle *s;
    u32 i;

    list->count = n;
    list->head = 0;
    s = list->particles;
    for (i = 0; i < n; i++) {
        s->frames = 0;
        s++;
    }
}
