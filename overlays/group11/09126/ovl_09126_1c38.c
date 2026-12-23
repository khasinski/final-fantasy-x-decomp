#include "ego_init.h"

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
} ObjC30_09126_1c38;

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart part20;   /* 0x020 */
    EgoNdPart part120;  /* 0x120 */
    EgoVec pos220;      /* 0x220 */
    EgoVec pos250;      /* 0x250 */
    EgoVec scl280;      /* 0x280 */
    EgoVec scl2B0;      /* 0x2B0 */
    EgoStdMat mat2E0;   /* 0x2E0 */
    EgoStdMat mat430;   /* 0x430 */
    float f580;         /* 0x580 */
    u16 state;          /* 0x584 */
} Work9126_09126_1c38;

extern struct Oef2Hdr *D_01B004D8;
extern u8 D_01B004F0;
extern EgoVec D_01B00600;
extern EgoStdMat D_01B00690;
extern EgoTaskTag D_01B008A0;
extern EgoNode D_01B008B8;
extern EgoNode D_01B008D8;
extern EgoIVec D_01B00940;
extern EgoStdMat D_01B009D0;
extern EgoSe D_01B00B20[2];
extern EgoChr D_01B00B90;
extern ObjC30_09126_1c38 D_01B00C30;
extern struct HeapMgr D_01B0DDF0;
extern EgoPartRes *D_01B0DE1C;

extern void fira_single_task(EgoTaskCall *);
extern void fira_multi_task(EgoTaskCall *);
extern int ego_chr_is_flying(u32);
extern void func_01B064D0(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_bg(ObjC30_09126_1c38 *obj, EgoNode *parent) {
    struct { ObjC30_09126_1c38 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B064D0(&m);
}
static __inline__ void fade_bg(ObjC30_09126_1c38 *obj, int mode, float rate) {
    struct { ObjC30_09126_1c38 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void fira_start(Work9126_09126_1c38 *w)
{
    ObjC30_09126_1c38 *o = &D_01B00C30;

    ego_chr_init(&D_01B00B90, &D_01B008B8, D_01B004F0, 0);

    if (ego_chr_is_flying(D_01B004F0) != 0) {
        ego_task_init(&w->task, fira_single_task, w);
        ego_task_push_back(&D_01B008A0, &w->task);

        w->f580 = 0.0f;
        w->state = 0;

        ego_vec_init(&w->pos220, &D_01B008B8);
        ego_chr_get_optpos17_grounded(&D_01B00B90, &w->pos220.v, 0);

        ego_vec_init(&w->scl280, &D_01B008B8);
        w->scl280.v.x = 1.0f;
        w->scl280.v.y = 1.0f;
        w->scl280.v.z = 1.0f;
        w->scl280.v.w = 1.0f;
        ego_std_mat_init(&w->mat2E0, &D_01B008B8, &D_01B00690, &w->pos220, &D_01B00940, &w->scl280);

        ego_part_init(&w->part20, &D_01B008D8, &w->mat2E0, D_01B0DE1C, &D_01B0DDF0, 2);
    } else {
        ego_task_init(&w->task, fira_multi_task, w);
        ego_task_push_back(&D_01B008A0, &w->task);

        w->f580 = 0.0f;
        w->state = 0;

        ego_vec_init(&w->pos220, &D_01B008B8);
        ego_chr_get_optpos17_grounded(&D_01B00B90, &w->pos220.v, 0);

        ego_vec_init(&w->scl280, &D_01B008B8);
        w->scl280.v.x = 1.0f;
        w->scl280.v.y = 1.0f;
        w->scl280.v.z = 1.0f;
        w->scl280.v.w = 1.0f;
        ego_std_mat_init(&w->mat2E0, &D_01B008B8, &D_01B00690, &w->pos220, &D_01B00940, &w->scl280);

        ego_part_init(&w->part20, &D_01B008D8, &w->mat2E0, D_01B0DE1C, &D_01B0DDF0, 1);
    }

    ego_se_init(&D_01B00B20[0], &D_01B008B8, &D_01B009D0, &D_01B00600, D_01B004D8, 0);
    ego_se_start(&D_01B00B20[0], 0);

    ego_se_init(&D_01B00B20[1], &D_01B008B8, &D_01B009D0, &D_01B00600, D_01B004D8, 1);
    ego_se_start(&D_01B00B20[1], 0);

    init_bg(o, &D_01B008D8);

    o->f6C = 0.5f;
    o->f68 = 0.5f;
    o->f64 = 0.5f;
    o->f60 = 0.5f;
    o->f38 = 0.5f;
    o->f34 = 0.5f;
    o->f30 = 0.5f;

    fade_bg(o, 0, 0.1f);
}
