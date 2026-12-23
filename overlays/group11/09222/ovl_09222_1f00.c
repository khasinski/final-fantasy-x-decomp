#include "p6_overlay.h"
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

extern void *D_01B00410;
extern EgoIVec D_01B00880;
extern u_long128 D_01B00A80;
extern EgoVec D_01B00C70;
extern EgoSe D_01B00E50;

extern void func_01B0C458(void *);

static __inline__ void copy_vec(void *dst, u_long128 *src) {
    *(u_long128 *)dst = *src;
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B06D88(&m);
}
static __inline__ void init_ivec(EgoIVec *obj, EgoNode *parent) {
    struct { EgoIVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B08DF0(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B0AAA8(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    func_01B0D330(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    func_01B0CAC0(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    func_01B0CA88(&m);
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
        init_vec(&w->u670, (EgoNode *)D_01B007F8);
        copy_vec(&w->u670.v, &D_01B00A80);

        init_ivec(&w->u6A0, (EgoNode *)D_01B007F8);
        w->u6A0.v.x = D_01B00880.v.x;
        w->u6A0.v.y = D_01B00880.v.y + 0x8000;
        w->u6A0.v.z = D_01B00880.v.z;

        init_mat(&w->u6D0, (EgoNode *)D_01B007F8, (EgoStdMat *)D_01B005D0, &w->u670, &w->u6A0, &D_01B00C70);
        init_part(&w->u570, (EgoNode *)D_01B00818, &w->u6D0, (EgoPartRes *)D_01B0F6FC, (struct HeapMgr *)D_01B0F6D0, 0);

        sub[8] *= -0.2f;
        sub[10] *= -0.2f;

        init_se(&D_01B00E50, (EgoNode *)D_01B007F8, (EgoStdMat *)D_01B00B20, (EgoVec *)D_01B00540, D_01B00410, 1);
        play_se(&D_01B00E50, 0);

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
