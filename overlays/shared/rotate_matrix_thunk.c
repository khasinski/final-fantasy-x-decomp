/* Shared P6 -O0 helper (580 instances): 2-arg forwarding thunk. */
#include "shared/ego/effect_scheduler.h"

extern void ego_mtx_rot(void *a0, void *a1);

void ego_mtx_rot_thunk(void *a0, void *a1)
{
    ego_mtx_rot(a0, a1);
}
