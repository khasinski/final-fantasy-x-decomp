#include "shared/script/opus/mesh_draw.h"

void opus_tri_fade_pool_update(P3FadePool *pool)
{
    P3FadeEnt *e = pool->ent;
    int i;

    for (i = 0; i < pool->n; i++, e++) {
        if (e->faceIndex >= 0) {
            e->age++;
            if (e->age < 0x20) {
                e->alpha = (0x20 - e->age) << 7;
            } else {
                pool->map[e->faceIndex] = -2;
                e->faceIndex = -1;
            }
        }
    }
}
