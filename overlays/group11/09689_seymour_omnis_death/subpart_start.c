#include "death_work.h"

#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern void ego_death_subpart_task(EgoTaskCall *);
extern void ego_death_sprite_batch_start(DeathSprites *, EgoChr *);

void ego_death_subpart_start(DeathSubpart *part, EgoChr *character, EgoStdMat *parent) {
    EgoFloat4 inverse[4];

    ego_task_init(&part->task, ego_death_subpart_task, part);
    ego_task_push_back(&g_task_tag, &part->task);

    ego_vec_init(&part->position, &g_scene_root);
    ego_chr_get_pos(character, &part->position.v);
    part->position.v.w = 1.0f;
    sceVu0InversMatrix(inverse, parent->worldMatrix);
    sceVu0ApplyMatrix(&part->position.v, inverse, &part->position.v);

    ego_vec_init(&part->scale, &g_scene_root);
    ego_chr_get_scale(character, &part->scale.v);

    ego_std_mat_init(&part->transform, &g_scene_root, parent, &part->position, &g_root_rot, &part->scale);
    ego_chr_set_org_mtx(character, &part->transform);

    ego_death_sprite_batch_start(&part->sprites, character);

    part->source = character;
    part->originX = part->position.v.x;
    part->originZ = part->position.v.z;
    part->state = 0;
}
