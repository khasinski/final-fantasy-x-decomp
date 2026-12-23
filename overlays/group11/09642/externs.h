#ifndef OVL_09642_EXTERNS_H
#define OVL_09642_EXTERNS_H

/* Shared extern declarations for overlay container 09642. */
extern struct Chr *effect_target_get_weapon_handle(int, int);
extern void effect_target_set_effect_level(int, int);
extern void effect_target_set_visible(int, int);
extern void effect_target_set_calc_norm(int, int);
extern void effect_target_make_scale_rot_mtx(int, void *, void *);
extern void vec3_add_rotated_offset(void *, void *, void *);

#endif /* OVL_09642_EXTERNS_H */
