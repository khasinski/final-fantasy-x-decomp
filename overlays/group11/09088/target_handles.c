#include "shared/target/target_list_scene.h"

extern u8 *g_target_ids;
u8 *MsGetTargetSortList(int, int *, int);

void effect_targets_sort_list(int a, int b)
{
    SceneTargets *p = &g_targets;
    p->order = MsGetTargetSortList(a, &p->count, b);
}

int effect_target_get_chr_id(int i)
{
    int result;
    if (i == -1) {
        result = g_targets.caster;
    } else {
        result = g_target_ids[i];
    }
    return result;
}

struct Chr *effect_target_get_handle(int i)
{
    SceneTargets *p = &g_targets;
    if (i == -1) {
        return p->casterObj;
    }
    return p->byId.objects[p->order[i]];
}
