#include "ffx/oef2.h"
#include "thors_hammer.h"
#include "ovl_resident.h"

extern EgoVec D_01B07460[2][8];         /* positions and scales of the hits */
extern EgoStdMat D_01B08240[8];
extern EgoNdPart D_01B092C0[8];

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
    ShortHits *w = call->context;
    TargetGroup *targets = w->targets;
    EgoIVec *rotation = &targets->rotation;
    EgoIVec *casterRot = &D_01B07760[0];
    int i;

    switch (w->state) {
    case 0:
        break;

    case 30:
        w->frames = 0;
        w->state = 31;
        break;
    case 31:
        break;

    case 10:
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
                EgoVec *position = &D_01B07460[0][i];
                EgoVec *scale = &D_01B07460[1][i];
                EgoStdMat *mat = &D_01B08240[i];
                EgoNdPart *part = &D_01B092C0[i];

                ego_vec_init(position, &D_01B00D00);
                ego_chr_get_ground_pos(&target->character, &position->v);
                position->v.y -= 1.0f;
                position->v.w = 1.0f;
                ego_vec_init(scale, &D_01B00D00);
                scale->v.x = 1.0f;
                scale->v.y = 1.0f;
                scale->v.z = 1.0f;
                scale->v.w = MsGetChrWidth(target->character.id) * (1.0f / 60.0f);
                ego_std_mat_init(mat, &D_01B00D00, &D_01B00AC0, position, casterRot, scale);
                ego_part_init(part, &D_01B00D40, mat, D_01B1B71C, &D_01B1B6F0, 1);
                TkSetVibrateStream(7, 2, op_oef2_a_get(D_01B00848, 5, 0));
                ego_se_init(&w->sounds[i], &D_01B00D00, mat, &D_01B00A30, D_01B00848, 4);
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

    w->stateFrames++;
    w->frames++;
}
