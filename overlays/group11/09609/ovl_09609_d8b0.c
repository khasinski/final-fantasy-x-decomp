#include "p8_types.h"

typedef struct {
    u8 pad00[0x40];
    float f40;
    u8 pad44[0x4];
    int w48;
    u8 pad4c[0x8];
    int w54;
    int w58;
    u8 pad5c[0x4];
    int w60;
    u32 w64;
    u32 w68;
    int active;
    short h70;
    u8 pad72[0xE];
} PoolSlot_09609_d8b0;

extern PoolSlot_09609_d8b0 *g_pool;
extern int g_animated_particle_next_index;
extern int g_pool_max;
extern int g_pool_cnt;

extern P8Task *effect_task_alloc(P8TaskFn);
extern void effect_task_enqueue(P8Task *);
extern void animated_particle_pool_update(P8Task *);

void *animated_particle_pool_init(PoolSlot_09609_d8b0 *buf, int count)
{
    int i;
    P8Task *task;

    g_pool = buf;
    for (i = 0; i < count; i++, buf++) {
        buf->active = 0;
    }
    g_animated_particle_next_index = 0;
    g_pool_max = count;
    g_pool_cnt = 0;
    task = effect_task_alloc(animated_particle_pool_update);
    effect_task_enqueue(task);
    return task;
}
