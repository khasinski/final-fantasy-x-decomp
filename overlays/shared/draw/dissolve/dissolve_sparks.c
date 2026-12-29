/* EE Battle-Effect Overlay: group 0x11, file 09065 (shared by ~131 p4 overlays)
 * .text: 0x01B07030..0x01B07148 (2 functions, 280B incl. 4B align pad).
 */
#include "shared/draw/mesh/shard_types.h"
#include "vu0.h"
#include "dissolve_sparks.h"

void opus_dissolve_sparks_init(DissolveSparkRing *pool, u32 count)
{
    u32 i;
    DissolveSpark *it;

    pool->count = count;
    pool->cursor = 0;
    it = pool->particles;
    for (i = 0; i < pool->count; i++, it++) {
        MMI_ZERO_32(it);
        it->velocity.frame = 32;
        it->position.color.word = 0x80008080;
        it->position.color.channel[2] = op_irandom(64) + 64;
    }
}

void opus_dissolve_sparks_emit(DissolveSparkRing *pool, float *src, u_long128 *vel)
{
    DissolveSpark *it;
    u32 c;

    it = &pool->particles[pool->cursor % pool->count];
    op_xyz_scale(it->position.xyz, src, 16.0f);
    MMI_COPY_VEC_V0_MEM(&it->velocity, vel);
    c = pool->cursor;
    it->velocity.frame = 0;
    pool->cursor = c + 1;
}
