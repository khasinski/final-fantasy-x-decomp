/* Effect 09301 (Death): The dying caster plays motion 74 while a particle effect and a sound start at its centre.
 * After 170 frames it fades out and a second particle effect starts there; 200 frames later the scene ends.
 * ego_death_scene_task runs this as a state machine once per frame with the Ego objects (EgoChr, EgoStdMat,
 * EgoNdPart, EgoSe). */
#include "shared/ego/character/tgts.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"

struct Oef2Hdr;
extern struct Oef2Hdr *g_effect_oef2;
extern u32 g_effect_id;
extern u32 g_caster_id;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts g_target_group;
extern EgoChr g_caster_ego_chr;
extern EgoVec g_start_part_vecs[2];
extern EgoVec g_vanish_part_vecs[2];
extern EgoStdMat g_start_part_mat;
extern EgoStdMat g_vanish_part_mat;
extern EgoNdPart g_start_part;
extern EgoNdPart g_vanish_part;
extern EgoSe g_start_se;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

s32 Ch_EffectGetEffectLevel(Chr *chr);
void Ch_EffectSetEffectLevel(Chr *chr, s32 level);


typedef struct {
    EgoTask task;
    u32 state;
    u8 pad1C[0x10];
    s32 timer;
} EgoDeathScene;

static __inline__ void call_get_center_pos(EgoChr *chr, EgoFloat4 *dst)
{
    struct {
        EgoChr *chr;
        EgoFloat4 *dst;
    } m;
    m.chr = chr;
    m.dst = dst;
    EgoChr_get_center_pos_thunk(&m);
}

void ego_death_scene_task(EgoTaskCall *call)
{
    EgoDeathScene *st = call->context;

    switch (st->state) {
    case 0:
        ego_tgts_init(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
        {
            EgoChr *p = &g_caster_ego_chr;
            u32 t = g_caster_id;
            ego_chr_init(p, &g_scene_root, t, 0);
        }
        st->state = 10;
        /* fallthrough */
    case 10: {
        EgoVec *s0;
        EgoVec *s1;
        EgoStdMat *s2;
        EgoNdPart *s3;
        EgoNode *s4;
        EgoChr *s5;

        s5 = &g_caster_ego_chr;
        MsEffectSetMotion(g_caster_id, 74);
        s4 = &g_scene_root;
        s0 = &g_start_part_vecs[0];
        s2 = &g_start_part_mat;
        s3 = &g_start_part;
        s1 = &g_start_part_vecs[1];

        ego_vec_init(s0, s4);
        call_get_center_pos(s5, &s0->v);
        s0->v.w = 1.0f;

        ego_vec_init(s1, s4);
        s1->v.x = 1.0f;
        s1->v.y = 1.0f;
        s1->v.z = 1.0f;
        s1->v.w = 0.26f;

        ego_std_mat_init(s2, s4, &g_root_mat, s0, &g_root_rot, s1);
        s2->order = 1;

        ego_part_init(s3, &g_effect_root, s2, g_particle_cfg, &g_particle_heap_mgr, 0);
        Ch_EffectSetEffectLevel((Chr *)s5->chr, Ch_EffectGetEffectLevel((Chr *)s5->chr) & ~3);

        ego_se_init(&g_start_se, s4, s2, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&g_start_se, 0);

        st->timer = 0;
        st->state = 30;
        break;
    }
    case 30:
        if (st->timer >= 170) {
            ego_chr_set_transparent(&g_caster_ego_chr, 0.0f, 10);
            st->timer = 0;
            st->state = 60;
        }
        break;
    case 60:
        if (st->timer >= 0) {
            EgoVec *s0 = &g_vanish_part_vecs[0];
            EgoVec *s1 = &g_vanish_part_vecs[1];
            EgoNode *s2 = &g_scene_root;
            EgoStdMat *s3 = &g_vanish_part_mat;
            EgoNdPart *s4 = &g_vanish_part;

            ego_vec_init(s0, s2);
            call_get_center_pos(&g_caster_ego_chr, &s0->v);
            s0->v.y += 10.0f;
            s0->v.w = 1.0f;

            ego_vec_init(s1, s2);
            s1->v.x = 1.0f;
            s1->v.y = 1.0f;
            s1->v.z = 1.0f;
            s1->v.w = 1.8f;

            ego_std_mat_init(s3, s2, &g_root_mat, s0, &g_root_rot, s1);
            s3->order = 1;

            ego_part_init(s4, &g_effect_root, s3, g_particle_cfg, &g_particle_heap_mgr, 1);

            st->timer = 0;
            st->state++;
        }
        break;
    case 61:
        if (st->timer >= 200) {
            st->state = 10000;
        }
        break;
    case 10000:
        ego_chr_detach(&g_caster_ego_chr);
        ego_chr_restore(&g_caster_ego_chr);
        ego_task_unlink(call->task);
        break;
    }

    st->timer++;
}
