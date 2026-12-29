#include "shared/particle/particle_pool.h"

P8PObjPoolItem *particle_obj_pool_alloc(void) {
    int i;
    int idx = g_particle_obj_next_index;

    for (i = 0; i < g_particle_obj_pool_size; i++) {
        P8PObjPoolItem *it = &g_particle_obj_pool[idx];

        idx++;
        if (idx >= g_particle_obj_pool_size) {
            idx = 0;
        }
        if (it->used == 0) {
            it->used = 1;
            g_particle_obj_next_index = idx;
            return it;
        }
        if ((it->obj.flags & 0x8000) == 0) {
            g_particle_obj_next_index = idx;
            return it;
        }
    }
    return 0;
}
