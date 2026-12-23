#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    void *p00;
    u8 pad04;
    u8 b05;
} CallArg0;

typedef struct {
    void *p00;
} CallArg1;

typedef struct {
    u8 pad00[0x10];
    u32 w10;
} Obj880;

typedef struct {
    u8 pad00[0x18];
    u16 h18;
} Obj8B8;

extern void ego_sync_camera_and_pause(void);
extern void EgoTaskTag_run_tasks(CallArg1 *);
extern void func_1B0BD20(CallArg0 *);
extern void EgoCtrl_visit(CallArg0 *);

extern s32 D_01B00044;
extern u32 D_01B00048;
extern u32 D_01B0004C;
extern void *g_PppCurrentHeapMgr;
extern u8 D_01B101A0;
extern Obj880 D_01B00880;
extern u8 D_01B00894;
extern Obj8B8 D_01B008B8;
extern u32 D_01B004B4;

s32 vitality_update(void)
{
    CallArg0 c0;
    CallArg1 c1;

    func_002B37A0();
    if (D_01B00044 < 4) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B101A0;
    D_01B00048 = D_01B0004C;
    ego_sync_camera_and_pause();
    D_01B00894++;
    c1.p00 = &D_01B00880;
    EgoTaskTag_run_tasks(&c1);
    c0.p00 = &D_01B00670;
    c0.b05 = D_01B00894;
    func_1B0BD20(&c0);
    c0.p00 = &D_01B00898;
    c0.b05 = D_01B00894;
    EgoCtrl_visit(&c0);
    c0.p00 = &D_01B008B8;
    c0.b05 = D_01B00894;
    EgoCtrl_visit(&c0);
    if ((D_01B00880.w10 & 1) && D_01B008B8.h18 == 0) {
        MsEffectTerminate(D_01B004B4);
    }
    return 0;
}
