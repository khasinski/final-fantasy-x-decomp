#include "ego_init.h"

#include "ovl_resident.h"
#include "externs.h"
extern void seed_burst_volley_task(EgoTaskCall *);

extern EgoSe D_01B00E18;
extern EgoVec D_01B00610;
extern float D_01B00A80[4][4];
extern u8 D_01B00B50[];
extern struct Oef2Hdr *D_01B004D8;
extern float D_01B00BD4;

typedef struct {
    EgoTask task;
    float unk18;
    float unk1C;
    s16 unk20;
    u8 pad22[0x80E];
    EgoVec pos;         /* 0x830 */
    EgoVec scl;         /* 0x860 */
    EgoStdMat mat;      /* 0x890 */
    EgoFloat4 unk9E0;   /* 0x9E0 */
} Sub4910;

void seed_burst_volley_start(Sub4910 *a0) {
    float vec[4];

    ego_task_init(&a0->task, seed_burst_volley_task, a0);
    ego_task_push_back((EgoTaskTag *)D_01B008B0, &a0->task);

    a0->unk20 = 0;
    a0->unk18 = 0.0f;
    a0->unk1C = 0.0f;

    ego_vec_init(&a0->pos, (EgoNode *)D_01B008C8);
    vec[0] = 0.0f;
    vec[1] = -7.5f;
    vec[2] = -10.0f;
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(&a0->pos.v, D_01B00A80, vec);

    ego_vec_init(&a0->scl, (EgoNode *)D_01B008C8);
    a0->scl.v.x = 1.0f;
    a0->scl.v.y = 1.0f;
    a0->scl.v.z = 1.0f;
    a0->scl.v.w = 0.35999998f;
    ego_std_mat_init(&a0->mat, (EgoNode *)D_01B008C8, (EgoStdMat *)D_01B006A0, &a0->pos, (EgoIVec *)D_01B00950, &a0->scl);

    ego_se_init(&D_01B00E18, (EgoNode *)D_01B008C8, (EgoStdMat *)D_01B00C00, &D_01B00610, D_01B004D8, 0);
    ego_se_start(&D_01B00E18, 0);

    sceVu0CopyVector(&a0->unk9E0, D_01B00B50);
    a0->unk9E0.y -= D_01B00BD4 * 10.0f;
}
