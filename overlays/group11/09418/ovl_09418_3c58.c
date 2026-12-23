#include "collapse_scene.h"

/* Position that follows a character. */
typedef struct ChrFollowPos {
    EgoVec position;
    u8 pad30[0x14];
    u8 b44;
    u8 pad45[0x0B];
} ChrFollowPos;

typedef struct CollapseDebris {
    EgoTask task;
    u8 pad18[8];
    EgoChr chr;                 /* 0x20 */
    ChrFollowPos chrPos;        /* 0xC0 */
    u32 state;                  /* 0x110 */
    u32 frames;                 /* 0x114 */
} CollapseDebris;

extern EgoNdPart D_01B00CA0;
extern EgoNdPart D_01B00DA0[2];
extern EgoIVec D_01B015A0;
extern EgoStdMat D_01B01BD0;
extern EgoStdMat D_01B01D20[2];

extern void func_01B08F88(void *);

static __inline__ void chr_follow_pos_init(ChrFollowPos *position, EgoNode *parent, EgoChr *chr)
{
    struct { ChrFollowPos *position; EgoNode *parent; EgoChr *chr; } m;
    m.position = position;
    m.parent = parent;
    m.chr = chr;
    func_01B08F88(&m);
}

void geosgano_collapse_debris_task(EgoTaskCall *call)
{
    CollapseDebris *debris = call->context;
    int i;

    switch (debris->state) {
    case 0:
        ego_chr_init(&debris->chr, &D_01B00B58, 0, 1);
        chr_follow_pos_init(&debris->chrPos, &D_01B00B58, &debris->chr);
        debris->chrPos.b44 = 1;
        debris->state = 10;
        debris->frames = 0;
        break;
    case 10:
        if (debris->frames < 4) {
            break;
        }
        debris->state = 11;
    case 11:
        if (debris->frames < 80) {
            break;
        }
        ego_vec_init(&D_01B016F0[1], &D_01B00B58);
        D_01B016F0[1].v.x = 1.0f;
        D_01B016F0[1].v.y = 1.0f;
        D_01B016F0[1].v.z = 1.0f;
        D_01B016F0[1].v.w = 0.06000000238f;

        ego_vec_init(&D_01B016F0[2], &D_01B00B58);
        sceVu0CopyVector(&D_01B016F0[2].v, &debris->chrPos.position.v);
        D_01B016F0[2].v.y = Sg_GetSuimen() - 20.1f;
        ego_std_mat_init(&D_01B01BD0, &D_01B00B58, &D_01B00930, &D_01B016F0[2], &D_01B00900, &D_01B016F0[1]);
        ego_part_init(&D_01B00CA0, &D_01B00B78, &D_01B01BD0, D_01B0F4FC, &D_01B0F4D0, 2);

        debris->state++;
        break;
    case 12:
        if (debris->chrPos.position.v.y < Sg_GetSuimen()) {
            break;
        }
        ego_part_free(&D_01B00CA0);
        ego_part_release(&D_01B00CA0);
        for (i = 0; i < 7; i++) {
            ego_part_free(&D_01B005E4[i]);
            ego_part_release(&D_01B005E4[i]);
        }

        ego_vec_init(&D_01B016F0[3], &D_01B00B58);
        D_01B016F0[3].v.x = 1.0f;
        D_01B016F0[3].v.y = 1.0f;
        D_01B016F0[3].v.z = 1.0f;
        D_01B016F0[3].v.w = 0.1f;

        ego_vec_init(&D_01B016F0[4], &D_01B00B58);
        sceVu0CopyVector(&D_01B016F0[4].v, &debris->chrPos.position.v);
        D_01B016F0[4].v.y += D_01B016F0[3].v.y * 30.0f;
        ego_std_mat_init(&D_01B01D20[0], &D_01B00B58, &D_01B00930, &D_01B016F0[4], &D_01B00900, &D_01B016F0[3]);
        ego_part_init(&D_01B00DA0[0], &D_01B00B78, &D_01B01D20[0], D_01B0F4FC, &D_01B0F4D0, 0);

        D_01B016F0[5].v.x = -101.5192413f;
        D_01B016F0[5].v.y = -140.0f;
        D_01B016F0[5].v.z = 119.7922821f;
        D_01B015A0.v.x = 0;
        D_01B015A0.v.y = -33280;
        D_01B015A0.v.z = 0;
        ego_part_init(&D_01B00DA0[1], &D_01B00B78, &D_01B01D20[1], D_01B0F4FC, &D_01B0F4D0, 9);

        debris->state = 10000;
        break;
    case 10000:
        ego_task_unlink(call->task);
        break;
    }
    debris->frames++;
}
