#include "common.h"
#include "externs.h"

typedef struct {
    int active;
    u8 pad04[0x30];
    int remaining;
    u8 pad38[0x4C];
    float alpha;
    u8 pad88[0x38];
} Particle_09395;

typedef struct {
    int count;
    Particle_09395 *items;
} Pool;

extern int D_01B00F58, D_01B00F60[3], D_01B011F8;
extern float D_01B01020[3][4], D_01B00748[17];
extern Pool D_01B00EE0;
extern int D_01B009B4;
extern void mega_death_wisp_spawn(Pool *, void *, float *);
extern void anim_particle_pool_update(Pool *);
extern int anim_particle_pool_draw(Pool *, void *, int, float);

int mega_death_wisp_pool_update(Pool *pool)
{
    int i;
    Particle_09395 *particle;
    {
        int *enabled;
        float (*position)[4];
        int *first_target = D_01B00F60;

        position = D_01B01020;
        i = 0;
        enabled = first_target;
        do {
            if (D_01B00F58 - 1 < i) {
                return 1;
            }
            i++;
            if (*enabled++) {
                if (D_01B011F8 % 5 == 0) {
                    __asm__("" : : : "$2"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    mega_death_wisp_spawn(&D_01B00EE0, D_01B00E90, *position);
                }
            }
            position++;
        } while (i < 3);
    }

    particle = pool->items;
    for (i = 0; i < pool->count; i++, particle++) {
        if (particle->active) {
            particle->alpha = D_01B00748[16 - particle->remaining];
        }
    }
    anim_particle_pool_update(&D_01B00EE0);
    {
        int packet = D_01B009B4;
        D_01B009B4 = anim_particle_pool_draw(&D_01B00EE0, D_01B00EA0, packet, 0.0f);
    }
    return 1;
}
