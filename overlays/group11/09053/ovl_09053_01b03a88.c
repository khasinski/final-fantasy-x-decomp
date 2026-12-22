/* Shared 09053-family helper (TU rank 297, 225 containers): copy 16-byte vector. */
#include "effect_vector_copy.h"
#include "p7_overlay.h"

void effect_vec_copy(u_long128 *dst, u_long128 *src)
{
    copyEffectVector(dst, src);
}
