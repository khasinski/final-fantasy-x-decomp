#include "scene.h"

extern u8 *D_01B00628;
u8 *MsGetTargetSortList(int, int *, int);

void effect_targets_sort_list(int a, int b)
{
    SceneTargets *p = &D_01B00620;
    p->order = MsGetTargetSortList(a, &p->count, b);
}

int effect_target_get_chr_id(int i)
{
    int result;
    if (i == -1) {
        result = D_01B00620.caster;
    } else {
        result = D_01B00628[i];
    }
    return result;
}

struct Chr *effect_target_get_handle(int i)
{
    SceneTargets *p = &D_01B00620;
    if (i == -1) {
        return p->casterObj;
    }
    return p->byId.objects[p->order[i]];
}
