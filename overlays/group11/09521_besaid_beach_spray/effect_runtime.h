#ifndef OVL_09521_EXTERNS_H
#define OVL_09521_EXTERNS_H

#include "shared/particle/animated/animated_particle.h"

/* Shared extern declarations for overlay container 09521. */
extern int g_motion_ready;
extern void *g_ppp_packet_buf;
extern void *g_anim_particle_packet_buf;
extern int g_effect_id;
extern void *g_splash_shape_anim; /* ShapeAnimation; with that type the store in besaid_splash_effect_init differs */
extern ShapeDrawWork g_shape_draw_work;
extern AnimatedParticlePool g_splash_particle_pools[2];
struct Chr;
extern struct Chr *g_tidus_chr;
extern int g_effect_frame;
extern unsigned char g_s1_tt_scene[];
extern unsigned char g_s2_tt_scene[];
extern unsigned char g_s3_tt_scene[];
extern unsigned char g_s4_tt_scene[];
extern unsigned char g_s5_tt_scene[];

extern int effect_debug_log(char *, ...);
extern void anim_particle_pool_init(AnimatedParticlePool *, AnimatedParticle *, int);
extern void anim_particle_pool_update(AnimatedParticlePool *);
extern AnimatedParticle *anim_particle_pool_alloc(AnimatedParticlePool *, ShapeAnimation *);
extern void *anim_particle_pool_draw(AnimatedParticlePool *, ShapeDrawParams *, void *, float);
extern void anim_particle_pool_set_forces(AnimatedParticlePool *, float gravity, float drag, float *matrix);
extern void besaid_splash_spawn_droplet(AnimatedParticlePool *, ShapeAnimation *, float *);
extern void besaid_splash_spawn_ball_spray(AnimatedParticlePool *, ShapeAnimation *, float *);

#endif /* OVL_09521_EXTERNS_H */
