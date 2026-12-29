#include "common.h"

#include "shared/battle/resident_api.h"
extern int g_cue_done;
extern int g_ready_sent;
extern int g_motion_ready;
extern int g_effect_id;
extern int g_effect_frame;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern void *g_anim_particle_packet_ptr;
extern u8 g_particle_heap_mgr;
extern int g_tt_scene;
extern char g_msg_frame[];
extern char g_msg_effect_terminate[];

extern void *g_PppCurrentHeapMgr;
extern u8 g_pppCameraMatrix;
extern u8 g_pppScreenMatrix;
extern void *g_pppPacketPtr;

extern int effect_debug_log(char *, ...);
extern int effect_debug_screen_print(char *, ...);
extern void effect_debug_screen_locate(int, int);
extern int timed_effect_ring_update(void *);
extern int timed_effect_ring_end_quiet(void *);

#define SHARED_FN timed_effect_ready_poll
#define SHARED_S1 g_cue_done
#define SHARED_S2 g_ready_sent
#define SHARED_S3 g_effect_id
#define SHARED_S4 g_motion_ready
#include "shared/task/timed/timed_effect_ready_preincrement.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

#define SHARED_FN luca_water_lines_update
#define SHARED_S1 g_motion_ready
#define SHARED_S2 g_particle_heap_mgr
#define SHARED_S3 g_ppp_packet_buf
#define SHARED_S4 g_anim_particle_packet_ptr
#define SHARED_S5 g_anim_particle_packet_buf
#define SHARED_S6 effect_debug_screen_locate
#define SHARED_S7 effect_debug_screen_print
#define SHARED_S8 g_msg_frame
#define SHARED_S9 g_tt_scene
#define SHARED_S10 timed_effect_ring_update
#define SHARED_S11 timed_effect_ring_end_quiet
#define SHARED_S12 effect_debug_log
#define SHARED_S13 g_msg_effect_terminate
#define SHARED_S14 g_effect_id
#define SHARED_S15 g_effect_frame
#include "shared/battle/environment/water_scene_flag_update.inc.c"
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
