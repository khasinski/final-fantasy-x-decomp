#include "death_work.h"

#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern void ego_death_cluster_task(EgoTaskCall *);
extern void ego_death_subpart_start(DeathSubpart *, EgoChr *, EgoStdMat *);

extern EgoVec g_ego_unit_scale;       /* unit scale */
extern u8 g_ego_visit_mark;           /* visit mark of this frame */

void ego_death_cluster_start(DeathCluster *cluster, EgoChr *character) {
    EgoFloat4 sum;
    EgoFloat4 position;

    ego_task_init(&cluster->task, ego_death_cluster_task, cluster);
    ego_task_push_back(&g_task_tag, &cluster->task);

    /* Start in the middle of the four parts. */
    ego_vec_init(&cluster->position, &g_scene_root);
    ego_chr_get_pos(character, &sum);
    ego_chr_get_pos(character + 1, &position);
    sceVu0AddVector(&sum, &sum, &position);
    ego_chr_get_pos(character + 2, &position);
    sceVu0AddVector(&sum, &sum, &position);
    ego_chr_get_pos(character + 3, &position);
    sceVu0AddVector(&sum, &sum, &position);
    sceVu0ScaleVector(&cluster->position.v, &sum, 0.25f);
    cluster->position.v.w = 1.0f;

    ego_ivec_init(&cluster->rotation, &g_scene_root);
    ego_chr_get_yaw16(character, &cluster->rotation.v);

    ego_std_mat_init(&cluster->transform, &g_scene_root, &g_root_mat, &cluster->position, &cluster->rotation, &g_ego_unit_scale);
    ego_std_mat_visit(&cluster->transform, g_ego_visit_mark);

    ego_death_subpart_start(&cluster->parts[0], character, &cluster->transform);
    ego_death_subpart_start(&cluster->parts[1], character + 1, &cluster->transform);
    ego_death_subpart_start(&cluster->parts[2], character + 2, &cluster->transform);
    ego_death_subpart_start(&cluster->parts[3], character + 3, &cluster->transform);

    cluster->source = character;
    cluster->originX = cluster->position.v.x;
    cluster->originZ = cluster->position.v.z;
    cluster->state = 0;
}
