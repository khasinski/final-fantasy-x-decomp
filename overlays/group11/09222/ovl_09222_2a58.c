#include "common.h"

#include "ovl_msg_types.h"
extern u8 g_target_ego_chr[];

extern void EgoChr_restore_thunk(Arg4 *);

int seed_cannon_cleanup(void)
{
    Arg4 a0;
    Arg4 a1;
    u8 *s0 = g_target_ego_chr;

    a0.p00 = s0;
    EgoChr_restore_thunk(&a0);
    a1.p00 = s0 - 0xA0;
    EgoChr_restore_thunk(&a1);
    return 0;
}
