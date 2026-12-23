#include "p6_overlay.h"
#include "ovl_resident.h"
#include "externs.h"

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart d[4];     /* 0x020 */
    EgoVec a[4];        /* 0x420 */
    EgoVec basePos;     /* 0x4E0 */
    EgoVec b[4];        /* 0x510 */
    EgoStdMat c[4];     /* 0x5D0 */
    float fB10;         /* 0xB10 */
    int wB14;           /* 0xB14 */
} Ovl9120Eff;

typedef struct {
    EgoListItm *self;
    Ovl9120Eff *eff;
} Ovl9120Task;

extern float g_ovl_tbl_0378[];
extern int g_ovl_p38c;
extern EgoIVec g_ovl_dat_0510;
extern EgoPartRes *g_ovl_res;
extern struct HeapMgr g_ovl_mgr;

extern void fn_ovl_7408(void *msg);
extern void fn_ovl_9568(void *msg);
extern void EgoListItm_unlink(void *msg);

static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_6280(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    fn_ovl_7408(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    fn_ovl_9568(&m);
}
static __inline__ void unlink_item(EgoListItm *item) {
    EgoListItm *m = item;
    EgoListItm_unlink(&m);
}

void fire_burst_task(Ovl9120Task *task) {
    Ovl9120Eff *eff = task->eff;

    eff->fB10 += 1.0f / 30.0f;
    if (eff->fB10 >= g_ovl_tbl_0378[eff->wB14]) {
        if (eff->wB14 >= 2) {
            MsSetDamage(g_ovl_p38c, -5, 0);
        }

        init_vec(&eff->a[eff->wB14], (EgoNode *)g_ovl_dat_0768);
        sceVu0CopyVector(&eff->a[eff->wB14].v, &eff->basePos.v);

        eff->a[eff->wB14].v.x += (frnd() - 1.0f) * 8.0f - 4.0f;
        eff->a[eff->wB14].v.y += 2.5f - (frnd() - 1.0f) * 7.0f;
        eff->a[eff->wB14].v.z += (frnd() - 1.0f) * 8.0f - 4.0f;
        eff->a[eff->wB14].v.w = 1.0f;

        init_vec(&eff->b[eff->wB14], (EgoNode *)g_ovl_dat_0768);
        eff->b[eff->wB14].v.x = 1.0f;
        eff->b[eff->wB14].v.y = 1.0f;
        eff->b[eff->wB14].v.z = 1.0f;
        eff->b[eff->wB14].v.w = (frnd() - 1.0f) * 0.6f + 0.9f;

        init_mat(&eff->c[eff->wB14], (EgoNode *)g_ovl_dat_0768, (EgoStdMat *)g_ovl_dat_0540, &eff->a[eff->wB14], &g_ovl_dat_0510, &eff->b[eff->wB14]);
        init_part(&eff->d[eff->wB14], (EgoNode *)g_ovl_dat_0788, &eff->c[eff->wB14], g_ovl_res, &g_ovl_mgr, 0);

        eff->wB14++;
        if (eff->wB14 >= 4) {
            unlink_item(task->self);
        }
    }
}
