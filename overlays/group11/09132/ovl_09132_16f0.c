#include "ego_init.h"

extern void ego_multi_hit_strike_damage_fade_task_05s(EgoTaskCall *);
extern int ego_chr_is_flying(int);
extern void fn_ovl_5e90(void *msg);
extern void EgoBgVal_start_fade(void *msg);

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9132Light;

extern EgoTaskTag g_ovl_dat_850;
extern EgoNode g_ovl_dat_868;
extern EgoChr g_ovl_dat_920;
extern u8 g_ovl_b_4a0;
extern EgoStdMat g_ovl_dat_640;
extern EgoIVec g_ovl_dat_610;
extern EgoNode g_ovl_dat_888;
extern EgoPartRes *g_ovl_ptr_b0dc;
extern struct HeapMgr g_ovl_dat_b0b0;
extern struct Oef2Hdr *g_ovl_ptr_488;
extern EgoSe g_ovl_dat_8a8;
extern EgoVec g_ovl_dat_5b0;
extern Ovl9132Light g_ovl_dat_d50;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec scl;         /* 0x120 */
    EgoVec pos;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9124Eff_09132_16f0;

static __inline__ void init_bg(Ovl9132Light *obj, EgoNode *parent) {
    struct { Ovl9132Light *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_5e90(&m);
}
static __inline__ void fade_bg(Ovl9132Light *obj, int mode, float rate) {
    struct { Ovl9132Light *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void watera_start(Ovl9124Eff_09132_16f0 *eff)
{
    ego_task_init(&eff->task, ego_multi_hit_strike_damage_fade_task_05s, eff);
    ego_task_push_back(&g_ovl_dat_850, &eff->task);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    ego_chr_init(&g_ovl_dat_920, &g_ovl_dat_868, g_ovl_b_4a0, 0);

    ego_vec_init(&eff->pos, &g_ovl_dat_868);
    ego_vec_init(&eff->scl, &g_ovl_dat_868);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 1.1f;
    ego_std_mat_init(&eff->mat, &g_ovl_dat_868, &g_ovl_dat_640, &eff->pos, &g_ovl_dat_610, &eff->scl);

    if (ego_chr_is_flying(g_ovl_b_4a0) != 0) {
        ego_chr_get_optpos17_grounded(&g_ovl_dat_920, &eff->pos.v, 0);
        ego_part_init(&eff->part, &g_ovl_dat_888, &eff->mat, g_ovl_ptr_b0dc, &g_ovl_dat_b0b0, 1);
    } else {
        ego_chr_get_optpos17_grounded(&g_ovl_dat_920, &eff->pos.v, 1);
        eff->pos.v.y -= 0.2f;
        ego_part_init(&eff->part, &g_ovl_dat_888, &eff->mat, g_ovl_ptr_b0dc, &g_ovl_dat_b0b0, 0);
    }

    ego_se_init(&g_ovl_dat_8a8, &g_ovl_dat_868, &eff->mat, &g_ovl_dat_5b0, g_ovl_ptr_488, 0);
    ego_se_start(&g_ovl_dat_8a8, 0);

    init_bg(&g_ovl_dat_d50, &g_ovl_dat_888);

    g_ovl_dat_d50.f6C = 0.5f;
    g_ovl_dat_d50.f68 = 0.5f;
    g_ovl_dat_d50.f64 = 0.5f;
    g_ovl_dat_d50.f60 = 0.5f;
    g_ovl_dat_d50.f38 = 0.5f;
    g_ovl_dat_d50.f34 = 0.5f;
    g_ovl_dat_d50.f30 = 0.5f;
    fade_bg(&g_ovl_dat_d50, 0, 0.1f);
}
