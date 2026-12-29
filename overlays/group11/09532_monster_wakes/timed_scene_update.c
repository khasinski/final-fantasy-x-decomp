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

#include "shared/task/timed/timed_effect_ready_preincrement.inc.c"

#define SHARED_FN luca_water_lines_update
#define SHARED_SHAPE_PACKET_PTR g_anim_particle_packet_ptr
#define SHARED_SHAPE_PACKET_BUF g_anim_particle_packet_buf
#define SHARED_TIME_MESSAGE g_msg_frame
#include "shared/battle/environment/water_scene_flag_update.inc.c"
#undef SHARED_FN
#undef SHARED_SHAPE_PACKET_PTR
#undef SHARED_SHAPE_PACKET_BUF
#undef SHARED_TIME_MESSAGE
