#include "ffx/oef2.h"
#include "target_group.h"
#include "ego_init.h"
#include "ovl_resident.h"

typedef struct {
    EgoTask task;
    u32 state;
    TargetGroup *targets;
    u8 pad20[0x0C];
    int stateFrames;
    int frames;
    int pending;                /* one bit per target still falling */
    EgoSe sounds[8];
} IxionHits;

extern struct Oef2Hdr *g_effect_oef2;
extern EgoVec g_root_pos;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoVec g_target_part_vecs[2][8]; /* positions and scales */
extern EgoIVec g_scene_rots[2];
extern EgoStdMat g_target_part_mats[8];
extern EgoNdPart g_target_parts[8];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern float MsGetChrWidth(int);
extern void EgoTgts_start_fall(void *);

static inline void ego_tgts_start_fall(TargetGroup *group, int mode, float rate)
{
    struct { TargetGroup *group; int mode; float rate; } m;
    m.group = group;
    m.mode = mode;
    m.rate = rate;
    EgoTgts_start_fall(&m);
}

void ixion_thors_hammer_hits_task(EgoTaskCall *call)
{
    IxionHits *w = call->context;
    TargetGroup *targets = w->targets;
    EgoVec *center = &targets->center;
    EgoIVec *rotation = &targets->rotation;
    EgoIVec *casterRot = &g_scene_rots[0];
    int i;

    switch (w->state) {
    case 0:
    case 1:
        break;
    case 30:
        targets->flags |= 2;
        w->frames = 0;
        w->state++;
        /* fallthrough */
    case 31:
        if (w->frames >= 20) {
            w->state++;
        }
        break;
    case 32:
        break;

    case 10:
        targets->flags |= 2;
        w->frames = 0;
        w->state++;
        /* fallthrough */
    case 11:
        center->v.y -= 0.5f;
        if (w->frames >= 40) {
            w->state++;
        }
        break;
    case 12:
        rotation->v.x -= 0x200;
        rotation->v.y -= 0x200;
        center->v.y -= 1.0f;
        if (w->frames >= 130) {
            w->state++;
        }
        break;
    case 13:
        rotation->v.x -= 0x200;
        rotation->v.y -= 0x200;
        break;

    case 20:
        ego_tgts_start_fall(targets, 0, 0.5f);
        w->pending = 7;
        w->state++;
        /* fallthrough */
    case 21:
        for (i = 0; i < targets->count; i++) {
            Target *target = &targets->targets[i];

            if (((w->pending >> i) & 1) && target->h284 != 0) {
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
                TkSetVibrateStream(7, 2, op_oef2_a_get(g_effect_oef2, 5, 0));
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
