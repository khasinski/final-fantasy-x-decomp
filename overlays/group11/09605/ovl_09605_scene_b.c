/* EE battle-effect overlay 09605: byte-exact C.
 * .text 0x01B00A78..0x01B00C38.
 * Shared vector/matrix, particle scene, and timed callback helpers.
 */
#include "timed_effect.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern int D_01B00478;
extern int D_01B0047C;
extern int D_01B00480;
extern u8 *D_01B00488;
extern int D_01B0048C;
extern HeapMgr D_01B00498;
extern int D_01B005D4;
extern TtRing D_01B005D8;
extern char D_01B01448[];
extern char D_01B01458[];

extern u8 g_pppCameraMatrix[];
extern u8 g_pppScreenMatrix[];
extern void *g_pppPacketPtr;

int func_01B01078(char *fmt, ...);
int func_01B010D0(char *fmt, ...);
void func_01B01110(int a, int b);
int timed_effect_ring_update(TtRing *r);
int timed_effect_ring_end(TtRing *r);

int func_01B00A78(void)
{
    return 1;
}

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 D_01B00478
#define SHARED_S2 D_01B0047C
#define SHARED_S3 D_01B0048C
#define SHARED_S4 D_01B00480
#include "shared/func_01B010A0_09299.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN timed_effect_atel_main_update
#define SHARED_S1 D_01B00480
#define SHARED_S2 D_01B00498
#define SHARED_S3 D_01B00488
#define SHARED_S4 func_01B01110
#define SHARED_S5 func_01B010D0
#define SHARED_S6 D_01B01448
#define SHARED_S7 D_01B005D8
#define SHARED_S8 timed_effect_ring_update
#define SHARED_S9 timed_effect_ring_end
#define SHARED_S10 func_01B01078
#define SHARED_S11 D_01B01458
#define SHARED_S12 D_01B005D4
#define SHARED_S13 D_01B0048C
#include "shared/func_01B00990_09337.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7
#undef SHARED_S8
#undef SHARED_S9
#undef SHARED_S10
#undef SHARED_S11
#undef SHARED_S12
#undef SHARED_S13

int func_01B00C28(void)
{
    return 1;
}

int func_01B00C30(void)
{
    return 1;
}
