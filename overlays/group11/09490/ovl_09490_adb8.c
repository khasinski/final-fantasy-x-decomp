#include "common.h"

extern s32 g_active_particle_count;

s32 animated_particle_pool_get_active_count(void) {
    return g_active_particle_count;
}
