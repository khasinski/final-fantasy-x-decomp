#include "shared/ego/effect_scheduler.h"

/* F2 TU rank 180: destroy a EgoNdPart. Compiled with -O0. */

void ego_obj_send_target(EgoPartRef *a);

void ego_obj_send(register EgoNdPart *obj)
{
    EgoPartRef ref;

    ref.obj = obj;
    ego_obj_send_target(&ref);
}
