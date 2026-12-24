#ifndef OVL_09310_EXTERNS_H
#define OVL_09310_EXTERNS_H

/* Shared extern declarations for overlay container 09310. */
extern unsigned char g_caster_sound_seq[];
extern float g_uv_overlay_scroll;
extern int g_target_spin_delay_frames;
extern int g_target_spin_frames_left;
extern int g_spark_frames_left;
extern int g_uv_overlay_stage;
extern int g_uv_overlay_stage_frames_left;
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern void effect_target_get_pos(int, float *, int);
extern void effect_target_set_calc_norm(int, int);
extern void effect_target_make_scale_rot_mtx(int, void *, float *);

#endif /* OVL_09310_EXTERNS_H */
