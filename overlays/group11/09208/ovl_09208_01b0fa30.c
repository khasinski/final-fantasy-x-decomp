#include "common.h"

extern u8 g_caster_ego_chr[];
extern void EgoChr_detach_thunk(void *);
extern void EgoChr_restore_thunk(void *);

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
