#include "common.h"
#include "ego_init.h"
#include "ovl_resident.h"
#include "externs.h"

extern s32 D_01B004DC;
extern s32 D_01B004E0[];

typedef struct {
    u8 pad00[0x18];
    float f18;          /* 0x018 */
    s16 state;          /* 0x01C */
    s16 flag;           /* 0x01E */
    u8 pad20[0x1D0];
    float f1F0;         /* 0x1F0 */
    float f1F4;         /* 0x1F4 */
    float f1F8;         /* 0x1F8 */
    u8 pad1FC[0x14];
    float f210[4];      /* 0x210 */
    EgoNdPart part;     /* 0x220 */
    EgoVec pos;         /* 0x320 (v at 0x340) */
    EgoStdMat mat;      /* 0x350 */
} Obj43D8;

typedef struct {
    EgoTask *unk00;
    Obj43D8 *unk04;
} Arg43D8;

void seed_burst_seed_task(Arg43D8 *a0) {
    u8 pad[0x30];
    Obj43D8 *s4 = a0->unk04;
    (void)pad;

    s4->f18 += 1.0f / 30.0f;
    if (s4->f18 >= 1.0f) {
        s4->state = 1;
    }
    switch (s4->state) {
        case 0:
            if (s4->f18 < 0.02f) {
                break;
            }
            if (s4->flag != 0) {
                if (D_01B00E14 == 0) {
                    MsSetDamage(D_01B004EC, -5, 0);
                }
            } else if (D_01B00E14 != 0) {
                if (D_01B004DC == 0) {
                    MsSetDamage(D_01B004EC, -5, 0);
                    D_01B004DC++;
                }
            } else {
                MsDamageSetMotion(D_01B004F8, D_01B004E0[MsRnd() & 1], 1);
            }
            if (D_01B00E14 == 0) {
                ego_vec_init(&s4->pos, (EgoNode *)D_01B008C8);
                sceVu0CopyVector(&s4->pos.v.x, s4->f210);
                ego_std_mat_init(
                    &s4->mat, (EgoNode *)D_01B008C8, (EgoStdMat *)D_01B006A0,
                    &s4->pos, (EgoIVec *)D_01B00DE0, (EgoVec *)D_01B00DB0
                );
                ego_part_init(
                    &s4->part, (EgoNode *)D_01B008E8, &s4->mat,
                    (EgoPartRes *)D_01B0D1F4, (struct HeapMgr *)D_01B0D1C8, 0
                );
            }
            s4->f1F0 *= -0.01f;
            s4->f1F8 *= -0.01f;
            s4->state = 1;
            /* fallthrough */
        case 1:
            ego_task_unlink(a0->unk00);
            break;
    }
}
