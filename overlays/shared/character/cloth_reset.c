#include "shared/target/effect_targets.h"

/* F3 TU rank 197. */

#ifdef FFX_EFFECT_CLOTH_RESET
void Ch_ClothReset(struct Chr *);
#endif

void effect_target_cloth_reset(int idx)
{
#ifdef FFX_EFFECT_CLOTH_RESET
    Ch_ClothReset(effect_target_get_handle(idx));
#else
    Ch_ClothReset2(effect_target_get_handle(idx));
#endif
}
