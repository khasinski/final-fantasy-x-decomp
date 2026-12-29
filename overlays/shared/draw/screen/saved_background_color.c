/* Shared 09053-family helper (TU rank 180, 225 containers): copy 16-byte vector from global. */
#include "shared/math/effect_vector_copy.h"
#include "shared/target/effect_targets.h"

extern u_long128 g_saved_back_color;

void effect_get_saved_back_color(u_long128 *out)
{
    copyEffectVector(out, &g_saved_back_color);
}
