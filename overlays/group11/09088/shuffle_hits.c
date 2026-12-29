#include "shared/target/target_list_scene.h"
#include "shared/battle/resident_api.h"

extern TargetDamage g_target_damage[];

s32 effect_targets_shuffle_hit_order(s8 *out)
{
    s32 cnt[8];
    s8 pool[0x100];
    s32 total = g_targets.totalHits;
    s32 n_targets = g_targets.count;
    s32 j;
    s32 i;

    if (n_targets >= 2) {
        for (i = 0; i < n_targets; i++) {
            TargetDamage *src = &g_target_damage[i];
            cnt[i] = src->hits;
        }

        for (i = 0; i < total; i++) {
            s32 n = 0;
            s8 pick;
            for (j = 0; j < n_targets; j++) {
                s32 k;
                for (k = 0; k < cnt[j]; k++) {
                    pool[n++] = j;
                }
            }
            pick = pool[MsRnd() % n];
            out[i] = pick;
            cnt[pick]--;
        }
    } else {
        for (i = 0; i < total; i++) {
            out[i] = 0;
        }
    }

    return total;
}
