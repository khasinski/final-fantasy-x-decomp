#include "ego_runtime.h"

/* F2 TU rank 187: forwarding wrapper. Compiled with -O0. */

void ego_forward_target(void *msg);

void ego_forward_method(register void *msg)
{
    ego_forward_target(msg);
}
