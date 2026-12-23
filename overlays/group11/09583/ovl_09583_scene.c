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
extern int D_01B00BA0;
extern int D_01B00BA4;
extern int D_01B00BA8;
extern u8 *D_01B00BAC;
extern u8 *D_01B00BB0;
extern int D_01B00BB4;
extern Oef2Hdr *D_01B00BB8;
extern HeapCfg *D_01B00BBC;
extern HeapMgr D_01B00BC8;
extern TtRing D_01B00D88;
extern TtEnt D_01B00B58[];
extern T6_PrOps D_01B00040[];
extern u8 D_01B01BF0[];
extern u8 D_01BAC320[];
extern char D_01B01B88[];

extern void *g_pppPacketPtr;

int func_01B017B8(char *fmt, ...);
void timed_effect_ring_init(TtRing *r, TtEnt *tbl, int n);

extern TtRing D_01B00E98;
extern TtEnt D_01B00B88[];

int evrae_pyreflies_init(int a)
{
    u8 *base;
    HeapCfg *c;

    func_01B017B8(D_01B01B88);
    base = D_01BAC320;
    D_01B00BAC = base;
    D_01B00BB0 = base + 0x80000;
    D_01B00BB4 = a;
    D_01B00BB8 = (Oef2Hdr *)D_01B01BF0;
    op_oef2_set2(D_01B00BB8);
    op_oef2_tex_clut_cue_multi(D_01B00BB8, 0, 1000, 0x2000);
    D_01B00BBC = op_oef2_a_get(D_01B00BB8, 8, 0);
    _pppInitData(D_01B00BBC, D_01B00040);
    pppInitEnv(&D_01B00BC8, D_01B00BBC, D_01B00BAC, 0x80000);
    c = D_01B00BBC;
    BindParticleResources(&D_01B00BC8, c);
    timed_effect_ring_init(&D_01B00D88, D_01B00B58, 2);
    timed_effect_ring_init(&D_01B00E98, D_01B00B88, 1);
    return 1;
}

int func_01B014E0(void)
{
    return 1;
}

int func_01B014E8(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00BA0
#define SHARED_S2 D_01B00BA4
#define SHARED_S3 D_01B00BB4
#define SHARED_S4 D_01B00BA8
#include "shared/func_01B010A0_09299.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

extern int D_01B00D84;
extern char D_01B01B98[];
extern char D_01B01BA0[];
int func_01B01810(char *fmt, ...);
void func_01B01850(int, int);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end_quiet(TtRing *r);

int evrae_pyreflies_update(void)
{
    if (D_01B00BA8 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B00BC8;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B00BB0;
    if (AtelGetEffectFlag(0) != 0) {
        func_01B01850(0x20, 0x1A);
        func_01B01850(0x20, 0);
        func_01B01810(D_01B01B98, D_01B00D88.frame);
        timed_effect_ring_update(&D_01B00D88);
    }
    if (AtelGetEffectFlag(1) != 0) {
        func_01B01850(0x20, 1);
        func_01B01810(D_01B01B98, D_01B00E98.frame);
        timed_effect_ring_update(&D_01B00E98);
    }
    if (AtelGetEffectFlag(2) != 0) {
        timed_effect_ring_end_quiet(&D_01B00D88);
        timed_effect_ring_end_quiet(&D_01B00E98);
        func_01B017B8(D_01B01BA0, D_01B00D84);
        MsEffectTerminate(D_01B00BB4);
        return 1;
    }
    D_01B00D84++;
    return 1;
}
