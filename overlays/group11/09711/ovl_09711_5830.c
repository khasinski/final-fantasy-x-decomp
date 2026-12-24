#include "common.h"

typedef struct RingEnt_09711_5830 {
    u_long128 v0;      /* 0x00 */
    u_long128 v1;      /* 0x10 */
    void *tex;         /* 0x20 */
    int a24;           /* 0x24 */
    int a28;           /* 0x28 */
    int a2c;           /* 0x2C */
    int a30;           /* 0x30 */
    float f34;         /* 0x34 */
    u8 pad38[8];
} RingEnt_09711_5830;             /* 0x40 */

extern RingEnt_09711_5830 g_line_trail_pool[512];
extern int g_line_trail_next_index;
extern int g_line_trail_wrap_index;

static inline RingEnt_09711_5830 *alloc_ring(void)
{
    RingEnt_09711_5830 *e = &g_line_trail_pool[g_line_trail_next_index];
    g_line_trail_next_index++;
    if (g_line_trail_next_index >= 512) {
        g_line_trail_next_index = g_line_trail_wrap_index;
    }
    return e;
}

RingEnt_09711_5830 *scene_line_trail_pool_add(u_long128 *end_pos, u_long128 *start_pos, int duration, u8 *hdr, int color, int count, float scale)
{
    RingEnt_09711_5830 *e = alloc_ring();
    u_long128 end = *end_pos;
    int off = *(s16 *)(hdr + 16);

    e->v0 = end;
    e->a24 = count;
    e->tex = hdr + off;
    e->v1 = *start_pos;
    e->a2c = duration;
    e->f34 = scale;
    e->a30 = color;
    e->a28 = 0;
    return e;
}
