#include "effect_targets.h"

/* F3 TU rank 82. */

void *effect_target_get_handle(int idx)
{
    P7Targets *t = &g_targets;

    if (idx == -1) {
        return t->handle;
    }
    return (void *)t->handles[t->list[idx]];
}

void *effect_target_get_weapon_handle(int idx, int slot)
{
    return MsGetWeaponHandle(effect_target_get_chr_id(idx), slot);
}
