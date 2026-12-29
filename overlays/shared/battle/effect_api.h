#ifndef FFX_P8_API_H
#define FFX_P8_API_H

#include "effect_types.h"

/* Shared prototypes for the P8 battle-effect runtime helpers linked into
 * battle-effect overlays. Pointer parameters that accept interchangeable
 * 16-byte vector/matrix or overlay-local work structs use void * so callers
 * need no casts; return types match the definitions. */

struct ShapeAnimation;
struct EffectScript;
struct TargetShadePulse;

/* Task queue and pool */
P8Task *effect_task_alloc(P8TaskFn fn);
void effect_task_enqueue(P8Task *task);
void effect_task_free(P8Task *task);
void effect_task_pool_init(void);
void effect_task_terminate_after_delay(P8Task *task);
void effect_list_pool_init(void);
void effect_poll_particles_and_terminate(P8Task *task);

/* Particle manager and pools */
void particle_mgr_init(void *mgr, void *data, void *buf, int size);
void *particle_mgr_start(void *mgr, void *obj, int idx, float scale, int delay, int trigger, void *on_frame);
int particle_mgr_update(void *mgr, void *packet);
int particle_mgr_free(void *mgr, void *obj);
struct ShapeAnimation **particle_mgr_get_shape_anim(void *mgr, int idx);
void particle_apply_damage(P8PObj *obj);
void particle_apply_hit_motion_only(P8PObj *obj);
void shape_player_init(void *player, void *anim);
void shape_draw_work_reset(void);
void *simple_particle_pool_init(void *buf, int count);
void *simple_particle_pool_alloc(void);
void *animated_particle_pool_init(void *buf, int count);
void *animated_particle_pool_alloc(void);
P8Task *bounce_particle_pool_init(void *buf, s32 count);
void *bounce_particle_pool_alloc(void);
void particle_obj_pool_init(void *pool, int count);
void *particle_obj_pool_alloc(void);
void anim_particle_pool_init(void *pool, void *buf, int count);
void *anim_particle_pool_alloc(void *pool, void *arg);
void anim_particle_pool_update(void *pool);
void *anim_particle_pool_draw(void *pool, void *draw, void *packet, float depth);
void anim_particle_pool_set_forces(void *pool, float gravity, float drag, float *matrix);
void particle_anim_init(void *anim, void *data);
void particle_projectile_start(void *obj, int mode, float speed);
void animated_trail_init(void *trail, void *data, void *src);
void animated_trail_draw(void *trail, void *mtx, void *pos);
void shape_projectile_start(void *flight, float speed);
void shape_projectile_launch_trail(void *flight);
void shape_projectile_spawn_bounce_debris(void *flight);
void shape_draw_work_reset_packet(P8Task *task);
void effect_motion_particles_done_task(P8Task *task);
void effect_motion_particles_hide_caster_task(P8Task *task);
void death_hide_and_terminate_task(P8Task *task);

/* Target table and character queries */
void effect_targets_init_battle(int effect_id);
void effect_targets_init_field(int arg);
int effect_target_get_chr_id(int idx);
int effect_get_caster_chr_id(void);
void *effect_target_get_handle(int idx);
void *effect_target_get_weapon_handle(int idx, int slot);
void effect_target_get_pos(int idx, void *out, int kind);
void effect_target_set_pos(int idx, float *pos);
void effect_target_get_btl_pos(int idx, float *pos);
void effect_targets_get_center_pos(void *out);
void effect_get_map_center(void *out);
float effect_target_get_yaw(int idx);
float effect_target_get_ground_y(int idx);
float effect_target_get_width(int idx);
float effect_target_get_height_scale(int idx);
int effect_target_is_flying(int idx);
int effect_targets_find_chr_index(int chr);
int effect_target_get_model_id(int idx);
void effect_target_get_bone_pos(int idx, int bone, void *ofs, void *out);
void effect_target_get_bone_mtx(int idx, int bone, void *out);
void effect_target_get_bone_mtx_unscaled(int idx, int bone, void *out);
void effect_target_get_root_mtx(int idx, void *out);
void effect_target_get_root_light_mtx(int idx, void *out);
void effect_target_make_scale_rot_mtx(int idx, void *mtx, void *rot);
void effect_target_set_org_mtx(int idx, void *mtx);
void effect_target_set_visible(int idx, int visible);
void effect_target_set_visible_appear(int idx, int visible);
void effect_target_set_motion_speed(int idx, int speed);
void effect_target_set_damage_motion(int idx, int kind);
void effect_target_set_shade_color(int idx, float r, float g, float b, int frames);
void effect_target_shade_pulse_start(struct TargetShadePulse *pulse);
void effect_target_set_transparent(int idx, float alpha, int frames);
void effect_targets_sort_list(int effect_id, int mode);
int effect_targets_pick_weighted_hits(s8 *out);
void effect_get_caster_bone_pos_indexed(int idx, void *dst);
void effect_get_fog_params(void *fog_dist, void *fog_color);
void effect_apply_damage_all(P8PObj *obj);
void effect_apply_damage_all_no_motion(void);
void effect_target_play_foot_se(int idx, int on);
void effect_target_set_draw_en_effect(int idx, int enable);
void effect_target_set_effect_level(int idx, int level);
void effect_target_set_texture_base(int idx, int image, int clut);
int effect_target_set_calc_norm(int idx, int enable);
int effect_target_set_gravity(int idx, int mode);
void effect_target_bindeff_on(int idx);
void effect_target_bindeff_off(int idx);
int effect_apply_damage(int target_selector, int flags);
void effect_set_party_visible(int visible);
void effect_set_other_allies_visible(int visible);
void effect_set_opponents_visible(int visible);
void effect_caster_face_target(int idx, int ramp_frames, int hold_frames);

