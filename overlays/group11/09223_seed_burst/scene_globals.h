#ifndef OVL_09223_EXTERNS_H
#define OVL_09223_EXTERNS_H
#include "shared/ego/task_and_control_init.h"

/* Shared extern declarations for overlay container 09223. */
extern int g_caster_id;
extern unsigned char g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoIVec g_caster_ang;
extern EgoStdMat g_target_mat;
extern EgoVec g_seed_scale;
extern EgoIVec g_seed_rot;
extern EgoVec g_hit_effect_scale;
extern EgoIVec g_hit_effect_rot;
extern int g_attack_missed;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

#endif /* OVL_09223_EXTERNS_H */
