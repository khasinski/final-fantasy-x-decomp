#include "p6_overlay.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} ObjF80_09138_1f18;

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart part20;   /* 0x020 */
    EgoNdPart part120;  /* 0x120 */
    EgoNdPart part220;  /* 0x220 */
    EgoVec pos320;      /* 0x320 */
    EgoVec pos350;      /* 0x350 */
    EgoVec pos380;      /* 0x380 */
    EgoVec scl3B0;      /* 0x3B0 */
    EgoVec scl3E0;      /* 0x3E0 */
    EgoVec scl410;      /* 0x410 */
    EgoStdMat mat440;   /* 0x440 */
    EgoStdMat mat590;   /* 0x590 */
    EgoStdMat mat6E0;   /* 0x6E0 */
    float f830;         /* 0x830 */
    float f834;         /* 0x834 */
    u16 state;          /* 0x838 */
} Work9138_09138_1f18;

typedef struct {
    EgoListItm *w00;
    Work9138_09138_1f18 *work;
} Task9138;

extern s32 D_01B00828;
extern ObjF80_09138_1f18 D_01B00F80;
extern EgoPartRes *D_01B0E3FC;

extern int ego_chr_is_flying(u32);
extern void EgoBgVal_start_fade_with_threshold(void *);
extern void EgoListItm_unlink(void *);

static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B07760(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    func_01B09ED0(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    func_01B0C030(&m);
}
static __inline__ void fade_bg_thresh(ObjF80_09138_1f18 *obj, int mode, float rate, float thresh) {
    struct { ObjF80_09138_1f18 *obj; int mode; float rate; float thresh; } m;
    m.obj = obj; m.mode = mode; m.rate = rate; m.thresh = thresh;
    EgoBgVal_start_fade_with_threshold(&m);
}
static __inline__ void unlink_item(EgoListItm *item) {
    EgoListItm *m = item;
    EgoListItm_unlink(&m);
}

void thundaga_task(Task9138 *a0)
{
    Work9138_09138_1f18 *w = a0->work;
    float t;

    t = w->f830 + (1.0f / 30.0f);
    w->f830 = t;
    switch (w->state) {
    case 0:
        if (t >= w->f834) {
            init_vec(&w->pos350, (EgoNode *)D_01B00C08);

            sceVu0CopyVector(&w->pos350.v, &w->pos380.v);
            if (ego_chr_is_flying(D_01B00838) != 0) {
                w->pos350.v.y += 20.0f;
            } else {
                w->pos350.v.y += 4.0f;
            }

            init_vec(&w->scl3E0, (EgoNode *)D_01B00C08);
            w->scl3E0.v.x = 1.0f;
            w->scl3E0.v.y = 1.0f;
            w->scl3E0.v.z = 1.0f;
            w->scl3E0.v.w = 0.8f * 0.36f;
            init_mat(&w->mat590, (EgoNode *)D_01B00C08, (EgoStdMat *)D_01B009E0, &w->pos350, (EgoIVec *)D_01B00C90, &w->scl3E0);

            init_part(&w->part120, (EgoNode *)D_01B00C28, &w->mat590, D_01B0E3FC, (struct HeapMgr *)D_01B0E3D0, 2);

            MsSetDamage(D_01B00828, -5, 0);
            w->state = 1;
        }
        break;
    case 1:
        if (t >= 1.9f) {
            init_vec(&w->pos320, (EgoNode *)D_01B00C08);

            sceVu0CopyVector(&w->pos320.v, &w->pos380.v);
            w->pos320.v.y -= 50.0f;

            init_vec(&w->scl410, (EgoNode *)D_01B00C08);
            w->scl410.v.x = 1.0f;
            w->scl410.v.y = 1.0f;
            w->scl410.v.z = 1.0f;
            w->scl410.v.w = 0.8f * 0.2f;
            init_mat(&w->mat6E0, (EgoNode *)D_01B00C08, (EgoStdMat *)D_01B009E0, &w->pos320, (EgoIVec *)D_01B00C90, &w->scl410);

            init_part(&w->part220, (EgoNode *)D_01B00C28, &w->mat6E0, D_01B0E3FC, (struct HeapMgr *)D_01B0E3D0, 1);

            w->state++;
        }
        break;
    case 2:
        if (t >= 2.0f) {
            D_01B00F80.f6C = 1.0f;
            D_01B00F80.f68 = 1.0f;
            D_01B00F80.f64 = 1.0f;
            D_01B00F80.f60 = 1.0f;
            D_01B00F80.f38 = 1.0f;
            D_01B00F80.f34 = 1.0f;
            D_01B00F80.f30 = 1.0f;

            fade_bg_thresh(&D_01B00F80, 0, 0.05f, 1.0f);
            unlink_item(a0->w00);
        }
        break;
    }
}