/* Motion, sound, and resource cues */
void effect_motion_seq_init(int target, void *seq, const void *cmds);
void effect_motion_seq_init_sys(int target, void *seq, const void *cmds);
int effect_motion_seq_update(void *seq);
void effect_motion_seq_end(void *seq, int motion);
void effect_sys_motion_seq_init(void *seq, void *entries, void *chr);
void effect_sys_motion_seq_update(void *seq);
void effect_sound_seq_init(void *seq, void *res, const void *cmds);
int effect_sound_seq_update(void *seq);
void effect_sound_follower_start(void *obj, void *res, const void *cmds, int mode);
void effect_sound_cue_range(void *res, int from, int to);
void effect_sound_stream_cue(void *res, int idx, int channel);
void effect_tex_clut_cue_range(void *res, u16 from, u16 to);
void effect_se_play(void *res, int idx, int pan, int volume_scale);
void effect_vibrate_stream_play(void *res, int idx, int effect);

/* Screen effects, camera, lighting, GS state, and character loading */
void effect_set_map_color_mod(int on);
void effect_save_screen_color(void);
void effect_screen_blur_start(void *track, int duration);
void effect_screen_fade_gray_start(void *fade, float from, float to, int frames, int delay);
void effect_zoom_blur_start(void *obj, int duration);
void effect_color_flash_start(void *track, int duration);
void effect_screen_shake_start(void *shake, int duration);
void effect_copy_screen_camera_mtx(void *screen, void *camera);
void effect_camera_init(int count);
void effect_camera_free(void);
void effect_camera_update_all(void);
void *effect_camera_get_slot(int idx);
int effect_camera_set_active(int id);
void effect_camera_track_set_table(void *cam, int sel, float *src, int count, int frames_per_key);
void effect_gs_restore_test_zbuf(void);
void effect_gs_set_overlay_blend_state(void);
void effect_get_light_color_mtx(void *out);
void effect_light_mgr_init(void *mgr);
void effect_light_mgr_set_color(void *mgr, int idx, void *target, int duration);
void effect_light_mgr_set_dir(void *mgr, int idx, void *target, int duration);
void effect_light_mgr_restore(void *mgr);
void *effect_chr_alloc_with_mgrp(int id);
void effect_chr_dispose_with_mgrp(int id);
void effect_chr_load_start(int id);
int effect_chr_load_poll(int id);
void effect_chr_path_start(void *path, int target, void *dest, float f0, float f1, float f2, int frames);
int effect_debug_log(char *fmt, ...);
void effect_debug_error(char *fmt, ...);
void effect_debug_screen_locate(int x, int y);
int effect_debug_screen_print(char *fmt, ...);

/* Vector, matrix, curve, and script runtime helpers */
void vec3_dir_to_pitch_yaw(void *out, void *from, void *to);
void vec3_add_rotated_offset(void *rot, void *pos, void *ofs);
float vec3_distance(void *a, void *b);
float bezier_eval_quad(float a, float b, float c, float t);
float bezier_eval_cubic(float a, float b, float c, float d, float t);
float curve_blend_5pt(float a, float b, float c, float d, float e, float t);
float float_table_sample_smooth(float t, float *tbl, int count, int stride);
float angle_table_sample_smooth(float x, float *tbl, int count, int stride);
void mtx_rot_zxy(void *m, void *rot);
void mtx_make_scale_uniform(void *m, float scale);
void effect_vec_copy(void *dst, void *src);
void effect_script_start(void *vm, const void *script);
s32 effect_script_run(struct EffectScript *vm);
void effect_script_particles_poll(P8Task *task);
int timed_effect_ring_update(void *ring);
void timed_effect_ring_init_quiet(void *ring, void *tbl, int count);
void mesh_draw_animated_uv(void *chr, void *mesh, void *model, void *texture, unsigned long tex0, float u, float v, int alpha);
void mesh_draw_influence_spheres(void *chr, void *mesh, void *model, void *normal_matrix, void *light, void *influences, int count);
void vu0_vec3_sub(void *dst, const void *left, const void *right);
float vu0_vec3_length_xz(void *v);

#endif /* FFX_P8_API_H */
