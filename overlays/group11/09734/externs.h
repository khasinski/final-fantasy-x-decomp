#ifndef OVL_09734_EXTERNS_H
#define OVL_09734_EXTERNS_H

/* Shared extern declarations for overlay container 09734. */
extern void *g_PppCurrentHeapMgr;
extern float g_reaper_scale;
extern float g_finger_beam_scale;
extern float g_finger_beam_offset_y;
extern void *g_reaper_mdc;
extern int g_motion_ready;
extern int g_effect_id;
extern unsigned char D_01B00800[];
extern float g_reaper_scale_vec[4];
extern unsigned char g_reaper_org_mtx[];
extern void *g_target_chr;
extern int g_glow_uv_offset_u;
extern int g_glow_uv_offset_v;
extern int g_glow_uv_step_1;
extern int g_glow_uv_step_2;
extern unsigned short g_debug_pad_held;
extern unsigned short g_debug_pad_trig;
extern unsigned char g_debug_move_mode;
struct PppMngFull;
extern void _pppAllFreePObject(struct PppMngFull *);
#endif /* OVL_09734_EXTERNS_H */
