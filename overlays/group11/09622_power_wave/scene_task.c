/* Effect 09622 (Power Wave): the task that directs the scene of three fixed enemies, found by their model numbers in
 * the battle slots 20 to 22. All other characters are faded out. The two side enemies play their motions with
 * particles, then each gets a pair of beams between itself and a bone of the leader, and the leader glows. When its
 * motion is over, the others are shown again. The scene has no damage call. */
#include "paired_effect.h"
#include "shared/ego/paired_beams.h"
#include "shared/ego/character/model_fade.h"
#include "shared/battle/resident_api.h"
#include "scene_state.h"

typedef struct {
    s32 v[3];
} PowerWaveModels;

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x0018 */
    u8 pad1C[4];
    s32 timer;                  /* 0x0020 */
    u8 pad24[0x0C];
    EgoPairActor lead, actors[2];
    EgoVec origins[2], position, scale;
    EgoIVec rotation;
    EgoStdMat transform;
    PairFlash flash;
    EgoPair9622 sequences[2];
    PairedEffect effects[2];
    EgoFadeModel fade;
    u8 pad9BA0[0x10];
    u16 ids[32];                /* 0x9BB0 */
    u16 idCount;                /* 0x9BF0 */
    u16 pad9BF2;
    EgoSe sound;                /* 0x9BF4 */
} PowerWaveScene;

extern PowerWaveModels g_actor_chr_ids;      /* models to look for */
extern PowerWaveModels g_actor_model_ids;      /* model of each character of the scene */
extern u8 g_chr_glow_mdc_buf[];

extern void power_wave_caster_motion_start(EgoPair9622 *, EgoPairActor *, s32, EgoVec *);
extern int MsSetChrTransparent(s32, float, s32);
extern int MsGetMotionNum(s32);
extern void power_wave_chr_glow_start(EgoFadeModel *, EgoPairActor *, EgoStdMat *, void *, s32);

void power_wave_scene_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */
    PowerWaveScene *w = call->context;
    int i;

loop:
    switch (w->state) {
    case 0: {
        PowerWaveModels ids = g_actor_chr_ids;
        PowerWaveModels models = g_actor_model_ids;
        EgoPairActor *actors[3] = { &w->lead, &w->actors[0], &w->actors[1] };
        s32 count;
        int member, j;
        u8 *id;

        for (member = 0; member < 3; member++) {
            for (j = 0; j < 3; j++) {
                if (MsGetChrModelID(ids.v[j]) == models.v[member]) {
                    ego_chr_init(actors[member], &g_scene_root, ids.v[j], 0);
                    break;
                }
            }
        }

        ego_vec_init(&w->position, &g_scene_root);
        ego_chr_get_pos(&w->lead, &w->position.v);
        w->position.v.w = 1.0f;
        ego_ivec_init(&w->rotation, &g_scene_root);
        ego_chr_get_yaw16(&w->lead, &w->rotation.v);
        ego_vec_init(&w->scale, &g_scene_root);
        ego_chr_get_scale(&w->lead, &w->scale.v);
        ego_std_mat_init(&w->transform, &g_scene_root, &g_root_mat, &w->position, &w->rotation, &w->scale);

        ego_vec_init(&w->origins[0], &g_scene_root);
        ego_chr_get_pos(&w->actors[0], &w->origins[0].v);
        w->origins[0].v.x -= -12.0f;
        w->origins[0].v.y -= 5.0f;
        w->origins[0].v.z -= 0.0f;
        w->origins[0].v.w = 1.0f;
        ego_vec_init(&w->origins[1], &g_scene_root);
        ego_chr_get_pos(&w->actors[1], &w->origins[1].v);
        w->origins[1].v.x -= 12.0f;
        w->origins[1].v.y -= 5.0f;
        w->origins[1].v.z -= 0.0f;
        w->origins[1].v.w = 1.0f;

        power_wave_caster_motion_start(&w->sequences[0], &w->actors[0], 0, &w->origins[0]);
        power_wave_caster_motion_start(&w->sequences[1], &w->actors[1], 1, &w->origins[1]);

        ego_se_init(&w->sound, &g_scene_root, &w->transform, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&w->sound, 0);

        w->idCount = 0;
        id = MsGetBattleList(0x10, &count);
        for (i = 0; i < count; i++, id++) {
            if (*id == 20 || *id == 21 || *id == 22) {
                continue;
            }
            MsSetChrTransparent(*id, 0.0f, 10);
            w->ids[w->idCount] = *id;
            w->idCount++;
        }

        w->timer = 15;
        w->state++;
        break;
    }
    case 1:
        if (w->timer <= 0) {
            ego_flash_init(&w->flash, &g_effect_root);
            w->flash.color.x = w->flash.color.y = w->flash.color.z = 255.0f;
            w->flash.color.w = 64.0f;
            w->flash.targetColor.w = w->flash.targetColor.x = w->flash.targetColor.y = w->flash.targetColor.z = 0.0f;
            ego_flash_start_fade_and_detach(&w->flash, 0.05f, 1);
            w->state = 10;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10:
        w->state = 11;
        w->timer = 38;
        break;
    case 11:
        if (w->timer <= 0) {
            if (MsGetMotionNum(w->lead.id) == 16) {
                MsEffectSetMotion(w->lead.id, 176);
            } else {
                MsEffectSetMotion(w->lead.id, 184);
            }
            power_wave_dual_beam_start(&w->effects[0], &w->lead, &w->actors[0], 0, &w->origins[0]);
            power_wave_dual_beam_start(&w->effects[1], &w->lead, &w->actors[1], 1, &w->origins[1]);
            w->timer = 40;
            w->state++;
        }
        break;
    case 12:
        if (w->timer <= 0) {
            power_wave_chr_glow_start(&w->fade, &w->lead, &w->transform, g_chr_glow_mdc_buf, 0x60000);
            w->state++;
        }
        break;
    case 13:
        if (MsEffectCheckMotion(w->lead.id) != 0) {
            int i;

            MsEffectEndMotion(w->lead.id, 0);
            for (i = 0; i < w->idCount; i++) {
                MsSetChrVisible(w->ids[i], 1);
                MsSetChrTransparent(w->ids[i], 1.0f, 15);
            }
            w->state = 10000;
            goto loop; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000: {
        u32 done = 20000;

        done &= w->sequences[0].common.state & 20000;
        done &= w->sequences[1].common.state & 20000;
        done &= w->effects[0].state & 20000;
        done &= w->effects[1].state & 20000;
        if (done != 0) {
            ego_chr_detach(&w->actors[0]);
            ego_chr_restore(&w->actors[0]);
            ego_chr_detach(&w->actors[1]);
            ego_chr_restore(&w->actors[1]);
            ego_task_unlink(call->task);
        }
        break;
    }
    }

    w->timer--;
}
