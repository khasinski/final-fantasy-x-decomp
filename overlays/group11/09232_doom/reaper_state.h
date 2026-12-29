#ifndef OVL_09232_EXTERNS_H
#define OVL_09232_EXTERNS_H

/* Shared extern declarations for overlay container 09232. */
extern float g_reaper_scale;
extern float g_reaper_scale_vec[4];
extern float g_reaper_org_mtx[16];
extern unsigned char g_reaper_motion_seq[];
extern int g_glow_uv_offset_u;
extern int g_glow_uv_offset_v;
extern int g_glow_uv_step_1;
extern int g_glow_uv_step_2;
extern unsigned short g_debug_pad_held;
extern unsigned short g_debug_pad_trig;
extern unsigned char g_debug_move_mode;
extern int effect_chr_get_team_side(int);
extern float Ch_GetThicknessBtl(void *);
extern void effect_debug_line_pkt_alloc(void);
extern void effect_debug_line_pkt_free(void);

#endif /* OVL_09232_EXTERNS_H */
