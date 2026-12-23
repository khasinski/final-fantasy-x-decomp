#include "jecht_shot.h"
#include "ovl_resident.h"

extern s32 D_01B00044;                  /* state of the loading, 4: ready */
extern void *D_01B00048;                /* next packet */
extern void *D_01B0004C;                /* packet buffer of this frame */
extern int D_01B007B8;                  /* the command */
extern EgoTaskTag D_01B00B80;
extern EgoTaskTag D_01B00B98;
extern struct HeapMgr *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);

s32 jecht_shot_update(void)
{
    u32 finished;

    if (D_01B00044 < 4) {
        return 0;
    }

    D_01B00CE0++;
    g_PppCurrentHeapMgr = &D_01B17E88;
    D_01B00048 = D_01B0004C;
    ego_sync_camera_and_pause();
    ego_task_tag_run_tasks(&D_01B00B80);
    ego_std_mat_visit(&D_01B00970, D_01B00CE0);
    ego_ctrl_visit(&D_01B00BB0, D_01B00CE0);
    ego_ctrl_visit(&D_01B00BF0, D_01B00CE0);

    finished = D_01B00B80.flags & 1;
    if (finished & D_01B00B98.flags) {
        if (D_01B00BF0.count == 0) {
            MsEffectTerminate(D_01B007B8);
        }
    }
    return 0;
}
