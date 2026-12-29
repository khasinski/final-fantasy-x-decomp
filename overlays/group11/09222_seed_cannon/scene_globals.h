#ifndef OVL_09222_EXTERNS_H
#define OVL_09222_EXTERNS_H
#include "shared/ego/task_and_control_init.h"

/* Shared extern declarations for overlay container 09222. */
extern int g_caster_id;
extern EgoVec g_root_pos;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoStdMat g_target_mat;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

#endif /* OVL_09222_EXTERNS_H */
