#ifndef OVL_09533_EXTERNS_H
#define OVL_09533_EXTERNS_H

/* Shared extern declarations for overlay container 09533. */
extern unsigned char g_shape_draw_work;
extern int vec3_normalize_len(float *);
extern void anim_particle_pool_init(void *, void *, int);
extern void anim_particle_pool_update(void *);
extern int anim_particle_pool_draw(void *, void *, int, float);
extern void anim_particle_pool_set_forces(void *, int, float, float);

#endif /* OVL_09533_EXTERNS_H */
