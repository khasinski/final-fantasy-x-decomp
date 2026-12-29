#include "shared/target/effect_targets.h"

/* F3 TU rank 138. */

void effect_get_map_center(float *out)
{
    MsGetMapCenter(out);
    out[3] = 1.0f;
}
