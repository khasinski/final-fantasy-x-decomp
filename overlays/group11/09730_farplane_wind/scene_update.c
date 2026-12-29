#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern u8 *g_ppp_packet_buf;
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

#define SHARED_FN timed_effect_ready_poll_motion
#define SHARED_S1 g_cue_done
#define SHARED_S2 g_ready_sent
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/task/timed/timed_effect_motion_ready.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN reaper_main_update
#define SHARED_S1 g_motion_ready
#define SHARED_S2 g_particle_heap_mgr
#define SHARED_S3 g_ppp_packet_buf
#define SHARED_S4 timed_effect_ring_update
#define SHARED_S5 g_tt_scene
#define SHARED_S6 g_effect_id
#define SHARED_S7 g_reaper_sound_cue
#define SHARED_S8 g_reaper_anchor_pos
#define SHARED_S9 g_effect_frame
#include "families/death_magic/reaper_main_update.inc.c"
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
