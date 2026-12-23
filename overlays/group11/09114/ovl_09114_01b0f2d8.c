#include "common.h"
#include "ffx/op_timed.h"

#include "ovl_msg_types.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x10];
    u32 f10 : 1;
    u32 pad10 : 31;
    u32 pad14;
    u16 f18;
} NodeTick_09114_01b0f2d8;

extern int D_01B00044;
extern u8 D_01B00D30[];
extern NodeTick_09114_01b0f2d8 D_01B00F58;
extern u8 D_01B00F70[];
extern NodeTick_09114_01b0f2d8 D_01B00FB0;
extern u32 D_01B00F50;
extern u32 D_01B1FBD8;
extern int D_01B00B80;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(void *);
extern void EgoCtrl_visit(void *);
extern void MsEffectTerminate(int);
void ixion_summon_update(void *arg0, void *arg1)
{
    CtxTick ctx;
    void *m[4];

    if (D_01B00044 < 4) {
        return;
    }

    g_PppCurrentHeapMgr = D_01B1EB50;
    ego_sync_camera_and_pause();

    ctx.node = D_01B00D30;
    ctx.tick = D_01B00964;
    func_01B19840(&ctx);

    m[0] = &D_01B00F58;
    EgoTaskTag_run_tasks(m);

    ctx.node = D_01B00F70;
    ctx.tick = D_01B00964;
    EgoCtrl_visit(&ctx);

    ctx.node = &D_01B00FB0;
    ctx.tick = D_01B00964;
    EgoCtrl_visit(&ctx);

    if (D_01B00F58.f10 & D_01B00F50) {
        if (D_01B00FB0.f18 == 0) {
            op_func_before_wot_free(D_01B1FBD8);
            MsEffectTerminate(D_01B00B80);
        }
    }
}
