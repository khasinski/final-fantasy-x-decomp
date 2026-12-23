#ifndef OVL_09492_EXTERNS_H
#define OVL_09492_EXTERNS_H

/* Shared extern declarations for overlay container 09492. */
extern unsigned char g_effect_oef2_data[];
extern float effect_target_get_yaw(int);
extern void effect_get_map_center(float *);
extern void vec3_dir_to_pitch_yaw(float *, float *, float *);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern float vec3_distance_xz(float *, float *);
extern float angle_unwrap_signed(float, float);
extern void effect_target_get_pos(int, float *, int);

#endif /* OVL_09492_EXTERNS_H */
