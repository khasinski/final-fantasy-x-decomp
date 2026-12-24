#include "externs.h"
typedef struct {
    unsigned char pad0[0x124];
    unsigned short flags;
    unsigned char pad126[0x0A];
    int used;
    unsigned char pad134[0x0C];
} OvlPoolItem_09382_4530;

extern OvlPoolItem_09382_4530 *g_particle_obj_pool;

void particle_obj_pool_init(OvlPoolItem_09382_4530 *pool, int count) {
    int i;

    g_particle_obj_pool = pool;
    for (i = 0; i < count; i++, pool++) {
        pool->used = 0;
    }
    g_particle_obj_next_index = 0;
    g_particle_obj_pool_size = count;
}
