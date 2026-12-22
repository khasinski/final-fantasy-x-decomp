#include "p7_overlay.h"

/* F3 TU rank 82. */

void *effect_target_get_handle(int idx)
{
    P7Targets *t = &D_01B005A0;

    if (idx == -1) {
        return t->handle;
    }
    return t->handles[t->list[idx]];
}

void *effect_target_get_weapon_handle(int idx, int a1)
{
    return MsGetWeaponHandle(effect_target_get_chr_id(idx), a1);
}
