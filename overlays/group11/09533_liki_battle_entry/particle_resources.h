#ifndef OVL_09533_EXTERNS_H
#define OVL_09533_EXTERNS_H

/* Shared extern declarations for overlay container 09533. */
#include "shared/particle/animated/animated_particle.h"

struct Chr;

extern ShapeDrawWork g_shape_draw_work;
extern void *g_anim_particle_packet_ptr;
extern ShapeAnimation *g_bubble_shape_anim;
extern ShapeAnimation *g_smoke_shape_anim;
extern struct Chr *g_monster4_chr;
extern float g_monster4_pos_history[10][4];     /* the newest first */
extern char g_msg_per_overflow[];

extern int effect_debug_log(char *, ...);
extern float vec3_normalize_len(float *);
extern void anim_particle_pool_init(AnimatedParticlePool *, AnimatedParticle *, int);
extern void anim_particle_pool_update(AnimatedParticlePool *);
extern AnimatedParticle *anim_particle_pool_alloc(AnimatedParticlePool *, ShapeAnimation *);
extern void *anim_particle_pool_draw(AnimatedParticlePool *, ShapeDrawParams *, void *, float);
extern void anim_particle_pool_set_forces(AnimatedParticlePool *, float, float, float *);

#endif /* OVL_09533_EXTERNS_H */
