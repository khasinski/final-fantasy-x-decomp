#ifndef OVL_09649_EXTERNS_H
#define OVL_09649_EXTERNS_H

/* Shared extern declarations for overlay container 09649. */
extern unsigned char g_particle_mgr[];
extern unsigned char *g_ppp_packet_buf;
extern unsigned char *g_shape_packet_buf;
extern unsigned char g_sound_oef2_data[];
extern float effect_target_get_ground_y(int);
extern void effect_target_play_foot_se(int, int);
extern void effect_target_set_org_mtx(int, void *);
extern void effect_get_map_center(void *);

#endif /* OVL_09649_EXTERNS_H */
