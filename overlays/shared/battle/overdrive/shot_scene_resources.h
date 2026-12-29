#ifndef FFX_09490_SCENE_H
#define FFX_09490_SCENE_H

#include "shared/script/effect_script.h"
#include "shared/particle/trail/trail_flight.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "shared/draw/vu0_overlay.h"

typedef TrailScene ReelsScene;

extern ReelsScene *g_scene;
extern P8PppMgr g_particle_mgr;

P8Task *effect_task_alloc(P8TaskFn);
void effect_task_free(P8Task *);
void effect_task_enqueue(P8Task *);
P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, float, int, int, P8PObjFn);
int particle_mgr_free(P8PppMgr *, P8PObj *);

struct Chr;
struct MdcHdr;
extern struct MdcHdr *g_weapon_mdc;

void reels_elem_spawn_fire_particles(float *);
void reels_elem_spawn_ice_particles(float *);
void reels_elem_spawn_water_particles(float *);
void reels_elem_spawn_particles(int mode, float *position);
void reels_elem_fire_trail_init(SeededTrail *);
void reels_elem_hit_start(TrailFlight *, float *, int);
void reels_elem_ball_aura_start(TrailFlight *, int);
void reels_status_ball_aura_start(TrailFlight *, int);

struct Chr *effect_caster_weapon_get_handle(void);
void blitz_weapon_build_mdc(void);
void effect_caster_weapon_get_pos(float *position);
void effect_caster_weapon_hide(void);
void effect_caster_weapon_show(void);
void seeded_trail_init(SeededTrail *, ShapeAnimation *);
void seeded_trail_draw_zbias_gated(SeededTrail *, EffectVec *basis, float *position);
void blitz_weapon_draw_mdc(float *angles, float *position, int alpha);
void effect_caster_weapon_sync_pobj_pos(P8PObj *);
int effect_target_get_chr_id(int);
void effect_target_get_pos(int, float *position, int);
ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
void particle_apply_damage(P8PObj *);

extern AnimatedParticleSlot *g_animated_particle_pool;
void effect_color_flash_start(ColorTrack *, int);
void effect_color_flash_task_gated(P8Task *);
P8Task *animated_particle_pool_init(AnimatedParticleSlot *, int);
void animated_particle_pool_update_gated(P8Task *);

#endif
