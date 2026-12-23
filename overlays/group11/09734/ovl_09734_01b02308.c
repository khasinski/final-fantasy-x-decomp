#include "common.h"

#include "ovl_resident.h"
extern int D_01B007DC;
extern int g_pppUpdatePaused;
extern void *g_PppCurrentHeapMgr;
extern u8 D_01B00800[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppCameraMatrix[];
extern void *D_01B007E4;
extern void *g_pppPacketPtr;
extern u8 D_01B00AA8[];
extern int D_01B007F0;
extern int D_01B009B0;

extern int timed_effect_ring_update(void *);

#define SHARED_FN timed_effect_pause_ring_update
#define SHARED_S1 D_01B00800
#define SHARED_S2 timed_effect_ring_update
#define SHARED_S3 D_01B00AA8
#define SHARED_S4 D_01B009B0
#include "shared/func_01B023C8_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
