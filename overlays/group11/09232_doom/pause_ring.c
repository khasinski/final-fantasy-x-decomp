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

#define SHARED_FRAME_COUNTER g_effect_frame
#include "timed_ring_pause_update.inc.c"
#undef SHARED_FRAME_COUNTER
