/* Battle-effect overlay 09580: byte-exact C helpers and callbacks. */
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern int D_01B00598;
extern int D_01B0059C;
extern int D_01B005A0;
extern u8 *D_01B005A8;
extern int D_01B005AC;
extern HeapMgr D_01B005B8;
extern int D_01B008F4;
extern TtRing D_01B008F8;
extern char D_01B01978[];

extern void *g_pppPacketPtr;

int func_01B01570(char *fmt, ...);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int func_01B00F98(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00598
#define SHARED_S2 D_01B0059C
#define SHARED_S3 D_01B005AC
#define SHARED_S4 D_01B005A0
#include "shared/func_01B010A0_09299.inc.c"
#include "ovl_globals.h"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

int home_pyrefly_effect_update(void)
{
    if (D_01B005A0 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &D_01B005B8;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = D_01B005A8;
    if (AtelGetEffectFlag(0) != 0) {
        timed_effect_ring_update(&D_01B008F8);
    }
    if (AtelGetEffectFlag(1) != 0) {
        timed_effect_ring_end(&D_01B008F8);
        func_01B01570(D_01B01978, D_01B008F4);
        MsEffectTerminate(D_01B005AC);
        return 1;
    }
    D_01B008F4 = D_01B008F4 + 1;
    return 1;
}

int func_01B01120(void)
{
    return 1;
}

int func_01B01128(void)
{
    return 1;
}
