#include "externs.h"
typedef struct {
    unsigned char pad0[0x124];
    unsigned short flags;
    unsigned char pad126[0x0A];
    int used;
    unsigned char pad134[0x0C];
} OvlPoolItem_09382_4580;

extern OvlPoolItem_09382_4580 *g_particle_obj_pool;

OvlPoolItem_09382_4580 *particle_obj_pool_alloc(void) {
    int i;
    int idx = g_particle_obj_next_index;

    for (i = 0; i < g_particle_obj_pool_size; i++) {
        OvlPoolItem_09382_4580 *it = &g_particle_obj_pool[idx];

        idx++;
        if (idx >= g_particle_obj_pool_size) {
            idx = 0;
        }
        if (it->used == 0) {
            it->used = 1;
            g_particle_obj_next_index = idx;
            return it;
        }
        if ((it->flags & 0x8000) == 0) {
            g_particle_obj_next_index = idx;
            return it;
        }
    }
    return 0;
}
