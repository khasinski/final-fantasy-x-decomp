#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_motion_ready;
extern int g_pppUpdatePaused;
extern void *g_PppCurrentHeapMgr;
extern u8 g_particle_heap_mgr[];
extern u8 g_pppScreenMatrix[];
extern u8 g_pppCameraMatrix[];
extern void *g_ppp_packet_buf;
extern void *g_pppPacketPtr;
extern u8 g_tt_scene[];
extern int g_effect_id;
extern int g_effect_frame;

extern int timed_effect_ring_update(void *);

#define SHARED_FN timed_effect_pause_ring_update
#define SHARED_S1 g_particle_heap_mgr
#define SHARED_S2 timed_effect_ring_update
#define SHARED_S3 g_tt_scene
#define SHARED_S4 g_effect_frame
#include "timed_ring_pause_update.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
