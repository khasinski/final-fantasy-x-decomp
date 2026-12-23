#include "paired_effect.h"
#include "p6_beam.h"
#include "ovl_resident.h"
#include "externs.h"

extern s32 D_01B00590[];

extern float MsGetChrWidth(s32);

void power_wave_side_beam_start(SideEffect *effect, EgoPairActor *lead, EgoPairActor *actor, s32 side, EgoVec *anchor, EgoStdMat *parent) {
    ego_task_init((EgoTask *)effect, power_wave_side_beam_task, effect);
    ego_task_push_back(&D_01B00960, (EgoTask *)effect);

    ego_optpos_init(&effect->origin, &D_01B00978, lead->chr, CHR_OPT_POINT_BODY);
    ego_ivec_init(&effect->rotation, &D_01B00978);
    ego_chr_get_yaw16(lead, &effect->rotation.v);
    effect->rotation.v.y += (side * 2 - 1) * 0x3000;
    ego_vec_init(&effect->scale, &D_01B00978);
    effect->scale.v.x = 1.0f;
    effect->scale.v.y = 1.0f;
    effect->scale.v.z = 1.0f;
    effect->scale.v.w = MsGetChrWidth(lead->id) * 0.1f * 0.4f;
    ego_std_mat_init(&effect->transform, &D_01B00978, &D_01B00750, &effect->origin, &effect->rotation, &effect->scale);
    effect->transform.order = 1;
    if (side != 0) {
        ego_part_init(&effect->effect, &D_01B00998, &effect->transform, D_01B181CC, &D_01B181A0, D_01B00590[side]);
    }

    ego_rt_pos_init(&effect->attachment, &D_01B00978, anchor, parent);
    ego_th_tgt_init(&effect->shared, &D_01B00978, &effect->attachment, 0);
    effect->shared.offset.x = 100.0f;
    effect->shared.offset.y = 1.0f;
    effect->shared.offset.z = 5.0f;
    KeThResHd_Init(effect->buffer, 2, 0x40);
    ego_th_cst_init(&effect->emitter, &D_01B00998, &effect->shared, &effect->origin, effect->buffer, &D_01B004F0[side],
                    &effect->transform);
    effect->emitter.flags34 |= 0x18;
    effect->emitter.flags54 |= 1;

    effect->side = side;
    effect->lead = lead;
    effect->actor = actor;
    effect->state = 0;
}
