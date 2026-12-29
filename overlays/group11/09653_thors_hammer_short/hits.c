#include "ffx/oef2.h"
#include "group11/09199_thors_hammer/thors_hammer_short_scene_work.h"
#include "shared/battle/resident_api.h"

extern EgoVec g_target_part_vecs[2][8];         /* positions and scales of the hits */
extern EgoStdMat g_target_part_mats[8];
extern EgoNdPart g_target_parts[8];

extern float MsGetChrWidth(int);
extern void EgoTgts_start_fall(void *);

/* The targets fall back to the ground. */
static __inline__ void ego_tgts_start_fall(TargetGroup *group, int mode, float rate)
{
    struct { TargetGroup *group; int mode; float rate; } m;
    m.group = group;
    m.mode = mode;
    m.rate = rate;
    EgoTgts_start_fall(&m);
}

void thors_hammer_short_hits_task(EgoTaskCall *call)
{
    ShortHits *work = call->context;
    TargetGroup *targets = work->targets;
    EgoIVec *rotation = &targets->rotation;
    EgoIVec *casterRot = &g_scene_rots[0];
    int i;

    switch (work->state) {
    case 0:
        break;

    case 30:
        work->frames = 0;
        work->state = 31;
        break;
    case 31:
        break;

    case 10:
        rotation->v.x -= 0x200;
        rotation->v.y -= 0x200;
        break;

    case 20:
        ego_tgts_start_fall(targets, 0, 0.5f);
        work->pending = 7;
        work->state++;
        /* fallthrough */
    case 21:
        for (i = 0; i < targets->count; i++) {
            Target *target = &targets->targets[i];

            if (((work->pending >> i) & 1) && target->bounces != 0) {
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
                TkSetVibrateStream(7, 2, op_oef2_a_get(g_effect_oef2, OEF2_TABLE_VIBRATIONS, 0));
                ego_se_init(&work->sounds[i], &g_scene_root, mat, &g_root_pos, g_effect_oef2, 4);
                ego_se_start(&work->sounds[i], 0);
                work->pending &= ~(1 << i);
            }
        }
        if (work->pending == 0) {
            work->state++;
        }
        break;
    case 22:
        break;

    case 10000:
        ego_task_unlink(call->task);
        break;
    }

    work->stateFrames++;
    work->frames++;
}
