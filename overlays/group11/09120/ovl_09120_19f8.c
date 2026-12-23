#include "ego_init.h"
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

extern float g_ovl_tbl_0378[];
extern int g_ovl_p38c;
extern EgoIVec g_ovl_dat_0510;
extern EgoPartRes *g_ovl_res;
extern struct HeapMgr g_ovl_mgr;

void fire_burst_task(EgoTaskCall *task) {
    Ovl9120Eff *eff = (Ovl9120Eff *)task->context;

    eff->fB10 += 1.0f / 30.0f;
    if (eff->fB10 >= g_ovl_tbl_0378[eff->wB14]) {
        if (eff->wB14 >= 2) {
            MsSetDamage(g_ovl_p38c, -5, 0);
        }

        ego_vec_init(&eff->a[eff->wB14], (EgoNode *)g_ovl_dat_0768);
        sceVu0CopyVector(&eff->a[eff->wB14].v, &eff->basePos.v);

        eff->a[eff->wB14].v.x += (frnd() - 1.0f) * 8.0f - 4.0f;
        eff->a[eff->wB14].v.y += 2.5f - (frnd() - 1.0f) * 7.0f;
        eff->a[eff->wB14].v.z += (frnd() - 1.0f) * 8.0f - 4.0f;
        eff->a[eff->wB14].v.w = 1.0f;

        ego_vec_init(&eff->b[eff->wB14], (EgoNode *)g_ovl_dat_0768);
        eff->b[eff->wB14].v.x = 1.0f;
        eff->b[eff->wB14].v.y = 1.0f;
        eff->b[eff->wB14].v.z = 1.0f;
        eff->b[eff->wB14].v.w = (frnd() - 1.0f) * 0.6f + 0.9f;

        ego_std_mat_init(
            &eff->c[eff->wB14], (EgoNode *)g_ovl_dat_0768, (EgoStdMat *)g_ovl_dat_0540,
            &eff->a[eff->wB14], &g_ovl_dat_0510, &eff->b[eff->wB14]
        );
        ego_part_init(
            &eff->d[eff->wB14], (EgoNode *)g_ovl_dat_0788, &eff->c[eff->wB14],
            g_ovl_res, &g_ovl_mgr, 0
        );

        eff->wB14++;
        if (eff->wB14 >= 4) {
            ego_task_unlink(task->task);
        }
    }
}
