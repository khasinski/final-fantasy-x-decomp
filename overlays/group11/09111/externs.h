#ifndef OVL_09111_EXTERNS_H
#define OVL_09111_EXTERNS_H

/* Shared extern declarations for overlay container 09111. */
extern int g_approach_frames_left;
extern int g_damage_applied;
extern void *g_ppp_packet_buf;
extern unsigned char g_res_data[];
extern int effect_get_caster_chr_id(void);
extern float effect_target_get_yaw(int);
extern void effect_target_get_pos(int, void *, int);
extern void effect_apply_damage(int, int);
extern void vec3_dir_to_pitch_yaw(void *, void *, void *);

#endif /* OVL_09111_EXTERNS_H */
