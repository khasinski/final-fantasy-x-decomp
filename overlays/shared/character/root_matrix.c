#include "shared/target/effect_targets.h"

/* F3 TU rank 153. */

void effect_target_get_root_mtx(int idx, void *m)
{
    Ch_GetRootGlobalMatrix(effect_target_get_handle(idx), m);
}
