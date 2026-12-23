#include "ego_init.h"
#include "externs.h"

extern void ego_multi_hit_strike_damage_task_05s(EgoTaskCall *);
extern int ego_chr_is_flying(int);

extern EgoChr g_ovl_dat_920;
extern u8 g_ovl_b_4a0;
extern EgoStdMat g_ovl_dat_640;
extern EgoIVec g_ovl_dat_610;
extern EgoSe g_ovl_dat_8a8[2];
extern EgoVec g_ovl_dat_5b0;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec scl;         /* 0x120 */
    EgoVec pos;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9124Eff_09124_1338;

void water_start(Ovl9124Eff_09124_1338 *eff)
{
    ego_task_init(&eff->task, ego_multi_hit_strike_damage_task_05s, eff);
    ego_task_push_back((EgoTaskTag *)g_ovl_dat_850, &eff->task);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    ego_chr_init(&g_ovl_dat_920, (EgoNode *)g_ovl_dat_868, g_ovl_b_4a0, 0);

    ego_vec_init(&eff->pos, (EgoNode *)g_ovl_dat_868);
    ego_vec_init(&eff->scl, (EgoNode *)g_ovl_dat_868);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 1.1f;
    ego_std_mat_init(&eff->mat, (EgoNode *)g_ovl_dat_868, &g_ovl_dat_640, &eff->pos, &g_ovl_dat_610, &eff->scl);

    if (ego_chr_is_flying(g_ovl_b_4a0) != 0) {
        ego_chr_get_optpos17_grounded(&g_ovl_dat_920, &eff->pos.v, 0);
        ego_part_init(&eff->part, (EgoNode *)g_ovl_dat_888, &eff->mat, (EgoPartRes *)g_ovl_ptr_b0dc, (struct HeapMgr *)g_ovl_dat_b0b0, 1);
    } else {
        ego_chr_get_optpos17_grounded(&g_ovl_dat_920, &eff->pos.v, 1);
        eff->pos.v.y -= 0.2f;
        ego_part_init(&eff->part, (EgoNode *)g_ovl_dat_888, &eff->mat, (EgoPartRes *)g_ovl_ptr_b0dc, (struct HeapMgr *)g_ovl_dat_b0b0, 0);
    }

    ego_se_init(&g_ovl_dat_8a8[0], (EgoNode *)g_ovl_dat_868, &eff->mat, &g_ovl_dat_5b0, (struct Oef2Hdr *)g_ovl_ptr_488, 0);
    ego_se_start(&g_ovl_dat_8a8[0], 0);

    ego_se_init(&g_ovl_dat_8a8[1], (EgoNode *)g_ovl_dat_868, &eff->mat, &g_ovl_dat_5b0, (struct Oef2Hdr *)g_ovl_ptr_488, 1);
    ego_se_start(&g_ovl_dat_8a8[1], 0);
}
