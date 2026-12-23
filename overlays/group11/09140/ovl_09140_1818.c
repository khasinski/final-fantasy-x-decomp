#include "ego_init.h"

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec pos;         /* 0x120 */
    EgoVec scl;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int unk2d0;         /* 0x2D0 */
    short unk2d4;       /* 0x2D4 */
} Arg09140;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3c[0x24];
    float f60;
    float f64;
    float f68;
    float f6c;
} Obj09140;

extern void ego_multi_hit_strike_damage_fade_task_095s(EgoTaskCall *);
extern EgoTaskTag D_01B00940;
extern EgoNode D_01B00958;
extern EgoNode D_01B00978;
extern EgoIVec D_01B009E0;
extern EgoStdMat D_01B00730;
extern EgoVec D_01B006A0;
extern EgoSe D_01B00BC0[2];
extern EgoChr D_01B00C30;
extern Obj09140 D_01B00CD0;
extern u8 D_01B00590;
extern struct Oef2Hdr *D_01B00578;
extern struct HeapMgr D_01B0D930;
extern EgoPartRes *D_01B0D95C;

extern int ego_chr_is_flying(int);
extern void fn_ovl_6008(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_bg(Obj09140 *obj, EgoNode *parent) {
    struct { Obj09140 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_6008(&m);
}
static __inline__ void fade_bg(Obj09140 *obj, int mode, float rate) {
    struct { Obj09140 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void waterga_start(Arg09140 *arg0)
{
    ego_task_init(&arg0->task, ego_multi_hit_strike_damage_fade_task_095s, arg0);
    ego_task_push_back(&D_01B00940, &arg0->task);

    arg0->unk2d0 = 0;
    arg0->unk2d4 = 0;

    ego_chr_init(&D_01B00C30, &D_01B00958, D_01B00590, 0);

    ego_vec_init(&arg0->pos, &D_01B00958);
    ego_vec_init(&arg0->scl, &D_01B00958);
    arg0->scl.v.x = 1.0f;
    arg0->scl.v.y = 1.0f;
    arg0->scl.v.z = 1.0f;
    arg0->scl.v.w = 1.0f;
    ego_std_mat_init(&arg0->mat, &D_01B00958, &D_01B00730, &arg0->pos, &D_01B009E0, &arg0->scl);

    if (ego_chr_is_flying(D_01B00590) != 0) {
        ego_chr_get_optpos17_grounded(&D_01B00C30, &arg0->pos.v, 0);
        ego_part_init(&arg0->part, &D_01B00978, &arg0->mat, D_01B0D95C, &D_01B0D930, 1);
    } else {
        ego_chr_get_optpos17_grounded(&D_01B00C30, &arg0->pos.v, 1);
        arg0->pos.v.y -= 0.2f;
        ego_part_init(&arg0->part, &D_01B00978, &arg0->mat, D_01B0D95C, &D_01B0D930, 0);
    }

    ego_se_init(&D_01B00BC0[0], &D_01B00958, &arg0->mat, &D_01B006A0, D_01B00578, 0);
    ego_se_start(&D_01B00BC0[0], 0);

    ego_se_init(&D_01B00BC0[1], &D_01B00958, &arg0->mat, &D_01B006A0, D_01B00578, 1);
    ego_se_start(&D_01B00BC0[1], 0);

    init_bg(&D_01B00CD0, &D_01B00978);

    D_01B00CD0.f6c = 1.0f / 3.0f;
    D_01B00CD0.f68 = 1.0f / 3.0f;
    D_01B00CD0.f64 = 1.0f / 3.0f;
    D_01B00CD0.f60 = 1.0f / 3.0f;
    D_01B00CD0.f38 = 1.0f / 3.0f;
    D_01B00CD0.f34 = 1.0f / 3.0f;
    D_01B00CD0.f30 = 1.0f / 3.0f;

    fade_bg(&D_01B00CD0, 0, 0.1f);
}
