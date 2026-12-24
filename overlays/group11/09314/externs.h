#ifndef OVL_09314_EXTERNS_H
#define OVL_09314_EXTERNS_H

/* Shared extern declarations for overlay container 09314. */
struct Oef2Hdr;
extern struct Oef2Hdr g_effect_oef2_data;
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_caster_face_target(int, int, int);
extern void effect_task_free(void *);
extern void vec3_add_rotated_offset(void *, void *, void *);
extern void shape_player_init(void *, void *);

#endif /* OVL_09314_EXTERNS_H */
