#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
typedef struct {
    int frame;
    u8 pad04[0x10C];
} TtRing_09419;

extern int D_01B007C8;
extern int D_01B007CC;
extern u8 D_01B007E8;
extern TtRing_09419 D_01B01060;
extern TtRing_09419 D_01B01170;
extern TtRing_09419 D_01B01280;
extern TtRing_09419 D_01B01390;
extern char D_01B04248[];
extern char D_01B04258[];
extern char D_01B04268[];
extern char D_01B04278[];
extern char D_01B04288[];

extern void *g_PppCurrentHeapMgr;
extern int g_pppPacketPtr;

extern int func_01B03408(char *, ...);
extern void func_01B03460(char *, ...);
extern void func_01B034A0(int, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);

int geosgano_escape_effect_update(void)
{
    if (D_01B007C0 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B007E8;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = D_01B007C8;
    D_01B007D0 = D_01B007CC;
    if (AtelGetEffectFlag(0) != 0) {
        func_01B034A0(0x20, 0x1A);
        func_01B03460(D_01B04248, D_01B01060.frame);
        timed_effect_ring_update(&D_01B01060);
    }
    if (AtelGetEffectFlag(1) != 0) {
        func_01B034A0(0x20, 0x1B);
        func_01B03460(D_01B04258, D_01B01170.frame);
        timed_effect_ring_update(&D_01B01170);
    }
    if (AtelGetEffectFlag(2) != 0) {
        func_01B034A0(0x20, 0x1C);
        func_01B03460(D_01B04268, D_01B01280.frame);
        timed_effect_ring_update(&D_01B01280);
    }
    if (AtelGetEffectFlag(3) != 0) {
        func_01B034A0(0x20, 0x1D);
        func_01B03460(D_01B04278, D_01B01390.frame);
        timed_effect_ring_update(&D_01B01390);
    }
    if (AtelGetEffectFlag(4) != 0) {
        timed_effect_ring_end_quiet(&D_01B01060);
        timed_effect_ring_end_quiet(&D_01B01170);
        timed_effect_ring_end_quiet(&D_01B01280);
        timed_effect_ring_end_quiet(&D_01B01390);
        func_01B03408(D_01B04288, D_01B01058);
        MsEffectTerminate(D_01B007D8);
        return 1;
    }
    D_01B01058++;
    return 1;
}
