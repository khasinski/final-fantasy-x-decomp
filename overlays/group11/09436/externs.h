#ifndef OVL_09436_EXTERNS_H
#define OVL_09436_EXTERNS_H

/* Shared extern declarations for overlay container 09436. */
extern unsigned char g_particle_mgr[];
extern void *g_ppp_packet_buf;
extern unsigned char *g_scene_work;
extern unsigned char g_effect_oef2_data[];
extern unsigned char g_work_mem[];
extern int effect_target_get_chr_id(int);
extern float effect_target_get_width(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

#endif /* OVL_09436_EXTERNS_H */
