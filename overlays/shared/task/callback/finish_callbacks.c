/* Finish this frame's effect callbacks. Shared by five containers. */
#include "shared/script/rcef/rcef_overlay.h"

int rcef_ovl_fini(void)
{
    rcefMainFini(&g_RcefMainCtx);
    return 0;
}
