/* Shared 09053-family helper (TU rank 180, 225 containers): copy 16-byte vector from global. */
#include "effect_vector_copy.h"
#include "p7_overlay.h"

extern u_long128 D_01B05F00;

void effect_get_saved_back_color(u_long128 *out)
{
    copyEffectVector(out, &D_01B05F00);
}
