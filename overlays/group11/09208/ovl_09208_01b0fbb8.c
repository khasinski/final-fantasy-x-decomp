#include "common.h"

#include "ovl_msg_types.h"
typedef struct {
    u8 pad00[0x10];
    u32 f10 : 1;
    u32 pad10 : 31;
    u32 pad14;
    u16 f18;
} NodeTick_09208_01b0fbb8;

extern int D_01B00044;
extern u8 D_01B1E340[];
extern void *g_PppCurrentHeapMgr;
extern u8 D_01B00CEC;
extern u8 D_01B00AB0[];
extern NodeTick_09208_01b0fbb8 D_01B00CD8;
extern u8 D_01B00CF0[];
extern NodeTick_09208_01b0fbb8 D_01B00D30;
extern u32 D_01B00CD0;
extern int D_01B00900;

extern void ego_sync_camera_and_pause(void);
extern void func_01B19038(void *);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);
extern void MsEffectTerminate(int);
int thors_hammer_update(void)
{
    CtxTick ctx;
    void *m[4];

    if (D_01B00044 < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = D_01B1E340;
    ego_sync_camera_and_pause();

    {
        u32 t = (u8)++D_01B00CEC;
        ctx.node = D_01B00AB0;
        ctx.tick = t;
        func_01B19038(&ctx);
    }

    m[0] = &D_01B00CD8;
    EgoTaskTag_run_tasks(m);

    ctx.node = D_01B00CF0;
    ctx.tick = D_01B00CEC;
    EgoCtrl_visit(&ctx);

    ctx.node = &D_01B00D30;
    ctx.tick = D_01B00CEC;
    EgoCtrl_visit(&ctx);

    if (D_01B00CD8.f10 & D_01B00CD0) {
        if (D_01B00D30.f18 == 0) {
            MsEffectTerminate(D_01B00900);
        }
    }
    return 0;
}
