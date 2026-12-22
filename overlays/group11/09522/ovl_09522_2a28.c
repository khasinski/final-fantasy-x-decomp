/* Shared 09522-family frame tick (256 B, 11 containers). */
#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern int g_ovl_44;
extern int g_ovl_48;
extern int g_ovl_4c;
extern int g_ovl_75c;
extern u8 g_ovl_b34;
extern void *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(void *);
extern void fn_ovl_8d58(void *);
extern void EgoCtrl_visit(void *);

int ego_effect_tick_hooked(void)
{
    struct {
        void *p00;
        u8 pad04;
        u8 b05;
        u8 pad06[2];
    } a00;
    void *a10;

    if (g_ovl_44 < 4) {
        return 0;
    }
    func_002B37A0();
    g_PppCurrentHeapMgr = g_ovl_d1d0;
    g_ovl_48 = g_ovl_4c;
    ego_sync_camera_and_pause();

    g_ovl_b34++;
    a10 = g_ovl_b20;
    EgoTaskTag_run_tasks(&a10);

    a00.p00 = g_ovl_910;
    a00.b05 = g_ovl_b34;
    fn_ovl_8d58(&a00);

    a00.p00 = g_ovl_b38;
    a00.b05 = g_ovl_b34;
    EgoCtrl_visit(&a00);

    a00.p00 = g_ovl_b58;
    a00.b05 = g_ovl_b34;
    EgoCtrl_visit(&a00);

    if ((*(u32 *)(g_ovl_b20 + 0x10) & 1) && *(u16 *)(g_ovl_b58 + 0x18) == 0) {
        MsEffectTerminate(g_ovl_75c);
    }
    return 0;
}
