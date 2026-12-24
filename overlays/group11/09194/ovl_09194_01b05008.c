#include "common.h"

#include "ovl_resident.h"
#include "energy_ray.h"

typedef EnergyRayBeam Obj5008;

#include "../../types/TaskCtx5008.h"

extern s32 g_update_paused;
extern void *g_effect_oef2;
extern int g_caster_id;
extern u8 g_root_rot[];
extern u8 g_root_mat[];
extern u8 g_scene_root[];
extern u8 g_effect_root[];
extern u8 g_target_center[];
extern s32 g_target_model_kind;
extern u8 g_hit_ses[];
extern u8 g_particle_heap_mgr[];
extern void *g_particle_cfg;

extern void EgoStdMat_init(void *);
extern void EgoSe_start_thunk(void *);

#define BASE30(s, i)  ((Obj5008 *)((i) * sizeof(VecNode5008) + (u8 *)(s)))
#define BASE150(s, i) ((Obj5008 *)((i) * sizeof(EgoStdMat) + (u8 *)(s)))
/* DEBT(ORDER): pointer addition flips addu v0,v0,s6 to addu v0,s6,v0 at 0x22c/0x310. */
#define BASE100(s, i) ((Obj5008 *)((uptr)((i) << 8) + (uptr)(s)))

#include "../../types/AliasP5008.h"

/* Field names used by the damage task shared with 09647. */
#define f460 emitter.samples
#define fE78 strip.effect.gapOpacity
#define SHARED_FN energy_ray_beam_damage_task
#include "shared/ovl_09194_01b05008_09194.inc.c"
#undef SHARED_FN
#undef fE78
#undef f460
