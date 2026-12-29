#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/particle/beam/energy_ray_beam.h"
extern s32 g_update_paused;
extern void *g_effect_oef2;
extern int g_caster_id;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoVec g_target_center;
extern s32 g_target_model_kind;
extern u8 g_hit_ses[];
extern struct HeapMgr g_particle_heap_mgr;
extern void *g_particle_cfg;

extern void EgoStdMat_init(void *);
extern void EgoSe_start_thunk(void *);

#define SHARED_BEAM EnergyRayShortBeam
#include "group11/09194_energy_ray/energy_ray_beam_damage.inc.c"
#undef SHARED_BEAM
