#include "shared/particle/effect_particle_api.h"

extern P8Dmg g_target_damage[]; /* == g_targets.dmg */

int MsRnd(void);

/* Fill out[0..total) with target slots, each slot drawn at random weighted by its
 * remaining damage amount. */
int effect_targets_pick_weighted_hits(s8 *out)
{
    int weight[8];
    s8 pool[256];
    int total = g_targets.total;
    int count = g_targets.count;
    int i, j, k, n, slot;

    if (count >= 2) {
        for (i = 0; i < count; i++) {
            P8Dmg *d = &g_target_damage[i];
            weight[i] = d->amount;
        }
        for (i = 0; i < total; i++) {
            n = 0;
            for (j = 0; j < count; j++) {
                for (k = 0; k < weight[j]; k++) {
                    pool[n++] = j;
                }
            }
            slot = pool[MsRnd() % n];
            out[i] = slot;
            weight[slot]--;
        }
    } else {
        for (i = 0; i < total; i++) {
            out[i] = 0;
        }
    }
    return total;
}
