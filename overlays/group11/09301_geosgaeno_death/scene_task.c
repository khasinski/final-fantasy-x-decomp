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
    EgoDeathScene *scene = call->context;

    switch (scene->state) {
    case 0:
        ego_tgts_init(&g_target_group, &g_scene_root, g_effect_id, 0, 1);
        {
            EgoChr *p = &g_caster_ego_chr;
            u32 t = g_caster_id;
            ego_chr_init(p, &g_scene_root, t, 0);
        }
        scene->state = 10;
        /* fallthrough */
    case 10: {
        EgoVec *position;
        EgoVec *scale;
        EgoStdMat *mat;
        EgoNdPart *part;
        EgoNode *root;
        EgoChr *caster;

        caster = &g_caster_ego_chr;
        MsEffectSetMotion(g_caster_id, 74);
        root = &g_scene_root;
        position = &g_start_part_vecs[0];
        mat = &g_start_part_mat;
        part = &g_start_part;
        scale = &g_start_part_vecs[1];

        ego_vec_init(position, root);
        call_get_center_pos(caster, &position->v);
        position->v.w = 1.0f;

        ego_vec_init(scale, root);
        scale->v.x = 1.0f;
        scale->v.y = 1.0f;
        scale->v.z = 1.0f;
        scale->v.w = 0.26f;

        ego_std_mat_init(mat, root, &g_root_mat, position, &g_root_rot, scale);
        mat->order = 1;

        ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 0);
        Ch_EffectSetEffectLevel((Chr *)caster->chr, Ch_EffectGetEffectLevel((Chr *)caster->chr) & ~3);

        ego_se_init(&g_start_se, root, mat, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&g_start_se, 0);

        scene->timer = 0;
        scene->state = 30;
        break;
    }
    case 30:
        if (scene->timer >= 170) {
            ego_chr_set_transparent(&g_caster_ego_chr, 0.0f, 10);
            scene->timer = 0;
            scene->state = 60;
        }
        break;
    case 60:
        if (scene->timer >= 0) {
            EgoVec *position = &g_vanish_part_vecs[0];
            EgoVec *scale = &g_vanish_part_vecs[1];
            EgoNode *root = &g_scene_root;
            EgoStdMat *mat = &g_vanish_part_mat;
            EgoNdPart *part = &g_vanish_part;

            ego_vec_init(position, root);
            call_get_center_pos(&g_caster_ego_chr, &position->v);
            position->v.y += 10.0f;
            position->v.w = 1.0f;

            ego_vec_init(scale, root);
            scale->v.x = 1.0f;
            scale->v.y = 1.0f;
            scale->v.z = 1.0f;
            scale->v.w = 1.8f;

            ego_std_mat_init(mat, root, &g_root_mat, position, &g_root_rot, scale);
            mat->order = 1;

            ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 1);

            scene->timer = 0;
            scene->state++;
        }
        break;
    case 61:
        if (scene->timer >= 200) {
            scene->state = 10000;
        }
        break;
    case 10000:
        ego_chr_detach(&g_caster_ego_chr);
        ego_chr_restore(&g_caster_ego_chr);
        ego_task_unlink(call->task);
        break;
    }

    scene->timer++;
}
