#include "ego_init.h"

extern void firaga_task(EgoTaskCall *);
extern void fn_ovl_5ff8(void *msg);
extern void EgoBgVal_start_fade(void *msg);

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9130Light;

extern EgoTaskTag g_ovl_dat_9c0;
extern EgoChr g_ovl_dat_cb0;
extern u8 g_ovl_b_608;
extern EgoNode g_ovl_dat_9d8;
extern EgoStdMat g_ovl_dat_7b0;
extern EgoIVec g_ovl_dat_a60;
extern EgoPartRes *g_ovl_ptr_d94c;
extern EgoNode g_ovl_dat_9f8;
extern struct HeapMgr g_ovl_dat_d920;
extern struct Oef2Hdr *g_ovl_ptr_5f0;
extern EgoSe g_ovl_dat_c40[2];
extern Ovl9130Light g_ovl_dat_d50;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec pos;         /* 0x120 */
    EgoVec scl;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9130Eff;

static __inline__ void init_bg(Ovl9130Light *obj, EgoNode *parent) {
    struct { Ovl9130Light *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_5ff8(&m);
}
static __inline__ void fade_bg(Ovl9130Light *obj, int mode, float rate) {
    struct { Ovl9130Light *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void firaga_start(Ovl9130Eff *eff) {
    ego_task_init(&eff->task, firaga_task, eff);
    ego_task_push_back(&g_ovl_dat_9c0, &eff->task);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    ego_chr_init(&g_ovl_dat_cb0, &g_ovl_dat_9d8, g_ovl_b_608, 0);

    ego_vec_init(&eff->pos, &g_ovl_dat_9d8);
    ego_chr_get_optpos17_grounded(&g_ovl_dat_cb0, &eff->pos.v, 0);

    ego_vec_init(&eff->scl, &g_ovl_dat_9d8);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 0.9f;
    ego_std_mat_init(&eff->mat, &g_ovl_dat_9d8, &g_ovl_dat_7b0, &eff->pos, &g_ovl_dat_a60, &eff->scl);

    ego_part_init(&eff->part, &g_ovl_dat_9f8, &eff->mat, g_ovl_ptr_d94c, &g_ovl_dat_d920, 0);

    ego_se_init(&g_ovl_dat_c40[0], &g_ovl_dat_9d8, &eff->mat, &eff->pos, g_ovl_ptr_5f0, 0);

    ego_se_init(&g_ovl_dat_c40[1], &g_ovl_dat_9d8, &eff->mat, &eff->pos, g_ovl_ptr_5f0, 1);
    ego_se_start(&g_ovl_dat_c40[1], 0);

    init_bg(&g_ovl_dat_d50, &g_ovl_dat_9f8);

    g_ovl_dat_d50.f30 = g_ovl_dat_d50.f60 = 0.5f;
    g_ovl_dat_d50.f38 = g_ovl_dat_d50.f64 = g_ovl_dat_d50.f68 = g_ovl_dat_d50.f6C = 1.0f / 3.0f;
    g_ovl_dat_d50.f34 = 1.0f / 3.0f;
    fade_bg(&g_ovl_dat_d50, 0, 0.1f);
}
