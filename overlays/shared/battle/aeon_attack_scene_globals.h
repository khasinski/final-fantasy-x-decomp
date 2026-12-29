#ifndef OVL_09194_EXTERNS_H
#define OVL_09194_EXTERNS_H

#include "shared/ego/objects.h"

/* Globals of the Energy Ray scene (09194). */
struct HeapMgr;
extern void *g_PppCurrentHeapMgr;
extern float g_caster_ground_y;
extern EgoVec g_root_pos;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern int g_target_model_kind;
extern int g_target_model_id;
extern EgoChr g_summoner_ego_chr;
extern void *g_particle_cfg;
extern void EgoStdMat_init(void *);
extern int MsGetSummonerNum(int);
extern void EgoVec_init(void *);
extern void EgoListItm_unlink(void *);
extern int g_caster_id;
extern EgoTaskTag g_precam_task_tag;
extern EgoVec g_target_center;
extern struct HeapMgr g_particle_heap_mgr;

#endif /* OVL_09194_EXTERNS_H */
