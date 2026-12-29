#include "effect_api.h"
/* Shared 09285-family index getter (28 B, 5 containers). */


int effect_get_caster_chr_id(void)
{
    int r = effect_target_get_chr_id(-1);
    return r;
}
