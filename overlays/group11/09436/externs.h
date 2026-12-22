#ifndef OVL_09436_EXTERNS_H
#define OVL_09436_EXTERNS_H

/* Shared extern declarations for overlay container 09436. */
extern unsigned char D_01B09290[];
extern void *D_01B092D4;
extern unsigned char *D_01B09358;
extern unsigned char D_01B10360[];
extern unsigned char D_01BD9FC0[];
extern int effect_target_get_chr_id(int);
extern float effect_target_get_width(int);
extern void effect_sound_seq_init(void *, void *, void *);
extern void particle_mgr_start(void *, void *, int, int, int, int, float);
extern void vec3_add_rotated_offset(float *, float *, float *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

#endif /* OVL_09436_EXTERNS_H */
