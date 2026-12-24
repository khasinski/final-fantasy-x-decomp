#include "color_track.h"
#include "p8_particle_setup.h"
#include "animated_particle_slot.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x14];
    int w14;
} Timer9360;

typedef struct {
    u8 pad000[0x100];
    void *p100;
    u8 pad104[0x18];
    int w11C;
} Part1270_9360;

extern ColorTrack *g_scene_work;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;

extern void effect_task_free(void *);
extern AnimatedParticleSlot *animated_particle_pool_alloc(void);
extern void effect_target_get_pos(int, float *, int);
extern void shape_player_init(ShapePlayer *, ShapeAnimation *);
extern void effect_target_set_shade_color(int, int, float, float, float);
extern void effect_target_set_transparent(int, int, float);
extern void effect_target_set_visible(int, int);
extern void effect_color_flash_start(void *, int);

void spark_death_hide_target_cb(void);

void spark_death_ambient_sparks_task(Timer9360 *a0)
{
    float pos[4];

    if (--a0->w14 <= 0) {
        effect_task_free(a0);
    }
    if ((a0->w14 & 1) == 0) {
        AnimatedParticleSlot *s1 = animated_particle_pool_alloc();
        if (s1 != 0) {
            ShapePlayer *s0 = &s1->animation;
            effect_target_get_pos(-1, pos, 3);
            shape_player_init(s0, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
            s1->pos[0] = pos[0] + op_random(35.0f);
            s1->pos[1] = pos[1] - op_random_p(50.0f) - 8.0f;
            s1->pos[2] = pos[2] + op_random(35.0f);
            s1->pos[3] = 1.0f;
            s1->acceleration[0] = 0.0f;
            s1->acceleration[1] = 0.0f;
            s1->acceleration[2] = 0.0f;
            s1->accelerationScale = 1.0f;
            s1->velocity[0] = 0.0f;
            s1->velocity[1] = 0.0f;
            s1->velocity[2] = 0.0f;
            s1->angle = op_random(3.1415927410125732f);
            s1->baseScale = (op_random_p(1.0f) + 1.0f) * 0.17f;
            s1->colorDuration = 0;
            s1->life = -1;
        }
    }
}

void spark_death_brighten_target(void)
{
    effect_target_set_shade_color(-1, 0x10, 2.0f, 2.0f, 2.0f);
}

void spark_death_fade_out_cb(Part1270_9360 *a0)
{
    effect_target_set_transparent(-1, 0x1E, 0.0f);
    a0->w11C = 0x5A;
    a0->p100 = spark_death_hide_target_cb;
}

void spark_death_hide_target_cb(void)
{
    effect_target_set_visible(-1, 0);
}

void spark_death_flash_start(void)
{
    ColorTrack *s0 = g_scene_work;

    effect_color_flash_start(s0, 0x10);
    s0->start[3] = 0x80;
    s0->start[2] = 0x80;
    s0->start[1] = 0x80;
    s0->start[0] = 0x80;
    s0->end[3] = 0;
    s0->end[2] = 0;
    s0->end[1] = 0;
    s0->end[0] = 0;
    s0->delay = 0;
    s0->hold = 0;
    s0->blend = 0x48;
    s0->fix = 0;
}
