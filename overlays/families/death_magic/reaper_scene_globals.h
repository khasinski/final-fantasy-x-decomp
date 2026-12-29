#ifndef OVL_09142_EXTERNS_H
#define OVL_09142_EXTERNS_H

/* Shared extern declarations for overlay container 09142. */
extern void *g_PppCurrentHeapMgr;
extern void *g_effect_oef2;
extern float g_reaper_pos[4];
extern float g_reaper_org_mtx[16];
extern unsigned char g_target_dies_motion_seq[];
extern unsigned char g_target_survives_motion_seq[];
extern int g_glow_uv_offset_u;
extern int g_glow_uv_offset_v;
extern int g_glow_uv_step_1;
extern int g_glow_uv_step_2;
extern unsigned short g_debug_pad_held;
extern unsigned short g_debug_pad_trig;
extern unsigned char g_debug_move_mode;
extern void effect_debug_line_pkt_alloc(void);
extern void effect_debug_line_pkt_free(void);
extern void effect_debug_draw_matrix_axes(void *, float);
extern void effect_debug_draw_point(void *, float);

#endif /* OVL_09142_EXTERNS_H */
