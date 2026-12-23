#include "common.h"
#include "ego_init.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    EgoTask task;        /* 0x000 */
    u8 pad018[8];
    EgoVec s020;         /* 0x020 (v at 0x040..0x04C) */
    EgoVec s050;         /* 0x050 (v at 0x070..0x07C) */
    EgoVec s080;         /* 0x080 (v at 0x0A0..0x0AC) */
    EgoIVec s0B0;        /* 0x0B0 (v at 0x0D0..0x0DC) */
    EgoStdMat s0E0;      /* 0x0E0 */
    EgoStdMat s230;      /* 0x230 */
    EgoNdPart s380;      /* 0x380 */
    int w480;            /* 0x480 */
    float f484;          /* 0x484 */
    float f488;          /* 0x488 */
    u8 pad48C[8];
    float f494;          /* 0x494 */
    u8 pad498[0x10];
    int w4A8;            /* 0x4A8 */
    int w4AC;            /* 0x4AC */
} Obj9247;

extern EgoVec D_01B009B0;
extern EgoIVec D_01B009E0;
extern EgoStdMat D_01B00A10;
extern void meteor_rock_task(EgoTaskCall *);

void meteor_rock_start(Obj9247 *obj, void *a1, int a2, int a3, int a4)
{
    ego_task_init(&obj->task, meteor_rock_task, obj);
    ego_task_push_back((EgoTaskTag *)D_01B00C20, &obj->task);

    obj->w480 = a3;
    obj->w4A8 = a4;

    ego_vec_init(&obj->s050, (EgoNode *)D_01B00C38);
    sceVu0CopyVector(&obj->s050.v.x, a1);
    obj->s050.v.x += (frnd() - 1.49f) * 70.0f;
    obj->s050.v.y -= 0.2f;
    obj->s050.v.z += (frnd() - 1.49f) * 70.0f;
    obj->s050.v.w = 1.0f;

    ego_ivec_init(&obj->s0B0, (EgoNode *)D_01B00C38);
    obj->s0B0.v.x = 0;
    obj->s0B0.v.y = a2 - 16384;
    obj->s0B0.v.z = (MsRnd() & 0x400) + 1308;

    ego_std_mat_init(
        &obj->s230, (EgoNode *)D_01B00C38, &D_01B00A10,
        &obj->s050, &obj->s0B0, &D_01B009B0
    );

    ego_vec_init(&obj->s020, (EgoNode *)D_01B00C38);
    obj->f484 = obj->s050.v.y;
    obj->s020.v.x = 0.0f;
    obj->s020.v.y = -200.0f;
    obj->s020.v.z = 0.0f;
    obj->s020.v.w = 1.0f;

    obj->f488 = frnd() - 0.99f;

    ego_vec_init(&obj->s080, (EgoNode *)D_01B00C38);
    obj->s080.v.x = 1.0f;
    obj->s080.v.y = 1.0f;
    obj->s080.v.z = 1.0f;
    obj->s080.v.w = obj->f488 * 1.5f + 0.5f;

    ego_std_mat_init(
        &obj->s0E0, (EgoNode *)D_01B00C38, &obj->s230,
        &obj->s020, &D_01B009E0, &obj->s080
    );

    obj->f494 = (1.0f - obj->f488) * 3.0f + 3.0f;

    ego_part_init(
        &obj->s380, (EgoNode *)D_01B00C58, &obj->s0E0,
        (EgoPartRes *)D_01B0F77C, (struct HeapMgr *)D_01B0F750, 2
    );

    obj->w4AC = 0;
}
