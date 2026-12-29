#include "shared/target/effect_targets.h"

/* F3 TU rank 13, first function. The next function (func_01B02028, average of the battle-list
 * positions) uses VU0 macro instructions (lqc2/vadd/vdiv) and stays out; the rest of the TU is
 * target_motion.c. */

int effect_targets_get_focus_pos(float *out)
{
    int v = MsGetBattleScene();
    int idx = -1;
    int *p = g_single_target_focus_scenes;
    int n = 0;
    int i;

    while (*p != -1) {
        if (*p == v) {
            idx = n;
            break;
        }
        p++;
        n++;
    }
    if (idx < 0) {
        effect_targets_get_center_pos(out);
        return 0;
    }
    if (idx == 0) {
        for (i = 0; i < g_targets.count; i++) {
            if (effect_target_get_model_id(i) == 4228) {
                effect_target_get_pos(i, out, 4);
                return i;
            }
        }
    }
    effect_target_get_pos(0, out, 4);
    return 0;
}
