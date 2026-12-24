#ifndef OVL_09064_EXTERNS_H
#define OVL_09064_EXTERNS_H

/* Shared extern declarations for overlay container 09064. */
extern void *g_PppCurrentHeapMgr;
extern void *g_pppPacketPtr;
extern int g_scan_success;
extern float g_blur_alpha;
extern int g_libra_window_closed;
extern int g_motion_ready;
extern void *g_ppp_packet_buf;
extern int g_effect_id;
extern unsigned char *g_target_ids;
extern void *g_effect_oef2;
extern unsigned char g_particle_heap_mgr[];
extern int g_blur_stop_layer;
extern unsigned char g_scan_libra_tt_scene[];
extern void effect_debug_screen_locate(int, int);
extern void scan_dma_blend_fb_offset(void *, float, float, float, float, float, float, float, float, float);

#endif /* OVL_09064_EXTERNS_H */
