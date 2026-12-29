#include "side_effect.h"
#include "shared/ego/paired_beams.h"
#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern s32 g_beam_origin_particle_ids[];

extern float MsGetChrWidth(s32);

void power_wave_side_beam_start(SideEffect *effect, EgoPairActor *lead, EgoPairActor *actor, s32 side, EgoVec *anchor, EgoStdMat *parent) {
    ego_task_init((EgoTask *)effect, power_wave_side_beam_task, effect);
    ego_task_push_back(&g_task_tag, (EgoTask *)effect);

    ego_optpos_init(&effect->origin, &g_scene_root, lead->chr, CHR_OPT_POINT_BODY);
    ego_ivec_init(&effect->rotation, &g_scene_root);
    ego_chr_get_yaw16(lead, &effect->rotation.v);
    effect->rotation.v.y += (side * 2 - 1) * 0x3000;
    ego_vec_init(&effect->scale, &g_scene_root);
    effect->scale.v.x = 1.0f;
    effect->scale.v.y = 1.0f;
    effect->scale.v.z = 1.0f;
    effect->scale.v.w = MsGetChrWidth(lead->id) * 0.1f * 0.4f;
    ego_std_mat_init(&effect->transform, &g_scene_root, &g_root_mat, &effect->origin, &effect->rotation, &effect->scale);
    effect->transform.order = 1;
    if (side != 0) {
        ego_part_init(&effect->effect, &g_effect_root, &effect->transform, g_particle_cfg, &g_particle_heap_mgr, g_beam_origin_particle_ids[side]);
    }

    ego_rt_pos_init(&effect->attachment, &g_scene_root, anchor, parent);
    ego_th_tgt_init(&effect->shared, &g_scene_root, &effect->attachment, 0);
    effect->shared.offset.x = 100.0f;
    effect->shared.offset.y = 1.0f;
    effect->shared.offset.z = 5.0f;
    KeThResHd_Init(effect->buffer, 2, 0x40);
    ego_th_cst_init(&effect->emitter, &g_effect_root, &effect->shared, &effect->origin, effect->buffer, &g_beam_path_cfgs[side],
                    &effect->transform);
    effect->emitter.flags34 |= 0x18;
    effect->emitter.flags54 |= 1;

    effect->side = side;
    effect->lead = lead;
    effect->actor = actor;
    effect->state = 0;
}
