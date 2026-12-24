#include "p8_types.h"
/* 09286 particle pool init & alloc (288 B, 2 funcs). */

typedef struct {
    u8 pad00[0x40];
    u32 w40;
    u32 w44;
    u32 w48;
    int active;
    s16 h50;
    u8 pad52[0x0E];
} OvlPoolPart_09286_55e8;

extern OvlPoolPart_09286_55e8 *g_simple_particle_pool;
extern int g_simple_particle_next_index;
extern int g_simple_particle_pool_size;
extern int g_part_unk;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void simple_particle_pool_update(P8Task *);

void *simple_particle_pool_init(OvlPoolPart_09286_55e8 *buf, int count)
{
#include "shared/pool_part_09286_body.inc.c"
}

OvlPoolPart_09286_55e8 *simple_particle_pool_alloc(void)
{
    int i;
    int idx = g_simple_particle_next_index;

    for (i = 0; i < g_simple_particle_pool_size; i++) {
        OvlPoolPart_09286_55e8 *p = &g_simple_particle_pool[idx];
        idx++;
        if (idx >= g_simple_particle_pool_size) {
            idx = 0;
        }
        if (!p->active) {
            p->active = 1;
            p->w44 = 0x80808080;
            p->w40 = 0;
            p->w48 = 0x80808080;
            g_simple_particle_next_index = idx;
            p->h50 = 0;
            return p;
        }
    }
    return 0;
}
