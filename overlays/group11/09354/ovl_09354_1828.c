#include "ego_init.h"

typedef struct {
    u8 pad00[0x18];
    unsigned int w18;
    u8 pad1C[0x0C];
    int w28;
    int w2C;
} Ovl9354State;

typedef struct {
    EgoTask *p00;
    Ovl9354State *state;
} Ovl9354Ctx;

extern EgoVec g_ovl_dat_04f0;
extern EgoIVec g_ovl_dat_0550;
extern EgoStdMat g_ovl_dat_0580;
extern EgoNode g_ovl_dat_07a8;
extern EgoNode g_ovl_dat_07c8;
extern EgoChr g_ovl_dat_08b0;
extern EgoVec g_ovl_dat_0950[2];
extern EgoStdMat g_ovl_dat_0a70;
extern EgoNdPart g_ovl_dat_0e60;
extern EgoSe g_ovl_dat_1160;
extern struct Oef2Hdr *g_ovl_ptr_03c0;
extern int g_ovl_ptr_03c8;
extern int g_ovl_flags_0f48;
extern struct HeapMgr g_ovl_mgr;
extern EgoPartRes *g_ovl_res;

extern void op_et_bindeff_off(Chr *);
extern void fn_ovl_2ca8(void *);

static __inline__ void get_chr_pos(EgoChr *obj, int bone, EgoFloat4 *out) {
    struct { EgoChr *obj; int bone; EgoFloat4 *out; } m;
    m.obj = obj; m.bone = bone; m.out = out;
    fn_ovl_2ca8(&m);
}

void dismiss_anima_scene_task(Ovl9354Ctx *ctx) {
    Ovl9354State *st = ctx->state;

    switch (st->w18) {
    case 0:
        ego_chr_init(&g_ovl_dat_08b0, &g_ovl_dat_07a8, g_ovl_ptr_03c8, 0);
        st->w18 = 10;
        /* fallthrough */
    case 10: {
        EgoVec *p950 = &g_ovl_dat_0950[0];
        EgoStdMat *pa70 = &g_ovl_dat_0a70;
        EgoNdPart *pe60 = &g_ovl_dat_0e60;
        EgoChr *p8b0 = &g_ovl_dat_08b0;
        EgoVec *p980;
        EgoSe *p1160;

        ego_vec_init(p950, &g_ovl_dat_07a8);
        get_chr_pos(p8b0, 0, &p950->v);
        p950->v.w = 1.0f;

        p980 = &g_ovl_dat_0950[1];
        ego_vec_init(p980, &g_ovl_dat_07a8);
        p980->v.x = 1.0f;
        p980->v.y = 1.0f;
        p980->v.z = 1.0f;
        p980->v.w = 0.09900001f;

        ego_std_mat_init(pa70, &g_ovl_dat_07a8, &g_ovl_dat_0580, p950, &g_ovl_dat_0550, p980);

        pa70->order = 1;
        ego_part_init(pe60, &g_ovl_dat_07c8, pa70, g_ovl_res, &g_ovl_mgr, 0);

        p1160 = &g_ovl_dat_1160;
        ego_se_init(p1160, &g_ovl_dat_07a8, pa70, &g_ovl_dat_04f0, g_ovl_ptr_03c0, 0);
        ego_se_start(p1160, 0);

        ego_chr_set_transparent(p8b0, 0.0f, 30);

        st->w2C = 0;
        st->w18 = 10000;
        break;
    }
    case 10000:
        if ((g_ovl_flags_0f48 & 4) != 0) {
            op_et_bindeff_off(g_ovl_dat_08b0.chr);
            g_ovl_dat_08b0.i70 = 2;
            ego_chr_detach(&g_ovl_dat_08b0);
            ego_chr_restore(&g_ovl_dat_08b0);
            ego_task_unlink(ctx->p00);
        }
        break;
    }

    st->w28++;
    st->w2C++;
}
