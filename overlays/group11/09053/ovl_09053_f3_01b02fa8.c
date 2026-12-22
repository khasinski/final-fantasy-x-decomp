#include "p7_overlay.h"

/* F3 TU rank 156. */

void effect_target_set_org_mtx_scale(int idx, float f)
{
    Ch_SetOrgMatrixScale(effect_target_get_handle(idx), f);
}
