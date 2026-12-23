#include "common.h"
#include "externs.h"

extern void ego_sync_camera_and_pause(void);
extern void func_01B12B98(void *);
extern void MsEffectTerminate(int);
extern s32 D_01B00044;
extern void *D_01B00048;
extern int D_01B007B8;
extern u32 D_01B00BA8;
extern void *g_PppCurrentHeapMgr;

typedef struct {
    void *a;
    u8 pad04;
    u8 b;
} Args2B_09621_9ec8;

s32 jecht_shot_update(void) {
    Args2B_09621_9ec8 arg;
    void *p;

    if (D_01B00044 < 4) {
        return 0;
    }

    D_01B00CE0++;
    g_PppCurrentHeapMgr = D_01B17E88;
    D_01B00048 = D_01B0004C;
    ego_sync_camera_and_pause();

    p = D_01B00B80;
    EgoTaskTag_run_tasks(&p);

    arg.a = D_01B00970;
    arg.b = D_01B00CE0;
    func_01B12B98(&arg);

    arg.a = D_01B00BB0;
    arg.b = D_01B00CE0;
    EgoCtrl_visit(&arg);

    arg.a = D_01B00BF0;
    arg.b = D_01B00CE0;
    EgoCtrl_visit(&arg);

    {
        u32 flag = *(u32 *)(D_01B00B80 + 0x10) & 1;
        if (flag & D_01B00BA8) {
            if (*(u16 *)(D_01B00BF0 + 0x18) == 0) {
                MsEffectTerminate(D_01B007B8);
            }
        }
    }
    return 0;
}
