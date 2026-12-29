#include "shared/ego/effect_scheduler.h"

/* F2 TU rank 179: forwarding message handler. Compiled with -O0. */

void ego_obj_detach_base(void *msg);

void ego_obj_detach(register void *msg)
{
    int ret;

    ego_obj_detach_base(msg);
    ret = 0;
}
