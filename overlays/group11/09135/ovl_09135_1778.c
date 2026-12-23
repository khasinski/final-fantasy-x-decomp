#include "ego_init.h"
#include "externs.h"

extern void firaga_uw_task(EgoTaskCall *);
extern void fn_ovl_5ee0(void *msg);
extern void EgoBgVal_start_fade(void *msg);

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9135Light;

extern EgoChr g_ovl_dat_0b90;
extern EgoNode g_ovl_dat_08b8;
extern EgoIVec g_ovl_dat_0940;
extern EgoPartRes *g_ovl_res;
extern struct HeapMgr g_ovl_mgr;
extern EgoSe g_ovl_dat_0b20[2];
extern Ovl9135Light g_ovl_light;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec pos;         /* 0x120 */
    EgoVec scl;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9135Eff;

static __inline__ void init_bg(Ovl9135Light *obj, EgoNode *parent) {
    struct { Ovl9135Light *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_5ee0(&m);
}
static __inline__ void fade_bg(Ovl9135Light *obj, int mode, float rate) {
    struct { Ovl9135Light *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void firaga_uw_start(Ovl9135Eff *eff) {
    ego_task_init(&eff->task, firaga_uw_task, eff);
    ego_task_push_back((EgoTaskTag *)g_ovl_dat_08a0, &eff->task);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    ego_chr_init(&g_ovl_dat_0b90, &g_ovl_dat_08b8, g_ovl_b4f0, 0);

    ego_vec_init(&eff->pos, &g_ovl_dat_08b8);
    ego_chr_get_optpos17_grounded(&g_ovl_dat_0b90, &eff->pos.v, 0);

    ego_vec_init(&eff->scl, &g_ovl_dat_08b8);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 0.9f;
    ego_std_mat_init(&eff->mat, &g_ovl_dat_08b8, (EgoStdMat *)g_ovl_dat_0690, &eff->pos, &g_ovl_dat_0940, &eff->scl);

    ego_part_init(&eff->part, (EgoNode *)g_ovl_dat_08d8, &eff->mat, g_ovl_res, &g_ovl_mgr, 0);

    ego_se_init(&g_ovl_dat_0b20[0], &g_ovl_dat_08b8, &eff->mat, &eff->pos, (struct Oef2Hdr *)g_ovl_p4d8, 0);
    ego_se_start(&g_ovl_dat_0b20[0], 0);

    ego_se_init(&g_ovl_dat_0b20[1], &g_ovl_dat_08b8, &eff->mat, &eff->pos, (struct Oef2Hdr *)g_ovl_p4d8, 1);
    ego_se_start(&g_ovl_dat_0b20[1], 0);

    init_bg(&g_ovl_light, (EgoNode *)g_ovl_dat_08d8);

    g_ovl_light.f30 = g_ovl_light.f60 = 0.5f;
    g_ovl_light.f38 = g_ovl_light.f64 = g_ovl_light.f68 = g_ovl_light.f6C = 1.0f / 3.0f;
    g_ovl_light.f34 = 1.0f / 3.0f;
    fade_bg(&g_ovl_light, 0, 0.1f);
}
