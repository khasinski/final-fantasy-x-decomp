#include "common.h"

extern void *effect_target_get_handle(s32);
extern void Ch_ClothReset(void *);

void effect_target_cloth_reset_with_norm(s32 target) {
    Ch_ClothReset(effect_target_get_handle(target));
}
