#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern int D_01B0065C;
extern u8 D_01B00678;
extern u8 D_01B00C40;
extern char D_01B028F8[];

extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

extern int func_01B02430(char *, ...);
extern void func_01B02598(void *);
extern int func_01B026F0(void *);
extern void func_001CDDD8(void *);

int func_01B01E88(void)
{
    if (D_01B0065C == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00678;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00664;
    if (AtelGetEffectFlag(0) != 0) {
        func_01B02598(&D_01B00C40);
    }
    if (AtelGetEffectFlag(2) != 0) {
        func_01B02598(&D_01B00D50);
    }
    if (AtelGetEffectFlag(1) != 0) {
        func_01B026F0(&D_01B00C40);
        func_01B026F0(&D_01B00D50);
        func_01B02430(D_01B028F8, D_01B00C30);
        func_001CDDD8(D_01B00668);
        return 1;
    }
    D_01B00C30++;
    return 1;
}
