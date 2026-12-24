#include "effect_character.h"
#include "ovl_resident.h"
#include "externs.h"

extern EgoChr g_caster_ego_chr;

int ixion_thors_hammer_cleanup(void)
{
    void *a[2];

    a[0] = &g_caster_ego_chr;
    EgoChr_detach_thunk(&a[0]);
    a[1] = &g_caster_ego_chr;
    EgoChr_restore_thunk(&a[1]);
    yiSetDrawMask(yiGetDrawMask() | 4);
    return 0;
}
