/* 09138 effect init (828 B). */

#include "ego_init.h"
#include "externs.h"

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart part20;   /* 0x020 */
    u8 pad120[0x260];
    EgoVec pos380;      /* 0x380 */
    EgoVec scl3B0;      /* 0x3B0 */
    u8 pad3E0[0x60];
    EgoStdMat mat440;   /* 0x440 */
    u8 pad590[0x2A0];
    s32 w830;           /* 0x830 */
    float f834;         /* 0x834 */
    s16 h838;           /* 0x838 */
} Work9138_09138_2278;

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
} ObjF80_09138_2278;

extern struct Oef2Hdr *D_01B00820;
extern EgoVec D_01B00950;
extern EgoTaskTag D_01B00BF0;
extern EgoSe D_01B00E70[2];
extern EgoChr D_01B00EE0;
extern ObjF80_09138_2278 D_01B00F80;
extern EgoPartRes *D_01B0E3FC;

extern void thundaga_task(EgoTaskCall *);
extern s32 ego_chr_is_flying(u32);
extern void func_01B06AA8(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_bg(ObjF80_09138_2278 *obj, EgoNode *parent) {
    struct { ObjF80_09138_2278 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B06AA8(&m);
}
static __inline__ void fade_bg(ObjF80_09138_2278 *obj, int mode, float rate) {
    struct { ObjF80_09138_2278 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void thundaga_start(Work9138_09138_2278 *w)
{
    ego_task_init(&w->task, thundaga_task, w);
    ego_task_push_back(&D_01B00BF0, &w->task);

    w->w830 = 0;
    w->h838 = 0;

    ego_chr_init(&D_01B00EE0, (EgoNode *)D_01B00C08, D_01B00838, 0);

    ego_vec_init(&w->pos380, (EgoNode *)D_01B00C08);
    ego_vec_init(&w->scl3B0, (EgoNode *)D_01B00C08);

    w->scl3B0.v.x = 1.0f;
    w->scl3B0.v.y = 1.0f;
    w->scl3B0.v.z = 1.0f;
    ego_std_mat_init(&w->mat440, (EgoNode *)D_01B00C08, (EgoStdMat *)D_01B009E0, &w->pos380, (EgoIVec *)D_01B00C90, &w->scl3B0);

    ego_se_init(&D_01B00E70[0], (EgoNode *)D_01B00C08, &w->mat440, &D_01B00950, D_01B00820, 0);
    ego_se_start(&D_01B00E70[0], 0);

    ego_se_init(&D_01B00E70[1], (EgoNode *)D_01B00C08, &w->mat440, &D_01B00950, D_01B00820, 1);
    ego_se_start(&D_01B00E70[1], 0);

    if (ego_chr_is_flying(D_01B00838) != 0) {
        ego_chr_get_optpos17_grounded(&D_01B00EE0, &w->pos380.v, 0);
        w->scl3B0.v.w = 0.96000004f;
        w->f834 = 1.3f;
        ego_part_init(&w->part20, (EgoNode *)D_01B00C28, &w->mat440, D_01B0E3FC, (struct HeapMgr *)D_01B0E3D0, 3);
    } else {
        ego_chr_get_optpos17_grounded(&D_01B00EE0, &w->pos380.v, 1);
        w->pos380.v.y -= 0.2f;
        w->f834 = 1.0f;
        w->scl3B0.v.w = 0.24000001f;
        ego_part_init(&w->part20, (EgoNode *)D_01B00C28, &w->mat440, D_01B0E3FC, (struct HeapMgr *)D_01B0E3D0, 0);
    }

    init_bg(&D_01B00F80, (EgoNode *)D_01B00C28);

    D_01B00F80.f6C = 1.0f / 3.0f;
    D_01B00F80.f68 = 1.0f / 3.0f;
    D_01B00F80.f64 = 1.0f / 3.0f;
    D_01B00F80.f60 = 1.0f / 3.0f;
    D_01B00F80.f38 = 1.0f / 3.0f;
    D_01B00F80.f34 = 1.0f / 3.0f;
    D_01B00F80.f30 = 1.0f / 3.0f;
    fade_bg(&D_01B00F80, 0, 0.1f);
}
