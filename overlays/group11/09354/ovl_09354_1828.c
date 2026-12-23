#include "p6_overlay.h"

typedef struct {
    u8 pad00[0x18];
    unsigned int w18;
    u8 pad1C[0x0C];
    int w28;
    int w2C;
} Ovl9354State;

typedef struct {
    EgoListItm *p00;
    Ovl9354State *state;
} Ovl9354Ctx;

typedef struct {
    u8 pad00[88];
    int w58;
    u8 pad5C[20];
    int w70;
} Ovl9354Chr;

extern EgoVec g_ovl_dat_04f0;
extern EgoIVec g_ovl_dat_0550;
extern EgoStdMat g_ovl_dat_0580;
extern EgoNode g_ovl_dat_07a8;
extern EgoNode g_ovl_dat_07c8;
extern Ovl9354Chr g_ovl_dat_08b0;
extern EgoVec g_ovl_dat_0950[2];
extern EgoStdMat g_ovl_dat_0a70;
extern EgoNdPart g_ovl_dat_0e60;
extern EgoSe g_ovl_dat_1160;
extern void *g_ovl_ptr_03c0;
extern int g_ovl_ptr_03c8;
extern int g_ovl_flags_0f48;
extern struct HeapMgr g_ovl_mgr;
extern EgoPartRes *g_ovl_res;

extern void op_et_bindeff_off(int);
extern void fn_ovl_2c38(void *);
extern void fn_ovl_2ca8(void *);
extern void fn_ovl_31b0(void *);
extern void fn_ovl_3250(void *);
extern void fn_ovl_3358(void *);
extern void fn_ovl_5f50(void *);
extern void fn_ovl_70d8(void *);
extern void fn_ovl_8990(void *);
extern void fn_ovl_89c8(void *);
extern void fn_ovl_9238(void *);
extern void EgoListItm_unlink(void *);

static __inline__ void init_chr(Ovl9354Chr *obj, EgoNode *parent, int id, u8 flags) {
    struct { Ovl9354Chr *obj; EgoNode *parent; int id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    fn_ovl_31b0(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_5f50(&m);
}
static __inline__ void get_chr_pos(Ovl9354Chr *obj, int bone, EgoFloat4 *out) {
    struct { Ovl9354Chr *obj; int bone; EgoFloat4 *out; } m;
    m.obj = obj; m.bone = bone; m.out = out;
    fn_ovl_2ca8(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    fn_ovl_70d8(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    fn_ovl_9238(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    fn_ovl_89c8(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    fn_ovl_8990(&m);
}
static __inline__ void fade_chr(Ovl9354Chr *obj, int mode, int frames) {
    struct { Ovl9354Chr *obj; int mode; int frames; } m;
    m.obj = obj; m.mode = mode; m.frames = frames;
    fn_ovl_2c38(&m);
}
static __inline__ void detach_chr(Ovl9354Chr *obj) {
    Ovl9354Chr *m = obj;
    fn_ovl_3358(&m);
}
static __inline__ void free_chr(Ovl9354Chr *obj) {
    Ovl9354Chr *m = obj;
    fn_ovl_3250(&m);
}
static __inline__ void unlink_item(EgoListItm *item) {
    EgoListItm *m = item;
    EgoListItm_unlink(&m);
}

void dismiss_anima_scene_task(Ovl9354Ctx *ctx) {
    Ovl9354State *st = ctx->state;

    switch (st->w18) {
    case 0:
        init_chr(&g_ovl_dat_08b0, &g_ovl_dat_07a8, g_ovl_ptr_03c8, 0);
        st->w18 = 10;
        /* fallthrough */
    case 10: {
        EgoVec *p950 = &g_ovl_dat_0950[0];
        EgoStdMat *pa70 = &g_ovl_dat_0a70;
        EgoNdPart *pe60 = &g_ovl_dat_0e60;
        Ovl9354Chr *p8b0 = &g_ovl_dat_08b0;
        EgoVec *p980;
        EgoSe *p1160;

        init_vec(p950, &g_ovl_dat_07a8);
        get_chr_pos(p8b0, 0, &p950->v);
        p950->v.w = 1.0f;

        p980 = &g_ovl_dat_0950[1];
        init_vec(p980, &g_ovl_dat_07a8);
        p980->v.x = 1.0f;
        p980->v.y = 1.0f;
        p980->v.z = 1.0f;
        p980->v.w = 0.09900001f;

        init_mat(pa70, &g_ovl_dat_07a8, &g_ovl_dat_0580, p950, &g_ovl_dat_0550, p980);

        pa70->order = 1;
        init_part(pe60, &g_ovl_dat_07c8, pa70, g_ovl_res, &g_ovl_mgr, 0);

        p1160 = &g_ovl_dat_1160;
        init_se(p1160, &g_ovl_dat_07a8, pa70, &g_ovl_dat_04f0, g_ovl_ptr_03c0, 0);
        play_se(p1160, 0);

        fade_chr(p8b0, 0, 30);

        st->w2C = 0;
        st->w18 = 10000;
        break;
    }
    case 10000:
        if ((g_ovl_flags_0f48 & 4) != 0) {
            op_et_bindeff_off(g_ovl_dat_08b0.w58);
            g_ovl_dat_08b0.w70 = 2;
            detach_chr(&g_ovl_dat_08b0);
            free_chr(&g_ovl_dat_08b0);
            unlink_item(ctx->p00);
        }
        break;
    }

    st->w28++;
    st->w2C++;
}
