#include "ego_init.h"

extern void fn_ovl_1788(EgoTaskCall *);
extern void fn_ovl_5ff8(void *msg);
extern void EgoBgVal_start_fade(void *msg);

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
extern EgoVec g_ovl_dat_720;
extern u8 g_ovl_dat_d50[];

typedef struct {
    EgoTask task;           /* 0x000 */
    u8 pad18[8];
    EgoNdPart b20;          /* 0x020 */
    EgoVec b120;            /* 0x120 (v at 0x140..0x14C) */
    EgoVec b150;            /* 0x150 (v at 0x170..0x17C) */
    EgoStdMat b180;         /* 0x180 */
    int w2D0;               /* 0x2D0 */
    u16 h2D4;               /* 0x2D4 */
} Ovl9130Eff;

static __inline__ void call_5ff8(void *obj, EgoNode *parent) {
    struct {
        void *obj;
        EgoNode *parent;
    } m;
    m.obj = obj;
    m.parent = parent;
    fn_ovl_5ff8(&m);
}

static __inline__ void call_EgoBgVal_start_fade(void *obj, int mode, float speed) {
    struct {
        void *obj;
        int mode;
        float speed;
    } m;
    m.obj = obj;
    m.mode = mode;
    m.speed = speed;
    EgoBgVal_start_fade(&m);
}

void OVL_9130_FUNC(Ovl9130Eff *eff) {
    ego_task_init(&eff->task, fn_ovl_1788, eff);
    ego_task_push_back(&g_ovl_dat_9c0, &eff->task);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    ego_chr_init(&g_ovl_dat_cb0, &g_ovl_dat_9d8, g_ovl_b_608, 0);

#ifdef OVL_9130_2FB8_EARLY
    ego_chr_get_optpos17_grounded(&g_ovl_dat_cb0, &eff->b150.v, 0);
#endif

    ego_vec_init(&eff->b150, &g_ovl_dat_9d8);

#if !defined(OVL_9130_2FB8_AFTER) && !defined(OVL_9130_2FB8_EARLY)
    ego_chr_get_optpos17_grounded(&g_ovl_dat_cb0, &eff->b150.v, 0);
#endif

    ego_vec_init(&eff->b120, &g_ovl_dat_9d8);
    eff->b120.v.x = 1.0f;
    eff->b120.v.y = 1.0f;
    eff->b120.v.z = 1.0f;
    eff->b120.v.w = OVL_9130_F1;
    ego_std_mat_init(
        &eff->b180, &g_ovl_dat_9d8, &g_ovl_dat_7b0,
        &eff->b150, &g_ovl_dat_a60, &eff->b120
    );

#ifdef OVL_9130_2FB8_AFTER
    ego_chr_get_optpos17_grounded(&g_ovl_dat_cb0, &eff->b150.v, 0);
#endif

    ego_part_init(
        &eff->b20, &g_ovl_dat_9f8, &eff->b180,
        g_ovl_ptr_d94c, &g_ovl_dat_d920, 0
    );

#ifdef OVL_9130_SINGLE_AD10
    ego_se_init(&g_ovl_dat_c40[0], &g_ovl_dat_9d8, &eff->b180, &g_ovl_dat_720, g_ovl_ptr_5f0, 0);
    ego_se_start(&g_ovl_dat_c40[0], 0);
#else
    ego_se_init(&g_ovl_dat_c40[0], &g_ovl_dat_9d8, &eff->b180, &g_ovl_dat_720, g_ovl_ptr_5f0, 0);
    ego_se_start(&g_ovl_dat_c40[0], 0);

    ego_se_init(&g_ovl_dat_c40[1], &g_ovl_dat_9d8, &eff->b180, &g_ovl_dat_720, g_ovl_ptr_5f0, 1);
    ego_se_start(&g_ovl_dat_c40[1], 0);
#endif

#ifdef OVL_9130_HAS_TAIL
    call_5ff8(g_ovl_dat_d50, &g_ovl_dat_9f8);

    *(float *)(g_ovl_dat_d50 + 108) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 104) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 100) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 96) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 56) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 52) = 0.5f;
    *(float *)(g_ovl_dat_d50 + 48) = 0.5f;

    call_EgoBgVal_start_fade(g_ovl_dat_d50, 0, 0.1f);
#endif
}
