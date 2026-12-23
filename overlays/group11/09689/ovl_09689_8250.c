#include "death_scene.h"

#include "ovl_resident.h"
#include "externs.h"

extern void ego_death_cluster_task(EgoTaskCall *);
extern void EgoStdMat_visit(void *);
extern void ego_death_subpart_start(DeathSubpart *, EgoChr *, EgoStdMat *);

extern EgoVec D_01B00770;       /* unit scale */
extern u8 D_01B009F4;           /* visit mark of this frame */

static __inline__ void ego_std_mat_visit(EgoStdMat *mat, u8 mark)
{
    EgoIter m;
    m.cur = &mat->node;
    m.mark = mark;
    EgoStdMat_visit(&m);
}

void ego_death_cluster_start(DeathCluster *cluster, EgoChr *character) {
    EgoFloat4 sum;
    EgoFloat4 position;

    ego_task_init(&cluster->task, ego_death_cluster_task, cluster);
    ego_task_push_back(&D_01B009E0, &cluster->task);

    /* Start in the middle of the four parts. */
    ego_vec_init(&cluster->position, &D_01B009F8);
    ego_chr_get_pos(character, &sum);
    ego_chr_get_pos(character + 1, &position);
    sceVu0AddVector(&sum, &sum, &position);
    ego_chr_get_pos(character + 2, &position);
    sceVu0AddVector(&sum, &sum, &position);
    ego_chr_get_pos(character + 3, &position);
    sceVu0AddVector(&sum, &sum, &position);
    sceVu0ScaleVector(&cluster->position.v, &sum, 0.25f);
    cluster->position.v.w = 1.0f;

    ego_ivec_init(&cluster->rotation, &D_01B009F8);
    ego_chr_get_yaw16(character, &cluster->rotation.v);

    ego_std_mat_init(&cluster->transform, &D_01B009F8, &D_01B007D0, &cluster->position, &cluster->rotation, &D_01B00770);
    ego_std_mat_visit(&cluster->transform, D_01B009F4);

    ego_death_subpart_start(&cluster->parts[0], character, &cluster->transform);
    ego_death_subpart_start(&cluster->parts[1], character + 1, &cluster->transform);
    ego_death_subpart_start(&cluster->parts[2], character + 2, &cluster->transform);
    ego_death_subpart_start(&cluster->parts[3], character + 3, &cluster->transform);

    cluster->source = character;
    cluster->originX = cluster->position.v.x;
    cluster->originZ = cluster->position.v.z;
    cluster->state = 0;
}
