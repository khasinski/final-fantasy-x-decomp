#include "p6_overlay.h"
#include "externs.h"

extern void ego_multi_hit_strike_damage_task_05s(void);
extern void EgoTask_init(void *msg);
extern void EgoTaskTag_push_back(void *msg);
extern void fn_ovl_2c88(void *msg);
extern void fn_ovl_5a28(void *msg);
extern void fn_ovl_6bb0(void *msg);
extern int ego_chr_is_flying(int);
extern void fn_ovl_29e8(void *msg);
extern void fn_ovl_8d10(void *msg);
extern void fn_ovl_84a0(void *msg);
extern void fn_ovl_8468(void *msg);

typedef struct Ovl9124Chr Ovl9124Chr;

extern Ovl9124Chr g_ovl_dat_920;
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

static __inline__ void init_task(EgoTask *obj, void (*cb)(void), Ovl9124Eff_09124_1338 *ctx) {
    struct { EgoTask *obj; void (*cb)(void); Ovl9124Eff_09124_1338 *ctx; } m;
    m.obj = obj; m.cb = cb; m.ctx = ctx;
    EgoTask_init(&m);
}
static __inline__ void push_task(EgoTaskTag *tag, EgoListItm *link) {
    EgoTaskArg m;
    m.task = tag; m.link = link;
    EgoTaskTag_push_back(&m);
}
static __inline__ void init_chr(Ovl9124Chr *obj, EgoNode *parent, int id, u8 flags) {
    struct { Ovl9124Chr *obj; EgoNode *parent; int id; u8 flags; } m;
    m.obj = obj; m.parent = parent; m.id = id; m.flags = flags;
    fn_ovl_2c88(&m);
}
static __inline__ void init_vec(EgoVec *obj, EgoNode *parent) {
    struct { EgoVec *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    fn_ovl_5a28(&m);
}
static __inline__ void init_mat(EgoStdMat *obj, EgoNode *ringParent, EgoStdMat *parent, EgoVec *pos, EgoIVec *rot, EgoVec *scl) {
    struct { EgoStdMat *obj; EgoNode *ringParent; EgoStdMat *parent; EgoVec *pos; EgoIVec *rot; EgoVec *scl; } m;
    m.obj = obj; m.ringParent = ringParent; m.parent = parent; m.pos = pos; m.rot = rot; m.scl = scl;
    fn_ovl_6bb0(&m);
}
static __inline__ void get_chr_pos(Ovl9124Chr *obj, EgoFloat4 *out, int mode) {
    struct { Ovl9124Chr *obj; EgoFloat4 *out; int mode; } m;
    m.obj = obj; m.out = out; m.mode = mode;
    fn_ovl_29e8(&m);
}
static __inline__ void init_part(EgoNdPart *obj, EgoNode *parent, EgoStdMat *transform, EgoPartRes *res, struct HeapMgr *heap, int idx) {
    EgoPartArg m;
    m.obj = obj; m.parent = parent; m.transform = transform; m.res = res; m.heap = heap; m.idx = idx;
    fn_ovl_8d10(&m);
}
static __inline__ void init_se(EgoSe *obj, EgoNode *parent, EgoStdMat *frame, EgoVec *pos, void *res, int idx) {
    struct { EgoSe *obj; EgoNode *parent; EgoStdMat *frame; EgoVec *pos; void *res; int idx; } m;
    m.obj = obj; m.parent = parent; m.frame = frame; m.pos = pos; m.res = res; m.idx = idx;
    fn_ovl_84a0(&m);
}
static __inline__ void play_se(EgoSe *obj, int delay) {
    struct { EgoSe *obj; int delay; } m;
    m.obj = obj; m.delay = delay;
    fn_ovl_8468(&m);
}

void water_start(Ovl9124Eff_09124_1338 *eff)
{
    init_task(&eff->task, ego_multi_hit_strike_damage_task_05s, eff);
    push_task((EgoTaskTag *)g_ovl_dat_850, &eff->task.link);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    init_chr(&g_ovl_dat_920, (EgoNode *)g_ovl_dat_868, g_ovl_b_4a0, 0);

    init_vec(&eff->pos, (EgoNode *)g_ovl_dat_868);
    init_vec(&eff->scl, (EgoNode *)g_ovl_dat_868);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 1.1f;
    init_mat(&eff->mat, (EgoNode *)g_ovl_dat_868, &g_ovl_dat_640, &eff->pos, &g_ovl_dat_610, &eff->scl);

    if (ego_chr_is_flying(g_ovl_b_4a0) != 0) {
        get_chr_pos(&g_ovl_dat_920, &eff->pos.v, 0);
        init_part(&eff->part, (EgoNode *)g_ovl_dat_888, &eff->mat, (EgoPartRes *)g_ovl_ptr_b0dc, (struct HeapMgr *)g_ovl_dat_b0b0, 1);
    } else {
        get_chr_pos(&g_ovl_dat_920, &eff->pos.v, 1);
        eff->pos.v.y -= 0.2f;
        init_part(&eff->part, (EgoNode *)g_ovl_dat_888, &eff->mat, (EgoPartRes *)g_ovl_ptr_b0dc, (struct HeapMgr *)g_ovl_dat_b0b0, 0);
    }

    init_se(&g_ovl_dat_8a8[0], (EgoNode *)g_ovl_dat_868, &eff->mat, &g_ovl_dat_5b0, g_ovl_ptr_488, 0);
    play_se(&g_ovl_dat_8a8[0], 0);

    init_se(&g_ovl_dat_8a8[1], (EgoNode *)g_ovl_dat_868, &eff->mat, &g_ovl_dat_5b0, g_ovl_ptr_488, 1);
    play_se(&g_ovl_dat_8a8[1], 0);
}
