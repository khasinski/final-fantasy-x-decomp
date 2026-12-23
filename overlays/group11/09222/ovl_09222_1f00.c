#include "ego_init.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    u8 pad000[0x2C8];
    u8 u2C8[0x27];
    u8 u2EF;
    u8 pad2F0[0x210];
    u8 pad500[0x20];
    float f520;
    float f524;
    float f528;
    u8 pad52C[0x18];
    u16 u544;
    u16 pad546;
    u16 u548;
    u8 pad54A[0x16];
    s16 s560;
    u8 pad562[0xE];
    EgoNdPart u570;     /* 0x570 */
    EgoVec u670;        /* 0x670 */
    EgoIVec u6A0;       /* 0x6A0 */
    EgoStdMat u6D0;     /* 0x6D0 */
    float f820;         /* 0x820 */
} Work09222;

typedef struct {
    EgoListItm *p00;
    Work09222 *p04;
} Arg8_09222_1f00;

extern struct Oef2Hdr *D_01B00410;
extern EgoIVec D_01B00880;
extern u_long128 D_01B00A80;
extern EgoVec D_01B00C70;
extern EgoSe D_01B00E50;

extern void func_01B0C458(void *);

static __inline__ void copy_vec(void *dst, u_long128 *src) {
    *(u_long128 *)dst = *src;
}

void seed_cannon_shot_task(Arg8_09222_1f00 *ctx)
{
    u32 pad00[12];
    void *m60;
    EgoListItm *m64;
    Work09222 *w = ctx->p04;
    float *sub = (float *)((u8 *)w + 0x500);

    w->f820 += (1.0f / 30.0f);
    if (w->f820 >= 3.0f) {
        w->s560 = 2;
    }

    switch (w->s560) {
    case 0:
        if (w->u548 == 0) {
            break;
        }
        /* fallthrough */
    case 1:
        ego_vec_init(&w->u670, (EgoNode *)D_01B007F8);
        copy_vec(&w->u670.v, &D_01B00A80);

        ego_ivec_init(&w->u6A0, (EgoNode *)D_01B007F8);
        w->u6A0.v.x = D_01B00880.v.x;
        w->u6A0.v.y = D_01B00880.v.y + 0x8000;
        w->u6A0.v.z = D_01B00880.v.z;

        ego_std_mat_init(&w->u6D0, (EgoNode *)D_01B007F8, (EgoStdMat *)D_01B005D0, &w->u670, &w->u6A0, &D_01B00C70);
        ego_part_init(&w->u570, (EgoNode *)D_01B00818, &w->u6D0, (EgoPartRes *)D_01B0F6FC, (struct HeapMgr *)D_01B0F6D0, 0);

        sub[8] *= -0.2f;
        sub[10] *= -0.2f;

        ego_se_init(&D_01B00E50, (EgoNode *)D_01B007F8, (EgoStdMat *)D_01B00B20, (EgoVec *)D_01B00540, D_01B00410, 1);
        ego_se_start(&D_01B00E50, 0);

        MsSetDamage(D_01B00418, -5, 0);
        w->s560 = 2;
        break;
    case 2:
        if (w->u544 != 0) {
            w->u2EF -= 0x10;
            if (w->u2EF == 0) {
                m60 = w->u2C8;
                func_01B0C458(&m60);
                m64 = ctx->p00;
                EgoListItm_unlink(&m64);
            }
        }
        break;
    }
}
