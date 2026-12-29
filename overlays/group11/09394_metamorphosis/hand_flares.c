#include "common.h"
#include "shell_resources.h"

void metamorphosis2_hand_flares_start(void)
{
    Metamorphosis2Work *work = g_scene_work;
    P8PppMgr *particles = &g_particle_mgr;
    P8PObj *particle = &work->parts[6];

    particle_mgr_start(particles, particle, 5, 0.19f, 0, 0, 0);
    effect_target_get_bone_pos(-1, 0x17, 0, particle->trans.f);
    particle->rot.v.y = work->casterYaw;

    particle = &work->parts[7];
    particle_mgr_start(particles, particle, 5, 0.19f, 0, 0, 0);
    effect_target_get_bone_pos(-1, 0x1A, 0, particle->trans.f);
    particle->rot.v.y = work->casterYaw;
}

void metamorphosis2_restore_lights_start(void)
{
    Metamorphosis2Work *work = g_scene_work;
    LightMgr *lights = &work->lightMgr;

    effect_light_mgr_set_dir(lights, 0, lights->orig_angles[0], 30);
    effect_light_mgr_set_dir(lights, 1, lights->orig_angles[1], 30);
    effect_light_mgr_set_dir(lights, 2, lights->orig_angles[2], 30);
    effect_light_mgr_set_color(lights, 0, lights->orig_col[0], 30);
    effect_light_mgr_set_color(lights, 1, lights->orig_col[1], 30);
    effect_light_mgr_set_color(lights, 2, lights->orig_col[2], 30);
    effect_light_mgr_set_color(lights, 3, lights->orig_col[3], 30);
    effect_screen_fade_gray_start(&work->fades[1], 0.5f, 1.0f, 30, 0);
}
