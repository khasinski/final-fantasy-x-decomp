#ifndef OVL_09464_EXTERNS_H
#define OVL_09464_EXTERNS_H

#include "shared/ego/task_and_control_init.h"

/* Shared extern declarations for overlay container 09464. */
extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;                  /* battle id of the caster */
extern u8 g_target_ids;                   /* battle id of the target */
extern EgoVec g_root_pos;               /* origin */
extern EgoStdMat g_root_mat;            /* world */
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
/* Battle position, rotation and scale of the caster, and its transform. */
extern EgoChrPos g_caster_pos;
extern EgoChrAng g_caster_ang;
extern EgoChrScl g_caster_scale;
extern EgoStdMat g_caster_mat;
/* Rotation, scale and transform of the target; its position is D_01B00A60. */
extern EgoChrAng g_target_ang;
extern EgoChrScl g_target_scale;
extern EgoStdMat g_target_mat;
extern EgoChr g_ego_chrs[2];            /* caster, target */
extern EgoSe g_shot_ses[3];             /* flight, throw, hit */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

#endif /* OVL_09464_EXTERNS_H */
