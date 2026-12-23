/* 09522 state machine 2 (972 B). */
#include "ego_objects.h"
#include "ego_tgts.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x018 */
    int frame;
    int timer;
    u8 pad24[0x0C];
    EgoTgts targets;            /* 0x030 */
    EgoChr caster;              /* 0x570 */
    EgoVec position;            /* 0x610 */
    EgoVec scale;               /* 0x640 */
    EgoIVec rotation;           /* 0x670 */
    u8 pad6A0[0x150];
    EgoStdMat transform;        /* 0x7F0 */
    EgoNdPart particle;         /* 0x940 */
    EgoSe sound;                /* 0xA40 */
    u8 padA78[8];
    u8 hit[0x10];               /* 0xA80 */
} JechtBomberScene;

extern struct Oef2Hdr *g_ovl_758;
extern int g_ovl_760;
extern EgoVec g_ovl_880;
extern EgoStdMat g_ovl_910;
extern EgoNode g_ovl_b38;
extern EgoNode g_ovl_b58;
extern ModelLight g_ovl_b80;
extern struct HeapMgr g_ovl_d1d0;
extern EgoPartRes *g_ovl_d1fc;

extern float MsGetChrWidth(int);
extern void jecht_bomber_hit_start(void *, EgoChr *);

void jecht_bomber_scene_task(EgoTaskCall *call)
{
    JechtBomberScene *s = call->context;
    EgoFloat4 color; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

again:
    switch (s->state) {
    case 0:
    {
        float w;

        ego_chr_init(&s->caster, &g_ovl_b38, g_ovl_760, 0);
        ego_tgts_init(&s->targets, &g_ovl_b38, g_ovl_760, 0, 0);
        ego_vec_init(&s->position, &g_ovl_b38);
        ego_chr_get_optpos17_grounded(&s->targets.chrs[0], &s->position.v, 1);
        s->position.v.w = 1.0f;
        s->position.v.y -= 0.5f;
        ego_ivec_init(&s->rotation, &g_ovl_b38);
        ego_chr_get_yaw16(&s->targets.chrs[0], &s->rotation.v);
        ego_vec_init(&s->scale, &g_ovl_b38);
        s->scale.v.x = 1.0f;
        s->scale.v.y = 1.0f;
        s->scale.v.z = 1.0f;
        w = MsGetChrWidth(s->targets.chrs[0].id) * 0.1f * 0.7f;
        s->scale.v.w = w;
        if (w > 1.0f) {
            s->scale.v.w = 1.0f;
        }
        ego_std_mat_init(&s->transform, &g_ovl_b38, &g_ovl_910, &s->position, &s->rotation, &s->scale);
        ego_part_init(&s->particle, &g_ovl_b58, &s->transform, g_ovl_d1fc, &g_ovl_d1d0, 0);
        ego_bg_val_init(&g_ovl_b80, &g_ovl_b58);
        g_ovl_b80.factors[3] = 0.5f;
        g_ovl_b80.factors[2] = 0.5f;
        g_ovl_b80.factors[1] = 0.5f;
        g_ovl_b80.factors[0] = 0.5f;
        g_ovl_b80.color[2] = 0.5f;
        g_ovl_b80.color[1] = 0.5f;
        g_ovl_b80.color[0] = 0.5f;
        ego_bg_val_start_fade(&g_ovl_b80, 0, 0.03f);
        ego_se_init(&s->sound, &g_ovl_b38, &s->transform, &g_ovl_880, g_ovl_758, 0);
        ego_se_start(&s->sound, 0);
        jecht_bomber_hit_start(s->hit, &s->targets.chrs[0]);
        s->state = 20;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    }
    case 20:
        s->timer = 45;
        s->state = 21;
        /* fallthrough */

    case 21:
        if (s->timer > 0) {
            break;
        }
        g_ovl_b80.factors[3] = 1.0f;
        g_ovl_b80.factors[2] = 1.0f;
        g_ovl_b80.factors[1] = 1.0f;
        g_ovl_b80.factors[0] = 1.0f;
        g_ovl_b80.color[2] = 1.0f;
        g_ovl_b80.color[1] = 1.0f;
        g_ovl_b80.color[0] = 1.0f;
        ego_bg_val_start_fade_with_threshold(&g_ovl_b80, 0, 0.03f, 1.0f);
        s->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10000:
        ego_tgts_detach(&s->targets);
        ego_tgts_free(&s->targets);
        ego_chr_detach(&s->caster);
        ego_chr_restore(&s->caster);
        ego_task_unlink(call->task);
        break;
    }

    s->timer--;
    s->frame++;
}
