#include "shared/particle/particle_pool.h"

void particle_obj_pool_init(P8PObjPoolItem *pool, int count) {
    int i;

    g_particle_obj_pool = pool;
    for (i = 0; i < count; i++, pool++) {
        pool->used = 0;
    }
    g_particle_obj_next_index = 0;
    g_particle_obj_pool_size = count;
}
