#include "scene.h"
#include "shared/particle/particle_config.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"

extern SparkDeathWork *g_scene_work;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;


void spark_death_hide_target_cb(P8PObj *obj);

void spark_death_ambient_sparks_task(P8Task *task)
{
    float pos[4];

    if (--task->arg.value <= 0) {
        effect_task_free(task);
    }
    if ((task->arg.value & 1) == 0) {
        AnimatedParticleSlot *particle = animated_particle_pool_alloc();
        if (particle != 0) {
            ShapePlayer *player = &particle->animation;
            effect_target_get_pos(-1, pos, 3);
            shape_player_init(player, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
            particle->pos[0] = pos[0] + op_random(35.0f);
            particle->pos[1] = pos[1] - op_random_p(50.0f) - 8.0f;
            particle->pos[2] = pos[2] + op_random(35.0f);
            particle->pos[3] = 1.0f;
            particle->acceleration[0] = 0.0f;
            particle->acceleration[1] = 0.0f;
            particle->acceleration[2] = 0.0f;
            particle->accelerationScale = 1.0f;
            particle->velocity[0] = 0.0f;
            particle->velocity[1] = 0.0f;
            particle->velocity[2] = 0.0f;
            particle->angle = op_random(3.1415927410125732f);
            particle->baseScale = (op_random_p(1.0f) + 1.0f) * 0.17f;
            particle->colorDuration = 0;
            particle->life = -1;
        }
    }
}

void spark_death_brighten_target(void)
{
    effect_target_set_shade_color(-1, 2.0f, 2.0f, 2.0f, 0x10);
}

void spark_death_fade_out_cb(P8PObj *particle)
{
    effect_target_set_transparent(-1, 0.0f, 0x1E);
    particle->trigger = 0x5A;
    particle->on_frame = spark_death_hide_target_cb;
}

void spark_death_hide_target_cb(P8PObj *obj)
{
    effect_target_set_visible(-1, 0);
}

void spark_death_flash_start(void)
{
    ColorTrack *flash = &g_scene_work->flash;

    effect_color_flash_start(flash, 0x10);
    flash->start[3] = 0x80;
    flash->start[2] = 0x80;
    flash->start[1] = 0x80;
    flash->start[0] = 0x80;
    flash->end[3] = 0;
    flash->end[2] = 0;
    flash->end[1] = 0;
    flash->end[0] = 0;
    flash->delay = 0;
    flash->hold = 0;
    flash->blend = 0x48;
    flash->fix = 0;
}
