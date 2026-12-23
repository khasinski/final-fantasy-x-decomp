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

extern struct Oef2Hdr *D_01B00848;
extern EgoVec D_01B00A20;
extern EgoStdMat D_01B00AB0;
extern EgoNode D_01B00CF0;
extern EgoNode D_01B00D30;
extern EgoVec D_01B07450[2][8]; /* positions and scales */
extern EgoIVec D_01B07750[2];
extern EgoStdMat D_01B08230[8];
extern EgoNdPart D_01B092B0[8];
extern struct HeapMgr D_01B1C130;
extern EgoPartRes *D_01B1C15C;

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
    EgoIVec *casterRot = &D_01B07750[0];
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
                EgoVec *position = &D_01B07450[0][i];
                EgoVec *scale = &D_01B07450[1][i];
                EgoStdMat *mat = &D_01B08230[i];
                EgoNdPart *part = &D_01B092B0[i];

                ego_vec_init(position, &D_01B00CF0);
                ego_chr_get_ground_pos(&target->character, &position->v);
                position->v.y -= 1.0f;
                position->v.w = 1.0f;
                ego_vec_init(scale, &D_01B00CF0);
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.z = 1.0f;
                scale->v.w = MsGetChrWidth(target->character.id) * (1.0f / 60.0f);
                ego_std_mat_init(mat, &D_01B00CF0, &D_01B00AB0, position, casterRot, scale);
                ego_part_init(part, &D_01B00D30, mat, D_01B1C15C, &D_01B1C130, 1);
                ego_se_init(&w->sounds[i], &D_01B00CF0, mat, &D_01B00A20, D_01B00848, 4);
                ego_se_start(&w->sounds[i], 0);
                TkSetVibrateStream(7, 2, op_oef2_a_get(D_01B00848, 5, 0));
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
