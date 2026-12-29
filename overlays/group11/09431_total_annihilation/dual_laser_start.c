#include "scene.h"
#include "shared/battle/resident_api.h"

void total_annihilation_dual_laser_start(DualLaser *w, EgoChr *caster, EgoFloat4 *position, EgoShake *shake,
                                         EgoTgts *targets)
{
    ego_task_init(&w->task, total_annihilation_dual_laser_task, w);
    ego_task_push_back(&g_task_tag, &w->task);

    ego_vec_init(&w->position, &g_scene_root);
    sceVu0CopyVector(&w->position.v, position);
    ego_ivec_init(&w->rotation, &g_scene_root);
    ego_chr_get_yaw16(caster, &w->rotation.v);
    ego_std_mat_init(&w->mat, &g_scene_root, &g_root_mat, &w->position, &w->rotation, &g_ego_unit_scale);

    ego_ivec_init(&w->turn, &g_scene_root);
    w->turn.v.x = 0;
    w->turn.v.y = 0x4000;
    w->turn.v.z = 0;
    ego_bone_mat_init(&w->bone, &g_scene_root, &g_root_pos, &w->turn, &g_ego_unit_scale);
    w->bone.bone = 111;
    w->bone.chr = caster->chr;

    total_annihilation_laser_start(&w->lasers[0], &w->mat, &w->bone);
    w->lasers[0].emitter.position.x = -60.0f;
    w->lasers[0].emitter.position.y = 0.0f;
    w->lasers[0].emitter.position.z = 30.0f;
    w->lasers[0].emitter.velocity.x = 20.0f;
    w->lasers[0].arc.origin.translation[0] = 9.5f;
    w->lasers[0].arc.origin.translation[1] = 1.0f;
    w->lasers[0].arc.origin.translation[2] = -10.5f;
    total_annihilation_laser_start(&w->lasers[1], &w->mat, &w->bone);
    w->lasers[1].emitter.position.x = -60.0f;
    w->lasers[1].emitter.position.y = 0.0f;
    w->lasers[1].emitter.position.z = -30.0f;
    w->lasers[1].emitter.velocity.x = 20.0f;
    w->lasers[1].arc.origin.translation[0] = -9.5f;
    w->lasers[1].arc.origin.translation[1] = 1.0f;
    w->lasers[1].arc.origin.translation[2] = -10.5f;
    w->targets = targets;
    w->shake = shake;
    w->state = 0;
}
