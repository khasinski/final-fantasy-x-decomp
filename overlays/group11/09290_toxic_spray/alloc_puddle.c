#include "shared/battle/effect_types.h"

extern P8PObj g_puddle_particles[];
extern s8 g_puddle_slot_used[12];

P8PObj *toxic_spray_puddle_alloc(void)
{
    int i;
    for (i = 0; i < 12; i++) {
        if (g_puddle_slot_used[i] == 0) {
            g_puddle_slot_used[i] = 1;
            return &g_puddle_particles[i];
        }
    }
    return 0;
}
