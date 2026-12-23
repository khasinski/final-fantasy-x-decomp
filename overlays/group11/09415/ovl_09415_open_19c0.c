#include "common.h"

#include "ovl_resident.h"
extern int D_01B00578;
extern int D_01B0057C;
extern int D_01B00594;
extern void *D_01B005A0;
extern void *D_01B005A4;
extern void *D_01B005A8;
extern u8 D_01B005B8;
extern int D_01B00AF0;
extern char D_01B029C8[];
extern char D_01B029D8[];

extern void *g_PppCurrentHeapMgr;
extern u8 g_pppCameraMatrix;
extern u8 g_pppScreenMatrix;
extern void *g_pppPacketPtr;

extern int func_01B01CA8(char *, ...);
extern void func_01B01D00(char *, ...);
extern void func_01B01D40(int, int);
extern void timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);

#define SHARED_FN sahagin_splash_update
#define SHARED_S1 D_01B00578
#define SHARED_S2 D_01B005B8
#define SHARED_S3 D_01B005A0
#define SHARED_S4 D_01B005A8
#define SHARED_S5 D_01B005A4
#define SHARED_S6 func_01B01D40
#define SHARED_S7 func_01B01D00
#define SHARED_S8 D_01B029C8
#define SHARED_S9 D_01B00AF0
#define SHARED_S10 timed_effect_ring_update
#define SHARED_S11 timed_effect_ring_end_quiet
#define SHARED_S12 func_01B01CA8
#define SHARED_S13 D_01B029D8
#define SHARED_S14 D_01B0057C
#define SHARED_S15 D_01B00594
#include "shared/func_01B019C0_09415.inc.c"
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
#undef SHARED_S14
#undef SHARED_S15
