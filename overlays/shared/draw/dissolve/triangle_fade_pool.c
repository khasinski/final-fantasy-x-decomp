#include "shared/script/opus/mesh_draw.h"

u32 opus_tri_fade_pool_size(void *res, int n)
{
    /* header 0x30 + entries + s16 map, rounded up to 16 */
    return (n * sizeof(P3FadeEnt) + op_mdc_triangle_count(res) * sizeof(s16) + 0x3F) & ~0xF;
}

void opus_tri_fade_pool_init(P3FadePool *pool, void *res, void *matrix, int n)
{
    P3FadeEnt *e;
    s16 *map;
    int i;
    int cnt;

    pool->n = n;
    pool->nextSlot = 0;
    pool->nmap = op_mdc_triangle_count(res);
    e = pool->ent;
    for (i = 0; i < n; i++) {
        e->faceIndex = -1;
        e++;
    }
    map = (s16 *)e;
    pool->map = map;
    cnt = op_mdc_triangle_count(res);
    for (i = 0; i < cnt; i++) {
        *map++ = -1;
    }
    op_md_list_bounds(res, matrix, pool->min, pool->max);
}
