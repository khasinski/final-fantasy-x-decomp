#ifndef OVL_09395_EXTERNS_H
#define OVL_09395_EXTERNS_H

/* Shared extern declarations for overlay container 09395. */
extern void *g_PppCurrentHeapMgr;
extern float g_reaper_scale;
extern void *g_effect_oef2;
extern void *g_wisp_shape_anim;
extern unsigned char g_wisp_draw_work[];
extern unsigned char *g_target_chr_ids;
extern int g_target_count;
extern int g_target_death_flags[];
extern float g_reaper_pos[4];
extern float g_reaper_rot[4];
extern float g_reaper_scale_vec[4];
extern unsigned char g_reaper_motion_seq[];
extern int g_glow_uv_offset_u;
extern int g_glow_uv_offset_v;
extern int g_glow_uv_step_1;
extern int g_glow_uv_step_2;

extern int op_oef2_se_on(void *, int, int);
extern void op_spline_xyz(void *, float, void *, void *, int);

#endif /* OVL_09395_EXTERNS_H */
