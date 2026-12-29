/* Effect 09693 (Power Wave): the scene task, run every tick by the Ego task queue. Two characters, models 0x10AD and
 * 0x10AE, act together: one is the caster, the other is found in the battle by its model. Both play their cast
 * motions and charge particles, then a beam joins each of them to the first target. The target glows violet at the
 * end. */
#include "side_effect.h"
#include "shared/ego/paired_beams.h"
#include "shared/battle/resident_api.h"
#include "scene_state.h"

/* Models of the two characters that charge the beam. */
enum { POWER_WAVE_LEFT_MODEL = 0x10AD, POWER_WAVE_RIGHT_MODEL = 0x10AE };

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x0018 */
    int frame, timer;
    u8 pad24[12];
    EgoPairActor lead, actors[2];
    EgoVec origins[2];
    EgoVec leadPosition, leadScale;
    EgoVec positions[2], scales[2];
    EgoIVec leadRotation, rotations[2];
    EgoStdMat root, transforms[2];
    PairFlash flash;
    EgoPair9693 sequences[2];
    SideEffect effects[2];
    EgoFadeModel fade;
    u8 pad9E20[0x54];
    EgoSe sound;
} PowerWaveScene;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;                  /* battle id of the character that acts */
extern u8 g_target_ids;                   /* battle id of the lead */
extern EgoVec g_root_pos;               /* origin */
extern u8 g_chr_glow_mdc_buf[];
extern u8 *MsGetBattleList(s32, s32 *);
extern int power_wave_parented_caster_start(EgoPair9693 *, EgoPairActor *, s32, EgoVec *, EgoStdMat *);

void power_wave_parented_scene_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */
    PowerWaveScene *o = call->context;
    int i;                              /* also the flags of the last state */

again:
    switch (o->state) {
    case 0: {
        int count;
        int otherModel;
        u8 *id;

        if (MsGetChrModelID(g_caster_id) == POWER_WAVE_LEFT_MODEL) {
            ego_chr_init(&o->actors[0], &g_scene_root, g_caster_id, 0);
            otherModel = POWER_WAVE_RIGHT_MODEL;
        } else {
            ego_chr_init(&o->actors[1], &g_scene_root, g_caster_id, 0);
            otherModel = POWER_WAVE_LEFT_MODEL;
        }
        ego_chr_init(&o->lead, &g_scene_root, g_target_ids, 0);

        id = MsGetBattleList(11, &count);
        for (i = 0; i < count; i++, id++) {
            if (MsGetChrModelID(*id) == otherModel) {
                break;
            }
        }
        if (otherModel == POWER_WAVE_RIGHT_MODEL) {
            ego_chr_init(&o->actors[1], &g_scene_root, *id, 0);
        } else {
            ego_chr_init(&o->actors[0], &g_scene_root, *id, 0);
        }

        ego_vec_init(&o->leadPosition, &g_scene_root);
        ego_chr_get_pos(&o->lead, &o->leadPosition.v);
        o->leadPosition.v.w = 1.0f;
        ego_ivec_init(&o->leadRotation, &g_scene_root);
        ego_chr_get_yaw16(&o->lead, &o->leadRotation.v);
        ego_vec_init(&o->leadScale, &g_scene_root);
        ego_chr_get_scale(&o->lead, &o->leadScale.v);
        ego_std_mat_init(&o->root, &g_scene_root, &g_root_mat, &o->leadPosition, &o->leadRotation, &o->leadScale);

        ego_vec_init(&o->positions[0], &g_scene_root);
        ego_chr_get_pos(&o->actors[0], &o->positions[0].v);
        o->positions[0].v.w = 1.0f;
        ego_ivec_init(&o->rotations[0], &g_scene_root);
        ego_chr_get_yaw16(&o->actors[0], &o->rotations[0].v);
        ego_vec_init(&o->scales[0], &g_scene_root);
        ego_chr_get_scale(&o->actors[0], &o->scales[0].v);
        ego_std_mat_init(&o->transforms[0], &g_scene_root, &g_root_mat, &o->positions[0], &o->rotations[0], &o->scales[0]);

        ego_vec_init(&o->positions[1], &g_scene_root);
        ego_chr_get_pos(&o->actors[1], &o->positions[1].v);
        o->positions[1].v.w = 1.0f;
        ego_ivec_init(&o->rotations[1], &g_scene_root);
        ego_chr_get_yaw16(&o->actors[1], &o->rotations[1].v);
        ego_vec_init(&o->scales[1], &g_scene_root);
        ego_chr_get_scale(&o->actors[1], &o->scales[1].v);
        ego_std_mat_init(&o->transforms[1], &g_scene_root, &g_root_mat, &o->positions[1], &o->rotations[1], &o->scales[1]);

        ego_vec_init(&o->origins[0], &g_scene_root);
        o->origins[0].v.x = 12.0f;
        o->origins[0].v.y = -5.0f;
        o->origins[0].v.z = 0.0f;
        o->origins[0].v.w = 1.0f;
        ego_vec_init(&o->origins[1], &g_scene_root);
        o->origins[1].v.x = -12.0f;
        o->origins[1].v.y = -5.0f;
        o->origins[1].v.z = 0.0f;
        o->origins[1].v.w = 1.0f;

        power_wave_parented_caster_start(&o->sequences[0], &o->actors[0], 0, &o->origins[0], &o->transforms[0]);
        power_wave_parented_caster_start(&o->sequences[1], &o->actors[1], 1, &o->origins[1], &o->transforms[1]);

        ego_se_init(&o->sound, &g_scene_root, &o->root, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&o->sound, 0);
        o->timer = 15;
        o->state++;
        break;
    }

    case 1:
        if (o->timer <= 0) {
            ego_flash_init(&o->flash, &g_effect_root);
            o->flash.color.x = o->flash.color.y = o->flash.color.z = 255.0f;
            o->flash.color.w = 64.0f;
            o->flash.targetColor.w = o->flash.targetColor.x = o->flash.targetColor.y = o->flash.targetColor.z = 0.0f;
            ego_flash_start_fade_and_detach(&o->flash, 0.05f, 1);
            o->state = 10;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10:
        o->state = 11;
        o->timer = 38;
        break;

    case 11:
        if (o->timer <= 0) {
            power_wave_side_beam_start(&o->effects[0], &o->lead, &o->actors[0], 0, &o->origins[0], &o->transforms[0]);
            power_wave_side_beam_start(&o->effects[1], &o->lead, &o->actors[0], 1, &o->origins[1], &o->transforms[1]);
            o->timer = 40;
            o->state++;
        }
        break;

    case 12:
        if (o->timer <= 0) {
            power_wave_chr_glow_start(&o->fade, &o->lead, &o->root, g_chr_glow_mdc_buf, 0x60000);
            o->timer = 60;
            o->state++;
        }
        break;

    case 13:
        if (o->timer <= 0) {
            o->state = 10000;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;

    case 10000:
        i = 20000;
        i &= o->sequences[0].common.state & 20000;
        i &= o->effects[0].state & 20000;
        i &= o->sequences[1].common.state & 20000;
        i &= o->effects[1].state & 20000;
        if (i != 0) {
            ego_chr_detach(&o->actors[0]);
            ego_chr_restore(&o->actors[0]);
            ego_chr_detach(&o->actors[1]);
            ego_chr_restore(&o->actors[1]);
            ego_task_unlink(call->task);
        }
        break;
    }

    o->timer--;
}
