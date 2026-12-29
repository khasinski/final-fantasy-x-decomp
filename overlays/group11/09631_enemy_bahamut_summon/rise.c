#include "scene_work.h"

void bahamut_summon_rise_step(void)
{
    DarkBahamutWork *scene = g_scene_work;
    scene->position[1] -= 15.0f;
}

void bahamut_summon_decel_rise_step(void)
{
    DarkBahamutWork *scene = g_scene_work;
    float speed = scene->velocity[1] - scene->target[1];

    scene->velocity[1] = speed;
    scene->position[1] -= speed;
}

void bahamut_summon_fade_wing_trails(void)
{
    g_scene_work->set.enabled = 0;
}
