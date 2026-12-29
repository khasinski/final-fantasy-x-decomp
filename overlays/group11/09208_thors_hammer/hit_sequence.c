#define TARGET_GROUP_SPECIAL_CENTER
#include "ffx/oef2.h"
#include "shared/ego/character/target_group.h"
#include "shared/ego/objects.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoTask task;
    u32 state;
    TargetGroup *targets;
    u8 pad20[0x0C];
    int stateFrames;            /* 0x2C */
    int frames;                 /* 0x30 */
    int pending;                /* 0x34 */
    EgoSe sounds[8];
} ThorsHammerHits;

extern struct Oef2Hdr *g_effect_oef2;
extern EgoVec g_root_pos;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoVec g_target_part_vecs[2][8];
extern EgoIVec g_scene_rots[2];
extern EgoStdMat g_target_part_mats[8];
extern EgoNdPart g_target_parts[8];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern float MsGetChrWidth(int);

void thors_hammer_hits_task(EgoTaskCall *call)
{
    ThorsHammerHits *w = call->context;
    TargetGroup *targets = w->targets;
    EgoIVec *casterRot = &g_scene_rots[0];
    int i;

    switch (w->state) {
    case 0:
        w->state = 1;
        break;
    case 1:
        break;

    case 30:
        w->frames = 0;
        w->state = 31;
        /* fallthrough */
    case 31:
        if (w->frames >= 20) {
            w->state++;
        }
        break;
    case 32:
        break;

    case 10:
        w->frames = 0;
        w->state = 11;
        /* fallthrough */
    case 11:
        if (w->frames >= 90) {
            w->state++;
        }
        break;
    case 12:
        break;

    case 20:
        w->pending = 7;
        w->state = 21;
        /* fallthrough */
    case 21:
        for (i = 0; i < targets->count; i++) {
            Target *target = &targets->targets[i];

            if (((w->pending >> i) & 1) && target->bounces != 0) {
                EgoVec *position = &g_target_part_vecs[0][i];
                EgoVec *scale = &g_target_part_vecs[1][i];
                EgoStdMat *mat = &g_target_part_mats[i];
                EgoNdPart *part = &g_target_parts[i];

                ego_vec_init(position, &g_scene_root);
                ego_chr_get_ground_pos(&target->character, &position->v);
                position->v.y -= 1.0f;
                position->v.w = 1.0f;
                ego_vec_init(scale, &g_scene_root);
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.z = 1.0f;
                scale->v.w = MsGetChrWidth(target->character.id) * (1.0f / 60.0f);
                ego_std_mat_init(mat, &g_scene_root, &g_root_mat, position, casterRot, scale);
                ego_part_init(part, &g_effect_root, mat, g_particle_cfg, &g_particle_heap_mgr, 1);
                ego_se_init(&w->sounds[i], &g_scene_root, mat, &g_root_pos, g_effect_oef2, 4);
                ego_se_start(&w->sounds[i], 0);
                w->pending &= ~(1 << i);
            }
        }
        if (w->pending == 0) {
            w->state++;
        }
        break;
    case 22:
        break;

    case 10000:
        ego_task_unlink(call->task);
        break;
    }

    w->frames++;
    w->stateFrames++;
}
