#include "chr_ovr.h"

/* Aura over a character that receives the effect. */
typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    s32 timer;                  /* 0x1C */
    EgoChrOvr overlay;          /* 0x20 */
    EgoVec position;            /* 0xE0 */
    EgoIVec rotation;           /* 0x110 */
    EgoChrMat transform;        /* 0x140 */
} ChrAura;

extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;

void vitality_chr_aura_task(EgoTaskCall *call)
{
    ChrAura *aura = call->context;

retry:
    switch (aura->state) {
    case 0:
        aura->timer = 30;
        aura->state++;
    case 1:
        if (aura->timer <= 0) {
            aura->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_chr_ovr_restore_chr(&aura->overlay);
        aura->state++;
    case 10001:
        if (aura->overlay.node.parent != 0) {
            ego_std_mat_detach(&aura->transform.base);
            ego_std_mat_free(&aura->transform.base);
            ego_ivec_detach(&aura->rotation);
            ego_ivec_free(&aura->rotation);
            ego_vec_detach(&aura->position);
            ego_vec_free(&aura->position);
            ego_task_unlink(call->task);
            aura->state = 20000;
        }
        break;
    }
    aura->timer--;
}

/* Starts the aura on `character`; `buffer` holds the model that is drawn. */
void vitality_chr_aura_start(ChrAura *aura, EgoChr *character, MdcHdr *buffer, s32 size)
{
    ego_task_init(&aura->task, vitality_chr_aura_task, aura);
    ego_task_push_back(&g_task_tag, &aura->task);

    ego_vec_init(&aura->position, &g_scene_root);
    ego_chr_get_pos(character, &aura->position.v);
    aura->position.v.w = 1.0f;
    ego_ivec_init(&aura->rotation, &g_scene_root);
    ego_chr_get_yaw16(character, &aura->rotation.v);
    ego_chr_mat_init(&aura->transform, &g_scene_root, &g_root_mat, &aura->position, &aura->rotation, &g_ego_unit_scale);

    ego_chr_ovr_init(&aura->overlay, &g_effect_root, character, &aura->transform.base);
    ego_chr_ovr_build_mdc(&aura->overlay, buffer, size, 0xF0000, 0xBB800, 1, 0, 1);
    ego_chr_ovr_enable(&aura->overlay);

    aura->state = 0;
}
