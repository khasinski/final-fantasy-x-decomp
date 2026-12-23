#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x140];
    u8 *p140;
    u8 *p144;
    u8 *p148;
} Node4790;

typedef struct {
    u8 pad00[0x50];
    Node4790 *p50;
    u8 pad54[0xAC];
} Entry4790;

typedef struct {
    u8 pad00[0x10];
    u32 flags;
} B40Struct;

extern int D_01B00044;
extern u32 D_01B00048;
extern u32 D_01B0004C;
extern u8 D_01B0F4D0[];
extern void *g_PppCurrentHeapMgr;
extern B40Struct D_01B00B40;
extern u8 D_01B00B54;
extern u8 D_01B00930[];
extern u8 D_01B00B58[];
extern u8 D_01B00B78[];
extern u32 D_01B005C8;
extern int D_01B005CC;
extern int D_01B005D0;
extern Entry4790 *D_01B005D4;
extern u8 D_01B0F4C0[];
extern u32 D_01B00780;

void ego_sync_camera_and_pause(void);
void EgoTaskTag_run_tasks(void *);
void func_01B0A738(void *);
void EgoCtrl_visit(void *);
int effect_debug_pad_transform_ctrl(void *, void *, void *);
void debug_draw_axis_cross(void);
extern void MsEffectTerminate(int);
int geosgano_collapse_update(void)
{
    struct {
        void *a;
        u8 pad4;
        u8 b5;
        u8 pad6[0xA];
        void *p10;
    } arg;

    if (D_01B00044 >= 4) {
        g_PppCurrentHeapMgr = D_01B0F4D0;
        D_01B00048 = D_01B0004C;
        ego_sync_camera_and_pause();
        D_01B00B54++;
        arg.p10 = &D_01B00B40;
        EgoTaskTag_run_tasks(&arg.p10);
        arg.a = D_01B00930;
        arg.b5 = D_01B00B54;
        func_01B0A738(&arg);
        arg.a = D_01B00B58;
        arg.b5 = D_01B00B54;
        EgoCtrl_visit(&arg);
        if (D_01B005C8 != 0) {
            Node4790 *n = D_01B005D4[D_01B005D0].p50;
            int s2 = effect_debug_pad_transform_ctrl(n->p140 + 0x20, n->p148 + 0x20, n->p144 + 0x20);
            arg.a = D_01B005D4[D_01B005D0].p50;
            arg.b5 = D_01B00B54;
            func_01B0A738(&arg);
            *(u_long128 *)D_01B0F4C0 = *(u_long128 *)(D_01B005D4[D_01B005D0].p50->p140 + 0x20);
            debug_draw_axis_cross();
            if (s2 & 2) {
                D_01B005D0++;
                if (D_01B005D0 >= D_01B005CC) {
                    D_01B005D0 = 0;
                }
            } else if (s2 & 1) {
                D_01B005D0--;
                if (D_01B005D0 < 0) {
                    D_01B005D0 = D_01B005CC - 1;
                }
            }
        }
        arg.a = D_01B00B78;
        arg.b5 = D_01B00B54;
        EgoCtrl_visit(&arg);
        if ((D_01B00B40.flags & 1) == 0) {
            return 0;
        }
        if (*(u16 *)(D_01B00B78 + 0x18) != 0) {
            return 0;
        }
        MsEffectTerminate(D_01B00780);
    }
    return 0;
}
