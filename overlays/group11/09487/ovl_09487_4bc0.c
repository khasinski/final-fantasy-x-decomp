#include "common.h"

#include "ovl_resident.h"
extern int g_motion_ready;
extern int D_01B007B4;
extern int g_effect_id;
extern struct PtrHolder8 *D_01B007C8;
extern u8 g_particle_heap_mgr;
extern int D_01B00A10;
extern float g_reaper_anchor_pos[4];
extern int D_01B032F8;

extern void *g_PppCurrentHeapMgr;
extern u8 g_pppCameraMatrix;
extern u8 g_pppScreenMatrix;
extern int g_pppUpdatePaused;
extern int g_pppPacketPtr;

extern int timed_effect_ring_update(void *);

#define SHARED_FN reaper_main_update
#define SHARED_S1 g_motion_ready
#define SHARED_S2 g_particle_heap_mgr
#define SHARED_S3 D_01B007B4
#define SHARED_S4 timed_effect_ring_update
#define SHARED_S5 D_01B032F8
#define SHARED_S6 g_effect_id
#define SHARED_S7 D_01B007C8
#define SHARED_S8 g_reaper_anchor_pos
#define SHARED_S9 D_01B00A10
#include "shared/func_01B04BC0_09487.inc.c"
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
