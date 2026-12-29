#ifndef OVL_09382_EXTERNS_H
#define OVL_09382_EXTERNS_H

#include "shared/battle/effect_types.h"

/* Pooled P8 particle object entry (0x140 bytes). */
typedef struct P8PObjPoolItem {
    P8PObj obj;
    int used;
    u8 pad134[0x0C];
} P8PObjPoolItem;

/* Shared extern declarations for overlay container 09382. */
extern P8PObjPoolItem *g_particle_obj_pool;
extern int g_particle_obj_next_index;
extern int g_particle_obj_pool_size;

#endif /* OVL_09382_EXTERNS_H */
