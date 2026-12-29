#ifndef OVL_09190_EXTERNS_H
#define OVL_09190_EXTERNS_H

#include "shared/ego/objects.h"
#include "shared/ego/math/ofs_vec.h"

/* Shared extern declarations for overlay container 09190. */
extern int g_effect_id;
extern unsigned char g_target_ids;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoOfsVec g_bolt_origin_pos;
extern EgoVec g_target_pos;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

#endif /* OVL_09190_EXTERNS_H */
