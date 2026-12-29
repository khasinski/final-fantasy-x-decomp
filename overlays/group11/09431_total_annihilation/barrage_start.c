#include "scene.h"
#include "shared/battle/resident_api.h"

void total_annihilation_barrage_start(Barrage *w, EgoChr *caster, EgoTgts *targets, EgoShake *shake)
{
    int unused;
    int i;
    float total;

    ego_task_init(&w->task, total_annihilation_barrage_task, w);
    ego_task_push_back(&g_task_tag, &w->task);

    ego_bone_pos_init(&w->bonePos, &g_scene_root, caster->chr, 112);
    ego_ivec_init(&w->rotation, &g_scene_root);
    ego_chr_get_yaw16(caster, &w->rotation.v);
    ego_std_mat_init(&w->mat, &g_scene_root, &g_root_mat, &w->bonePos.position, &w->rotation, &g_ego_unit_scale);
    w->position.x = 0.0f;
    w->position.y = 20.0f;
    w->position.z = 30.0f;
    w->position.w = 1.0f;
    for (i = 0; i < 16; i++) {
        w->missiles[i].state = 0x2000;
    }

    w->pending = 0;
    for (i = 0; i < targets->count; i++) {
        EgoChr *target = &targets->chrs[i];

        w->weights[i] = MsGetDamageInfo(g_caster_id, target->id, &unused, &unused, &unused) - 2;
        w->pending += w->weights[i];
    }
    total = w->pending;
    for (i = 0; i < targets->count; i++) {
        w->probs[i] = (float)w->weights[i] / total;
    }
    w->shake = shake;
    w->targets = targets;
    w->caster = caster;
    w->wait = 20;
    w->sequence = 0;
    w->state = 0;
}
