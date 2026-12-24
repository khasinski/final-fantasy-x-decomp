#include "total_annihilation.h"

void total_annihilation_bolt_volley_start(BoltVolley *w, EgoChr *caster, EgoTgts *targets, EgoVec *position)
{
    int i;

    ego_task_init(&w->task, total_annihilation_bolt_volley_task, w);
    ego_task_push_back(&g_task_tag, &w->task);

    ego_ivec_init(&w->rotation, &g_scene_root);
    ego_chr_get_yaw16(caster, &w->rotation.v);
    ego_std_mat_init(&w->mat, &g_scene_root, &g_root_mat, position, &w->rotation, &g_ego_unit_scale);
    for (i = 0; i < 2; i++) {
        ego_vec_init(&w->sidePos[i], &g_scene_root);
        w->sidePos[i].v.x = g_bolt_side_offset_x[i];
        w->sidePos[i].v.y = -33.0f;
        w->sidePos[i].v.z = 0.0f;
        w->sidePos[i].v.w = 1.0f;
        ego_ivec_init(&w->sideRot[i], &g_scene_root);
        w->sideRot[i].v.x = -0x700;
        w->sideRot[i].v.y = 0;
        w->sideRot[i].v.z = g_bolt_side_roll[i];
        ego_vec_init(&w->sideScale[i], &g_scene_root);
        w->sideScale[i].v.x = 1.0f;
        w->sideScale[i].v.y = 1.0f;
        w->sideScale[i].v.z = 1.0f;
        w->sideScale[i].v.w = 0.22f;
        ego_std_mat_init(&w->sideMat[i], &g_scene_root, &w->mat, &w->sidePos[i], &w->sideRot[i], &w->sideScale[i]);
        ego_part_init(&w->sidePart[i], &g_effect_root, &w->sideMat[i], g_particle_cfg, &g_particle_heap_mgr, 4);
    }
    for (i = 0; i < 8; i++) {
        w->bolts[i].state = 0x2000;
    }
    w->targets = targets;
    w->caster = caster;
    w->wait = 20;
    w->sequence = 0;
    w->state = 0;
}
