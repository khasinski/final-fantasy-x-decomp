/* Effect 09489 (Ultima Fury): scene task of the spell. After a first particle the map fades to black and everybody
 * except the targets disappears. Then one blast per hit goes off about every 86 frames with a screen flash, the first
 * at the centre of the targets, the others at random places around it; each blast (blast_start.c) applies damage
 * to all targets. At the end the hidden characters and the light come back. */
#include "blast.h"
#include "shared/ego/objects.h"
#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"

extern struct Oef2Hdr *g_effect_oef2;
extern int g_effect_id, g_caster_id, g_target_count;
extern EgoPartRes *g_particle_cfg;
extern struct HeapMgr g_particle_heap_mgr;
extern u8 g_target_ids[];
extern EgoIVec g_root_rot;
extern EgoNode g_scene_root, g_effect_root;
extern EgoVec g_root_pos;
extern EgoSe g_intro_ses[2];
extern EgoTgts g_target_group;
extern ColorTransition g_screen_flash;
extern ModelLight g_bg_light;
extern EgoVec g_center_vecs[2];
extern EgoStdMat g_root_mat, g_center_part_mat;
extern EgoNdPart g_intro_parts[2];
extern void EgoFlash_free(void *);
extern int MsSetChrTransparent(int id, float f, int b);

static __inline__ void ego_flash_free(ColorTransition *flash)
{
    ColorTransition *m = flash;
    EgoFlash_free(&m);
}

#define SHARED_FN calc_center
#define SHARED_S1 &g_root_pos.v
#define SHARED_S2 g_target_count
#define SHARED_S3 g_target_ids
#include "shared/target/target_center_from_origin.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

static __inline__ void hide_bystander(EgoTgts *targets, UltimaFuryScene *scene, u8 *list)
{
    int j;

    for (j = 0; j < targets->count; j++) {
        if (targets->chrs[j].id == *list) {
            return;
        }
    }
    MsSetChrTransparent(*list, 0.0f, 15);
    scene->hidden[scene->hiddenCount] = *list;
    scene->hiddenCount++;
}

void ultima_fury_scene_task(EgoTaskCall *call)
{
    UltimaFuryScene *s = call->context;
    EgoTgts *targets = &g_target_group;
    int i, j;
again:
    switch (s->state) {
    case 0:
        ego_tgts_init(targets, &g_scene_root, g_effect_id, 0, 1);
        ego_vec_init(&g_center_vecs[0], &g_scene_root);
        calc_center(&g_center_vecs[0].v.x);
        g_center_vecs[0].v.y -= 10.0f;
        ego_se_init(&g_intro_ses[0], &g_scene_root, &g_root_mat, &g_center_vecs[0], g_effect_oef2, 0);
        g_intro_ses[0].flags |= 6;
        ego_se_start(&g_intro_ses[0], 0);
        ego_bg_val_init(&g_bg_light, &g_effect_root);
        g_bg_light.currentColor[0] = g_bg_light.currentColor[1] = g_bg_light.currentColor[2] = g_bg_light.currentColor[3] = g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = g_bg_light.color[3] = 1;
        ego_flash_init(&g_screen_flash, &g_effect_root);
        s->state = 70;
        /* fall through */
    case 70:
        ego_part_init(&g_intro_parts[0], &g_effect_root, &g_root_mat, g_particle_cfg, &g_particle_heap_mgr, 2);
        s->frame = 0;
        s->state++;
        break;
    case 71:
        if (s->frame < 10)
            break;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0;
        ego_bg_val_start_fade(&g_bg_light, 0, 0.05f);
        {
            int listCount;
            u8 *list;
            int k;
            s->hiddenCount = 0;
            list = MsGetBattleList(16, &listCount);
            for (k = 0; k < listCount; k++, list++) {
                hide_bystander(targets, s, list);
            }
        }
        s->frame = 0;
        s->state++;
        break;
    case 72:
        if (s->frame < 40)
            break;
        {
            int k;
            for (k = 0; k < s->hiddenCount; k++)
                MsSetChrVisible(s->hidden[k], 0);
        }
        s->state = 80;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 80: {
        EgoVec *scale = &g_center_vecs[1];
        EgoStdMat *transform = &g_center_part_mat;
        EgoNdPart *particles = &g_intro_parts[1];
        ego_vec_init(scale, &g_scene_root);
        scale->v.z = scale->v.y = scale->v.x = 1.0f;
        scale->v.w = 0.56f;
        ego_std_mat_init(transform, &g_scene_root, &g_root_mat, &g_center_vecs[0], &g_root_rot, scale);
        ego_part_init(particles, &g_effect_root, &g_center_part_mat, g_particle_cfg, &g_particle_heap_mgr, 1);
        ego_se_init(&g_intro_ses[1], &g_scene_root, &g_center_part_mat, &g_root_pos, g_effect_oef2, 1);
        ego_se_start(&g_intro_ses[1], 0);
        s->frame = 0;
        s->state++;
        break;
    }
    case 81:
        if (s->frame >= 122) {
            s->state = 10;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10: {
        /* MsGetDamageInfo writes all three summaries here; only its hit count is used. */
        int unused;
        int k;
        s->remaining = MsGetDamageInfo(g_caster_id, targets->chrs[0].id, &unused, &unused, &unused);
        for (k = 5; k >= 0; k--)
            s->blasts[k].state = 255;
        s->emitted = 0;
        s->delay = 0;
        s->state++;
    }
        /* fall through */
    case 11:
        if (s->delay-- > 0)
            break;
        /* State 10 clears six slots. The spawn sequence cycles through the first five. */
        j = s->remaining % 5;
        if (s->blasts[j].state != 255)
            break;
        g_screen_flash.current.r = g_screen_flash.current.g = g_screen_flash.current.b = 255;
        g_screen_flash.current.a = 128;
        g_screen_flash.target.r = g_screen_flash.target.g = g_screen_flash.target.b = 0;
        g_screen_flash.target.a = 128;
        ego_flash_start_fade(&g_screen_flash, 0.05f, 1);
        {
            UltimaFuryBlast *blast = &s->blasts[j];
            EgoFloat4 *center = &g_center_vecs[0].v;
            float size = (frnd() - 0.99f) * 0.4f + 0.8f;
            ultima_fury_blast_start(blast, targets, center, s->emitted == 0, size);
        }
        s->remaining--;
        s->emitted++;
        if (s->remaining == 0) {
#ifdef FFX_EFFECT_JP
            MsEffectSetMotion(g_caster_id, 114);
#else
            MsEffectPlayEndMotion(g_effect_id);
#endif
            s->state = 60;
        } else {
            s->delay = 85;
        }
        break;
    case 60:
        s->state = 61;
        s->frame = 0;
        break;
    case 61:
        if (MsEffectCheckMotion(g_caster_id)) {
            MsEffectEndMotion(g_caster_id, 0);
            s->state++;
        }
        break;
    case 62:
        if (s->frame < 105)
            break;
        for (i = 0; i < s->hiddenCount; i++) {
            MsSetChrVisible(s->hidden[i], 1);
            MsSetChrTransparent(s->hidden[i], 1.0f, 15);
        }
        s->frame = 0;
        s->state++;
        break;
    case 63:
        if (s->frame < 15)
            break;
        g_bg_light.color[0] = g_bg_light.color[1] = g_bg_light.color[2] = g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1;
        ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.05f, 1);
        ego_node_detach(&g_screen_flash.node);
        ego_flash_free(&g_screen_flash);
        s->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000:
        ego_task_unlink(call->task);
        break;
    }
    s->frame++;
}
