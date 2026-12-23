#define TARGET_GROUP_SPECIAL_CENTER
#include "ffx/oef2.h"
#include "target_group.h"
#include "ego_objects.h"
#include "ovl_resident.h"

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

extern struct Oef2Hdr *D_01B00848;
extern EgoVec D_01B00A20;
extern EgoStdMat D_01B00AB0;
extern EgoNode D_01B00CF0;
extern EgoNode D_01B00D30;
extern EgoVec D_01B09260[2][8];
extern EgoIVec D_01B09560[2];
extern EgoStdMat D_01B0A040[8];
extern EgoNdPart D_01B0B0C0[8];
extern struct HeapMgr D_01B1E340;
extern EgoPartRes *D_01B1E36C;

extern float MsGetChrWidth(int);

void thors_hammer_hits_task(EgoTaskCall *call)
{
    ThorsHammerHits *w = call->context;
    TargetGroup *targets = w->targets;
    EgoIVec *casterRot = &D_01B09560[0];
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

            if (((w->pending >> i) & 1) && target->h284 != 0) {
                EgoVec *position = &D_01B09260[0][i];
                EgoVec *scale = &D_01B09260[1][i];
                EgoStdMat *mat = &D_01B0A040[i];
                EgoNdPart *part = &D_01B0B0C0[i];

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
                ego_part_init(part, &D_01B00D30, mat, D_01B1E36C, &D_01B1E340, 1);
                ego_se_init(&w->sounds[i], &D_01B00CF0, mat, &D_01B00A20, D_01B00848, 4);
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
