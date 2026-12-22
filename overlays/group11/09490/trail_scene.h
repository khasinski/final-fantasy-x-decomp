#ifndef FFX_09490_SCENE_H
#define FFX_09490_SCENE_H

#include "effect_script.h"
#include "trail_flight.h"
#include "animated_particle_slot.h"

/* DEBT(ORDER): keep the source address live until the paired store. */
#define TRAIL_SQ_A3(dst, src) __asm__ volatile("sq $7, 0(%0)" : : "r"(dst), "r"(src) : "memory")

extern TrailScene *D_01B0B398;
extern P8PppMgr D_01B0B2D0;

P8Task *effect_task_alloc(P8TaskFn);
void effect_task_free(P8Task *);
void effect_task_enqueue(P8Task *);
P8PObj *particle_mgr_start(P8PppMgr *, P8PObj *, int, int, int, P8PObjFn, float);
int particle_mgr_free(P8PppMgr *, P8PObj *);

struct Chr;
struct MdcHdr;
extern struct MdcHdr *D_01B0B39C;

void func_01B013E0(float *);
void func_01B01638(float *);
void func_01B018B8(float *);
void func_01B01B58(int mode, float *position);
void func_01B01BB0(P8Task *);
void func_01B01CE8(SeededTrail *);
void func_01B01E90(TrailFlight *, float *, int);
void func_01B02170(TrailFlight *, int);
void func_01B02658(TrailFlight *, int);

struct Chr *func_01B03CD8(void);
void func_01B03CF8(void);
void func_01B03E00(float *position);
void func_01B03E48(void);
void func_01B03E70(void);
void seeded_trail_init(SeededTrail *, ShapeAnimation *);
void func_01B03F18(SeededTrail *, EffectVec *basis, float *position);
void func_01B04478(float *angles, float *position, int alpha);
void func_01B046A8(P8PObj *);
int effect_target_get_chr_id(int);
void effect_target_get_pos(int, float *position, int);
ShapeAnimation **particle_mgr_get_shape_anim(P8PppMgr *, int);
void particle_apply_damage(P8PObj *);

extern AnimatedParticleSlot *D_01B10470;
void effect_color_flash_start(TrailFlash *, int);
void effect_color_flash_task_gated(P8Task *);
P8Task *animated_particle_pool_init(AnimatedParticleSlot *, int);
void animated_particle_pool_update_gated(P8Task *);

#endif
