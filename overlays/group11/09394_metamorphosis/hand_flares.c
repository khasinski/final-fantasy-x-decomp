#include "common.h"
#include "shell_resources.h"

void metamorphosis2_hand_flares_start(void)
{
    Metamorphosis2Work *s1 = g_scene_work;
    P8PppMgr *s0 = &g_particle_mgr;
    P8PObj *s2 = &s1->parts[6];

    particle_mgr_start(s0, s2, 5, 0.19f, 0, 0, 0);
    effect_target_get_bone_pos(-1, 0x17, 0, s2->trans.f);
    s2->rot.v.y = s1->casterYaw;

    s2 = &s1->parts[7];
    particle_mgr_start(s0, s2, 5, 0.19f, 0, 0, 0);
    effect_target_get_bone_pos(-1, 0x1A, 0, s2->trans.f);
    s2->rot.v.y = s1->casterYaw;
}

void metamorphosis2_restore_lights_start(void)
{
    Metamorphosis2Work *s1 = g_scene_work;
    LightMgr *s0 = &s1->lightMgr;

    effect_light_mgr_set_dir(s0, 0, s0->orig_angles[0], 30);
    effect_light_mgr_set_dir(s0, 1, s0->orig_angles[1], 30);
    effect_light_mgr_set_dir(s0, 2, s0->orig_angles[2], 30);
    effect_light_mgr_set_color(s0, 0, s0->orig_col[0], 30);
    effect_light_mgr_set_color(s0, 1, s0->orig_col[1], 30);
    effect_light_mgr_set_color(s0, 2, s0->orig_col[2], 30);
    effect_light_mgr_set_color(s0, 3, s0->orig_col[3], 30);
    effect_screen_fade_gray_start(&s1->fades[1], 0.5f, 1.0f, 30, 0);
}
