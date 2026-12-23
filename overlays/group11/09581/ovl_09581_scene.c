/* EE Battle-Effect Overlay: group 0x11, file 09337
 * Load base: 0x01B00000, .text: 0x01B00618..0x01B00EB4
 *
 * Particle scene shell ("tt_scene"): ppp part start/run/free, a small timed-callback ring
 * (24-byte entries, 8-byte slots) and debug-print stubs.
 */
#include "ffx/oef2.h"
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern int D_01B00520;
extern int D_01B00524;
extern int D_01B00528;
extern u8 *D_01B0052C;
extern u8 *D_01B00530;
extern int D_01B00534;
extern Oef2Hdr *D_01B00538;
extern HeapCfg *D_01B0053C;
extern HeapMgr D_01B00540;
extern TtRing D_01B00698;
extern TtEnt D_01B004D0[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01390[];
extern u8 D_01B2D720[];
extern char D_01B01328[];

extern void *g_pppPacketPtr;

int func_01B00F88(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

void home_pyreflies_lerp_origin(void);

int home_pyreflies_init(int a)
{
    u8 *base;
    HeapCfg *c;

    home_pyreflies_lerp_origin();
    func_01B00F88(D_01B01328);
    base = D_01B2D720;
    D_01B0052C = base;
    D_01B00530 = base + 0x80000;
    D_01B00534 = a;
    D_01B00538 = (Oef2Hdr *)D_01B01390;
    op_oef2_set2(D_01B00538);
    op_oef2_tex_clut_cue_multi(D_01B00538, 0, 1000, 0x2000);
    D_01B0053C = op_oef2_a_get(D_01B00538, 8, 0);
    _pppInitData(D_01B0053C, D_01B00040);
    pppInitEnv(&D_01B00540, D_01B0053C, D_01B0052C, 0x80000);
    c = D_01B0053C;
    BindParticleResources(&D_01B00540, c);
    timed_effect_ring_init(&D_01B00698, D_01B004D0, 2);
    return 1;
}

int func_01B00CF0(void)
{
    return 1;
}

int func_01B00CF8(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00520
#define SHARED_S2 D_01B00524
#define SHARED_S3 D_01B00534
#define SHARED_S4 D_01B00528
#include "shared/func_01B010A0_09299.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

extern int D_01B00694;
extern char D_01B01338[];
extern char D_01B01340[];
int func_01B00FE0(char *fmt, ...);
void func_01B01020(int, int);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int home_pyreflies_update(void)
{
    /* DEBT(PADDING): unused local matching original 0x30 stack frame. */
    int pad[4];
    (void)pad;
    if (Sg_GetCurExecFrames() == 0 || D_01B00528 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00540;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00530;
    if (AtelGetEffectFlag(0) != 0) {
        func_01B01020(0x820, 0x80E);
        func_01B00FE0(D_01B01338, D_01B00698.frame);
        timed_effect_ring_update(&D_01B00698);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end_quiet(&D_01B00698);
        func_01B00F88(D_01B01340, D_01B00694);
        MsEffectTerminate(D_01B00534);
        return 1;
    }
    D_01B00694++;
    return 1;
}
