#include "common.h"

#include "ovl_msg_types.h"
#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    u8 pad00[0x10];
    u32 f10 : 1;
    u32 pad10 : 31;
    u32 pad14;
    u16 f18;
} NodeTick_09647_01b071e8;

extern NodeTick_09647_01b071e8 D_01B00A60;
extern NodeTick_09647_01b071e8 D_01B00AB8;
extern u32 D_01B00A58;

extern void ego_sync_camera_and_pause(void);
extern void func_01B120B8(void *);

int energy_ray_short_update(void)
{
    CtxTick ctx;
    void *m[4];

    if (D_01B00044 < 4) {
        return 0;
    }

    func_002B37A0();
    g_PppCurrentHeapMgr = D_01B17448;
    ego_sync_camera_and_pause();

    m[0] = &D_01B00A60;
    EgoTaskTag_run_tasks(m);

    ctx.node = D_01B00830;
    ctx.tick = D_01B00A74;
    func_01B120B8(&ctx);

    ctx.node = D_01B00A78;
    ctx.tick = D_01B00A74;
    EgoCtrl_visit(&ctx);

    ctx.node = &D_01B00AB8;
    ctx.tick = D_01B00A74;
    EgoCtrl_visit(&ctx);

    if (D_01B00A60.f10 & D_01B00A58) {
        if (D_01B00AB8.f18 == 0) {
            MsEffectTerminate(D_01B00678);
        }
    }
    return 0;
}
