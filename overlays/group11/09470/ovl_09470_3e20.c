#include "ego_init.h"
#include "p6_short_visit.h"

#include "ovl_resident.h"

struct HeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(EgoTaskTag **);
extern void EgoCtrl_visit(EgoShortVisit *);

extern s32 D_01B00044;
extern u32 D_01B00048;
extern u32 D_01B0004C;
extern u32 D_01B004B4;                      /* key of the effect */
extern EgoStdMat D_01B00670;
extern EgoTaskTag D_01B00880;
extern u8 D_01B00894;                       /* mark of the current visit */
extern EgoNode D_01B00898;                  /* transforms */
extern EgoNode D_01B008B8;                  /* what is drawn */
extern struct HeapMgr D_01B101A0;
extern struct HeapMgr *g_PppCurrentHeapMgr;

static __inline__ void ego_task_tag_run_tasks(EgoTaskTag *tag)
{
    EgoTaskTag *m = tag;
    EgoTaskTag_run_tasks(&m);
}

static __inline__ void ego_ctrl_visit(EgoNode *node, u8 mark)
{
    EgoShortVisit m;
    m.cur = node;
    m.mark = mark;
    EgoCtrl_visit(&m);
}

/* One frame of the effect; it ends when no task and no drawn object is left. */
s32 vitality_update(void)
{
    func_002B37A0();
    if (D_01B00044 < 4) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B101A0;
    D_01B00048 = D_01B0004C;
    ego_sync_camera_and_pause();
    D_01B00894++;
    ego_task_tag_run_tasks(&D_01B00880);
    ego_std_mat_visit(&D_01B00670, D_01B00894);
    ego_ctrl_visit(&D_01B00898, D_01B00894);
    ego_ctrl_visit(&D_01B008B8, D_01B00894);
    if ((D_01B00880.flags & 1) && D_01B008B8.count == 0) {
        MsEffectTerminate(D_01B004B4);
    }
    return 0;
}
