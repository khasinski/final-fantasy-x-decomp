#include "shared/battle/overdrive/shot_scene_resources.h"

extern s32 g_elem_charge_particle_ids[];
extern void effect_caster_weapon_sync_pobj_mtx(P8PObj *);
extern void effect_caster_weapon_sync_pobj_pos(P8PObj *);

#define REELS_WATER_CHARGE 11
#include "families/wakka_overdrive/reels_elem_charge_start.inc.c"
