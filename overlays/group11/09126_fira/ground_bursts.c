#include "shared/battle/resident_api.h"
#include "scene_globals.h"

void fira_multi_task(EgoTaskCall *task)
{
    ModelLight *light = &g_bg_light;
    FiraScene *scene = task->context;
    float t;

    t = scene->elapsed + (1.0f / 30.0f);
    scene->elapsed = t;
    switch (scene->state) {
    case 0:
        if (t >= 0.25f) {
            ego_vec_init(&scene->positions[1], &g_scene_root);
            ego_chr_get_optpos17_grounded(&g_target_ego_chr, &scene->positions[1].v, 1);
            scene->positions[1].v.y -= 0.2f;
            ego_vec_init(&scene->scales[1], &g_scene_root);
            scene->scales[1].v.x = 1.0f;
            scene->scales[1].v.y = 1.0f;
            scene->scales[1].v.z = 1.0f;
            scene->scales[1].v.w = 1.0f;
            ego_std_mat_init(&scene->transforms[1], &g_scene_root, &g_root_mat,
                             &scene->positions[1], &g_target_ang, &scene->scales[1]);
            ego_part_init(&scene->particles[1], &g_effect_root, &scene->transforms[1],
                          g_particle_cfg, &g_particle_heap_mgr, 0);
            MsSetDamage(g_caster_id, -5, 0);
            scene->state++;
        }
        break;
    case 1:
        if (t >= 1.0f) {
            light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = 1.0f;
            light->color[0] = light->color[1] = light->color[2] = 1.0f;
            ego_bg_val_start_fade_with_threshold(light, 0, 0.05f, 1.0f);
            ego_task_unlink(task->task);
        }
        break;
    }
}
