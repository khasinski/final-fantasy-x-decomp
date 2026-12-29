/* Shared P6 -O0 helper (580 instances): 2-arg forwarding thunk. */
#include "shared/ego/effect_scheduler.h"

extern void ego_mtx_rot(void *matrix, void *rotation);

void ego_mtx_rot_thunk(void *matrix, void *rotation)
{
    ego_mtx_rot(matrix, rotation);
}
