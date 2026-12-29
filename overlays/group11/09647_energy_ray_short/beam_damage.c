#include "common.h"

#include "shared/battle/resident_api.h"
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

#define SHARED_BEAM EnergyRayShortBeam
#define SHARED_FN energy_ray_beam_damage_task
#include "group11/09194_energy_ray/energy_ray_beam_damage.inc.c"
#undef SHARED_FN
#undef SHARED_BEAM
