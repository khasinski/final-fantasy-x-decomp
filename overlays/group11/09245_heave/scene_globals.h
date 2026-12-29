#ifndef OVL_09245_EXTERNS_H
#define OVL_09245_EXTERNS_H

#include "shared/ego/objects.h"

/* Shared extern declarations for overlay container 09245. */
extern s32 g_caster_id;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoShake g_screen_shake;
extern unsigned char g_chr_draw[];
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;
extern void *g_ground_omd;

#endif /* OVL_09245_EXTERNS_H */
