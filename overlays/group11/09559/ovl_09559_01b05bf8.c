#include "common.h"

typedef struct RingEnt_09559_01b05bf8 {
    u_long128 v0;      /* 0x00 */
    u_long128 v1;      /* 0x10 */
    void *tex;         /* 0x20 */
    int a24;           /* 0x24 */
    int a28;           /* 0x28 */
    int a2c;           /* 0x2C */
    int a30;           /* 0x30 */
    float f34;         /* 0x34 */
    u8 pad38[8];
} RingEnt_09559_01b05bf8;             /* 0x40 */

extern RingEnt_09559_01b05bf8 g_line_trail_pool[512];
extern int g_line_trail_next_index;
extern int g_line_trail_wrap_index;

static inline RingEnt_09559_01b05bf8 *alloc_ring(void)
{
    RingEnt_09559_01b05bf8 *e = &g_line_trail_pool[g_line_trail_next_index];
    g_line_trail_next_index++;
    if (g_line_trail_next_index >= 512) {
        g_line_trail_next_index = g_line_trail_wrap_index;
    }
    return e;
}

RingEnt_09559_01b05bf8 *scene_line_trail_pool_add(u_long128 *v0, u_long128 *v1, int a2, u8 *hdr, int a4, int a5, float f0)
{
    RingEnt_09559_01b05bf8 *e = alloc_ring();
    void *tex = hdr + *(s16 *)(hdr + 16);

    e->v0 = *v0;
    e->a24 = a5;
    e->tex = tex;
    e->v1 = *v1;
    e->a2c = a2;
    e->f34 = f0;
    e->a30 = a4;
    e->a28 = 0;
    return e;
}
