#include "common.h"

#include "ovl_resident.h"
#include "ovl_globals.h"
#include "externs.h"
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;

extern u8 D_01B00880[];
extern int D_01B01260[];
extern int D_01B01370[];
extern int D_01B01480[];
extern int D_01B01590[];

extern char D_01B04698[];
extern char D_01B046A8[];
extern char D_01B046B8[];
extern char D_01B046C8[];
extern char D_01B046D8[];

int func_01B03858(char *, ...);
void func_01B038B0(char *, ...);
void func_01B038F0(int, int);
void timed_effect_ring_update(void *);
int timed_effect_ring_end_quiet(void *);

int geosgano_effect_update(void)
{
    if (D_01B00858 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = D_01B00880;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00860;
    D_01B00868 = D_01B00864;
    if (AtelGetEffectFlag(1) != 0) {
        func_01B038F0(0x20, 0x1A);
        func_01B038B0(D_01B04698, D_01B01260[0]);
        timed_effect_ring_update(D_01B01260);
    }
    if (AtelGetEffectFlag(2) != 0) {
        func_01B038F0(0x20, 0x1B);
        func_01B038B0(D_01B046A8, D_01B01370[0]);
        timed_effect_ring_update(D_01B01370);
    }
    if (AtelGetEffectFlag(3) != 0) {
        func_01B038F0(0x20, 0x1C);
        func_01B038B0(D_01B046B8, D_01B01480[0]);
        timed_effect_ring_update(D_01B01480);
    }
    if (AtelGetEffectFlag(4) != 0) {
        func_01B038F0(0x20, 0x1D);
        func_01B038B0(D_01B046C8, D_01B01590[0]);
        timed_effect_ring_update(D_01B01590);
    }
    if (AtelGetEffectFlag(5) != 0) {
        timed_effect_ring_end_quiet(D_01B01260);
        timed_effect_ring_end_quiet(D_01B01370);
        timed_effect_ring_end_quiet(D_01B01480);
        timed_effect_ring_end_quiet(D_01B01590);
        func_01B03858(D_01B046D8, D_01B01258);
        MsEffectTerminate(D_01B00870);
        return 1;
    }
    D_01B01258++;
    return 1;
}
