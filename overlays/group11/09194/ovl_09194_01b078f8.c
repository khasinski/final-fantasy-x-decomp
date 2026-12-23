#include "common.h"
#include "ovl_resident.h"

typedef struct {
    void *p0;
    u8 f4;
    u8 tag;
    u8 pad6[0xA];
} Msg78F8;

typedef struct {
    void *p0;
    u8 pad4[0xC];
} Msg78F8B;

typedef struct {
    u8 pad00[0x10];
    u32 f10 : 1;
} ObjA60;

typedef struct {
    u8 pad00[0x18];
    u16 count;
} ObjAB8;

extern int D_01B00044;
extern int D_01B0067C;
extern u8 D_01B00830[];
extern int D_01B00A58;
extern ObjA60 D_01B00A60;
extern u8 D_01B00A74;
extern u8 D_01B00A78[];
extern ObjAB8 D_01B00AB8;
extern void *D_01B17B58[];
extern void *g_PppCurrentHeapMgr;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(Msg78F8B *);
extern void func_01B127C8(Msg78F8 *);
extern void EgoCtrl_visit(Msg78F8 *);

int ego_effect_tick_tasks_first(void)
{
    Msg78F8 m0;
    Msg78F8B m1;

    if (D_01B00044 < 4) {
        return 0;
    }

    g_PppCurrentHeapMgr = D_01B17B58;
    ego_sync_camera_and_pause();

    m1.p0 = &D_01B00A60;
    EgoTaskTag_run_tasks(&m1);

    m0.p0 = D_01B00830;
    m0.tag = D_01B00A74;
    func_01B127C8(&m0);

    m0.p0 = D_01B00A78;
    m0.tag = D_01B00A74;
    EgoCtrl_visit(&m0);

    m0.p0 = &D_01B00AB8;
    m0.tag = D_01B00A74;
    EgoCtrl_visit(&m0);

    if (D_01B00A60.f10 & D_01B00A58) {
        if (D_01B00AB8.count == 0) {
            MsEffectTerminate(D_01B0067C);
        }
    }

    return 0;
}
