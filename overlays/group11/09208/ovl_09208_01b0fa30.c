#include "common.h"
#include "externs.h"
#include "ego_init.h"

extern u8 g_caster_ego_chr[];

int thors_hammer_cleanup(void)
{
    void *p0;
    void *p1;

    p0 = g_caster_ego_chr;
    EgoChr_detach_thunk(&p0);
    p1 = g_caster_ego_chr;
    EgoChr_restore_thunk(&p1);
    return 0;
}
