#ifndef OVL_09654_EXTERNS_H
#define OVL_09654_EXTERNS_H

#include "paired_scene.h"

/* Shared extern declarations for overlay container 09654. */
extern int g_cnt_ee8[2];
extern void *zanmato_slice_target_mesh(void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern float effect_camera_get_depth_scale(void);
extern void effect_target_get_opt_pos(int, int, void *);
extern void effect_copy_screen_camera_mtx(void *, void *);
extern void *effect_target_get_handle(int);
extern void effect_task_free(void *);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern int particle_mgr_start(void *, void *, int, int, int, int, float);
extern void effect_target_get_root_mtx(int, void *);
extern void effect_target_set_motion_speed(int, int);
extern void effect_target_draw_flags_save(int);
extern void effect_target_set_visible(int, int);
extern void effect_target_set_visible_appear(int, int);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);
extern void effect_color_flash_start(void *, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern PairedScene *g_state_db20;
extern void *g_slice_vertex_buf;
extern void *g_slice_tri_buf;
extern unsigned char g_particle_mgr[];

#endif /* OVL_09654_EXTERNS_H */
