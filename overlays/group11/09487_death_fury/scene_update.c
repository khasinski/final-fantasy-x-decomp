#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_motion_ready;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern struct PtrHolder8 *g_reaper_sound_cue;
extern u8 g_particle_heap_mgr;
extern int g_effect_frame;
extern float g_reaper_anchor_pos[4];
extern int g_tt_scene;

extern void *g_PppCurrentHeapMgr;
extern u8 g_pppCameraMatrix;
extern u8 g_pppScreenMatrix;
extern int g_pppUpdatePaused;
extern void *g_pppPacketPtr;

extern int timed_effect_ring_update(void *);

#include "families/death_magic/reaper_main_update.inc.c"
