/* EE Battle-Effect Overlay: group 0x11, file 09127 (shared by 9127, 9130, 9131)
 * .text: 0x01B01770..0x01B019E4 (1 function, 628B).
 */
#include "ego_init.h"
#include "externs.h"

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec scl;         /* 0x120 */
    EgoVec pos;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    float f2D0;         /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9127Eff;

typedef struct {
    u8 pad00[0x30];
    float f30, f34, f38;
    u8 pad3C[0x24];
    float f60, f64, f68, f6C;
} Ovl9127ObjC30;

extern EgoVec D_01B00600;
extern EgoNode D_01B008B8;
extern EgoIVec D_01B00940;
extern EgoSe D_01B00B20[2];
extern EgoChr D_01B00B90;
extern Ovl9127ObjC30 D_01B00C30;
extern struct HeapMgr D_01B0D800;
extern EgoPartRes *D_01B0D82C;

extern void fira_uw_task(EgoTaskCall *);
extern void func_01B05ED8(void *);
extern void EgoBgVal_start_fade(void *);

static __inline__ void init_bg(Ovl9127ObjC30 *obj, EgoNode *parent) {
    struct { Ovl9127ObjC30 *obj; EgoNode *parent; } m;
    m.obj = obj; m.parent = parent;
    func_01B05ED8(&m);
}
static __inline__ void fade_bg(Ovl9127ObjC30 *obj, int mode, float rate) {
    struct { Ovl9127ObjC30 *obj; int mode; float rate; } m;
    m.obj = obj; m.mode = mode; m.rate = rate;
    EgoBgVal_start_fade(&m);
}

void fira_uw_start(Ovl9127Eff *eff)
{
    ego_task_init(&eff->task, fira_uw_task, eff);
    ego_task_push_back((EgoTaskTag *)D_01B008A0, &eff->task);

    eff->f2D0 = 0.0f;
    eff->h2D4 = 0;

    ego_chr_init(&D_01B00B90, &D_01B008B8, D_01B004F0, 0);

    ego_vec_init(&eff->pos, &D_01B008B8);
    ego_chr_get_optpos17_grounded(&D_01B00B90, &eff->pos.v, 0);

    ego_vec_init(&eff->scl, &D_01B008B8);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 1.0f;
    ego_std_mat_init(&eff->mat, &D_01B008B8, (EgoStdMat *)D_01B00690, &eff->pos, &D_01B00940, &eff->scl);

    ego_part_init(&eff->part, (EgoNode *)D_01B008D8, &eff->mat, D_01B0D82C, &D_01B0D800, 3);

    ego_se_init(&D_01B00B20[0], &D_01B008B8, (EgoStdMat *)D_01B009D0, &D_01B00600, (struct Oef2Hdr *)D_01B004D8, 0);
    ego_se_start(&D_01B00B20[0], 0);

    ego_se_init(&D_01B00B20[1], &D_01B008B8, (EgoStdMat *)D_01B009D0, &D_01B00600, (struct Oef2Hdr *)D_01B004D8, 1);
    ego_se_start(&D_01B00B20[1], 0);

    init_bg(&D_01B00C30, (EgoNode *)D_01B008D8);

    D_01B00C30.f60 = D_01B00C30.f64 = D_01B00C30.f68 = D_01B00C30.f6C = 0.5f;
    D_01B00C30.f34 = D_01B00C30.f38 = 0.5f;
    D_01B00C30.f30 = 0.5f;
    fade_bg(&D_01B00C30, 0, 0.1f);
}
