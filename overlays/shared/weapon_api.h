#ifndef OVL_09688_EXTERNS_H
#define OVL_09688_EXTERNS_H

/* Shared extern declarations for overlay container 09688. */
extern void reels_elem_spawn_particles(int mode, float *position);
extern void *effect_caster_weapon_get_handle(void);
extern void effect_caster_weapon_get_pos(float *dst);
extern void blitz_weapon_draw_mdc_underwater(float *rot, float *pos, int opacity);
extern void effect_target_get_pos(int idx, float *pos, int mode);
extern void vec3_dir_to_pitch_yaw(float *angles, float *from, float *to);
extern float vec3_distance(float *a, float *b);

#endif /* OVL_09688_EXTERNS_H */
