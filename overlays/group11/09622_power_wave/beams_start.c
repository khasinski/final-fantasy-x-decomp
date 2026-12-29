#include "paired_effect.h"
#include "shared/ego/paired_beams.h"
#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern s32 g_beam_origin_particle_ids[];

/* Bone of the lead that carries the beams. */
enum { POWER_WAVE_LEAD_BONE = 6 };

void power_wave_dual_beam_start(PairedEffect *effect, EgoPairActor *lead, EgoPairActor *actor, s32 side, EgoVec *anchor) {
    float sign;

    ego_task_init((EgoTask *)effect, power_wave_dual_beam_task, effect);
    ego_task_push_back(&g_task_tag, (EgoTask *)effect);

    ego_bone_mat_init(&effect->root, &g_scene_root, &g_root_pos, &g_root_rot, &g_ego_unit_scale);
    effect->root.chr = lead->chr;
    effect->root.bone = POWER_WAVE_LEAD_BONE;

    ego_rt_pos2_init(&effect->origin[0], &g_scene_root, &effect->root.base);
    sign = (float)side * 2.0f + -1.0f;
    effect->origin[0].offset.x = 12.0f;
    effect->origin[0].offset.y = 0.5f;
    effect->origin[0].offset.z = sign * 5.0f;
    ego_ivec_init(&effect->rotation[0], &g_scene_root);
    ego_chr_get_yaw16(lead, &effect->rotation[0].v);
    effect->rotation[0].v.y += (side * 2 - 1) * 0x4000;
    ego_vec_init(&effect->scale[0], &g_scene_root);
    effect->scale[0].v.x = 1.0f;
    effect->scale[0].v.y = 1.0f;
    effect->scale[0].v.z = 1.0f;
    effect->scale[0].v.w = 0.5f;
    ego_std_mat_init(&effect->transform[0], &g_scene_root, &g_root_mat, &effect->origin[0].position, &effect->rotation[0],
                     &effect->scale[0]);
    effect->transform[0].order = 1;
    ego_part_init(&effect->effect[0], &g_effect_root, &effect->transform[0], g_particle_cfg, &g_particle_heap_mgr, g_beam_origin_particle_ids[side]);

    ego_rt_pos2_init(&effect->origin[1], &g_scene_root, &effect->root.base);
    effect->origin[1].offset.x = (1.0f - side) * -0.4f + 7.0f;
    effect->origin[1].offset.y = 1.5f - (1.0f - side) * -0.5f;
    effect->origin[1].offset.z = sign * 7.5f;
    ego_ivec_init(&effect->rotation[1], &g_scene_root);
    ego_chr_get_yaw16(lead, &effect->rotation[1].v);
    effect->rotation[1].v.y += (side * 2 - 1) * 0x6000;
    ego_vec_init(&effect->scale[1], &g_scene_root);
    effect->scale[1].v.x = 1.0f;
    effect->scale[1].v.y = 1.0f;
    effect->scale[1].v.z = 1.0f;
    effect->scale[1].v.w = 0.5f;
    ego_std_mat_init(&effect->transform[1], &g_scene_root, &g_root_mat, &effect->origin[1].position, &effect->rotation[1],
                     &effect->scale[1]);
    effect->transform[1].order = 1;
    ego_part_init(&effect->effect[1], &g_effect_root, &effect->transform[1], g_particle_cfg, &g_particle_heap_mgr, g_beam_origin_particle_ids[side]);

    ego_th_tgt_init(&effect->shared, &g_scene_root, anchor, 0);
    effect->shared.offset.x = 100.0f;
    effect->shared.offset.y = 1.0f;
    effect->shared.offset.z = 5.0f;

    KeThResHd_Init(effect->buffer0, 2, 0x40);
    ego_th_cst_init(&effect->emitter[0], &g_effect_root, &effect->shared, &effect->origin[0].position, effect->buffer0,
                    &g_beam_path_cfgs[side], &effect->transform[0]);
    effect->emitter[0].flags34 |= 0x18;
    effect->emitter[0].flags54 |= 1;
    KeThResHd_Init(effect->buffer1, 2, 0x40);
    ego_th_cst_init(&effect->emitter[1], &g_effect_root, &effect->shared, &effect->origin[1].position, effect->buffer1,
                    &g_beam_path_cfgs[side], &effect->transform[1]);
    effect->emitter[1].flags34 |= 0x18;
    effect->emitter[1].flags54 |= 1;

    effect->side = side;
    effect->lead = lead;
    effect->actor = actor;
    effect->state = 0;
}
