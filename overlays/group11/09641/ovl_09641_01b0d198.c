#include "common.h"
#include "externs.h"

typedef struct {
    void *p0;
    u8 b4;
    u8 b5;
} MsgD198;

extern s32 D_01B00044;
extern u8 g_sym_1a040[];
extern s32 D_01B1B0C0;
extern s32 D_01B1B0C4;
extern s32 D_01B0ACA0;
extern u8 g_sym_0d30[];
extern u8 g_sym_0f58[];
extern u8 g_sym_0f70[];
extern u8 g_sym_0fb0[];
extern s32 D_01B00F50;
extern int D_01B00B80;

extern void ego_sync_camera_and_pause(void);
extern void func_01B14D30(void *msg);
extern void EgoTaskTag_run_tasks(void *msg);
extern void EgoCtrl_visit(void *msg);
extern void MsEffectTerminate(int);
s32 aerospark_uw_update(void)
{
    MsgD198 m0;
    void *p10;

    if (D_01B00044 < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = g_sym_1a040;
    ego_sync_camera_and_pause();

    D_01B0ACA0 = 0;
    D_01B1B0C4 = D_01B1B0C0;

    m0.p0 = g_sym_0d30;
    m0.b5 = D_01B00F6C;
    func_01B14D30(&m0);

    p10 = g_sym_0f58;
    EgoTaskTag_run_tasks(&p10);

    m0.p0 = g_sym_0f70;
    m0.b5 = D_01B00F6C;
    EgoCtrl_visit(&m0);

    m0.p0 = g_sym_0fb0;
    m0.b5 = D_01B00F6C;
    EgoCtrl_visit(&m0);

    {
        s32 v = *(s32 *)(g_sym_0f58 + 16) & 1;
        if (v & D_01B00F50) {
            if (*(u16 *)(g_sym_0fb0 + 24) == 0) {
                MsEffectTerminate(D_01B00B80);
            }
        }
    }
    return 0;
}
