/* The scene of the item and mix effects that treat their targets one after the other (09442 and its relatives): the map
 * gets darker, each target gets a particle and a sound, then the map gets its light back.
 * The includer defines SHARED_FN and
 *   BURST_INTERVAL  frames between two targets
 *   BURST_SCALE     size of the particle
 *   BURST_PART      number of the particle
 *   BURST_DAMAGE    (optional) the numbers come 20 frames after the particle of a target
 *   BURST_FLYING    (optional, in place of BURST_PART) particle 1 for flying targets, 0 on the ground for the others */
#include "shared/ego/objects.h"
#include "shared/ego/character/tgts.h"

typedef struct {
    EgoTask task;
    u32 state;
    float elapsed;
    float elapsed20;
    int target;
    int frame;
} TargetBurstScene;

typedef struct {
    EgoVec scale[8];
    EgoVec position[8];
} TargetBurstNodes;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_effect_id;
extern int g_caster_id;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts g_target_group;
extern TargetBurstNodes g_target_part_vecs;
extern EgoStdMat g_target_part_mats[8];
extern EgoNdPart g_target_parts[8];
extern EgoSe g_target_ses[8];
extern ModelLight g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern int ego_chr_is_flying(int);

void SHARED_FN(EgoTaskCall *call)
{
    TargetBurstScene *scene = call->context;
    ModelLight *light = &g_bg_light;

    scene->elapsed += 1.0f / 30.0f;
    scene->elapsed20 += 1.0f / 30.0f;
    scene->frame++;

    switch (scene->state) {
    case 0:
        ego_tgts_init(&g_target_group, &g_scene_root, g_effect_id, 0, 0);
        ego_bg_val_init(light, &g_effect_root);
        light->factors[3] = 0.5f;
        light->factors[2] = 0.5f;
        light->factors[1] = 0.5f;
        light->factors[0] = 0.5f;
        light->color[2] = 0.5f;
        light->color[1] = 0.5f;
        light->color[0] = 0.5f;
        ego_bg_val_start_fade(light, 0, 0.1f);
        scene->state = 10;
        /* fallthrough */
    case 10:
        scene->frame = 100;
        scene->state++;
        scene->target = 0;
        /* fallthrough */
    case 11:
        if (scene->frame > BURST_INTERVAL) {
            int i = scene->target;
            EgoTgts *targets = &g_target_group;
            EgoVec *position = &g_target_part_vecs.position[i];
            EgoVec *scale = &g_target_part_vecs.scale[i];
            EgoStdMat *transform = &g_target_part_mats[i];
            EgoNdPart *part = &g_target_parts[i];

            ego_vec_init(position, &g_scene_root);
#ifndef BURST_FLYING
            ego_chr_get_optpos17(&targets->chrs[scene->target], &position->v);
            position->v.w = 1.0f;
#endif
            ego_vec_init(scale, &g_scene_root);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = BURST_SCALE;
            ego_std_mat_init(transform, &g_scene_root, &g_root_mat, position, &g_root_rot, scale);
            transform->order = 1;
#ifdef BURST_FLYING
            if (ego_chr_is_flying(targets->chrs[scene->target].id)) {
                ego_chr_get_optpos17(&targets->chrs[scene->target], &position->v);
                position->v.w = 1.0f;
                ego_part_init(part, &g_effect_root, transform, g_particle_cfg, &g_particle_heap_mgr, 1);
            } else {
                ego_chr_get_optpos17_grounded(&targets->chrs[scene->target], &position->v, 1);
                position->v.y -= 0.2f;
                position->v.w = 1.0f;
                ego_part_init(part, &g_effect_root, transform, g_particle_cfg, &g_particle_heap_mgr, 0);
            }
#else
            ego_part_init(part, &g_effect_root, transform, g_particle_cfg, &g_particle_heap_mgr, BURST_PART);
#endif
            ego_se_init(&g_target_ses[scene->target], &g_scene_root, transform, &g_root_pos, g_effect_oef2, 0);
            ego_se_start(&g_target_ses[scene->target], 0);
#ifdef BURST_DAMAGE
            scene->state++;
            scene->frame = 0;
        }
        break;
    case 12:
        if (scene->frame > 20) {
            EgoTgts *targets = &g_target_group;

            MsSetDamage(g_caster_id, targets->chrs[scene->target].id, 0);
            scene->target++;
            if (scene->target >= targets->count) {
                scene->state++;
            } else {
                scene->state--;
            }
        }
        break;
    case 13:
#else
            scene->target++;
            if (scene->target >= targets->count) {
                scene->state++;
            }
            scene->frame = 0;
        }
        break;
    case 12:
#endif
        if (scene->frame > 80) {
            light->factors[3] = 1.0f;
            light->factors[2] = 1.0f;
            light->factors[1] = 1.0f;
            light->factors[0] = 1.0f;
            light->color[2] = 1.0f;
            light->color[1] = 1.0f;
            light->color[0] = 1.0f;
            ego_bg_val_start_fade_with_threshold(light, 0, 0.025f, 1.0f);
            scene->state = 10000;
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        break;
    }
    scene->frame++;
}
