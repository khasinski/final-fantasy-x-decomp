#ifndef OVL_09622_EXTERNS_H
#define OVL_09622_EXTERNS_H

#include "shared/ego/effect_scheduler.h"

/* Shared extern declarations for overlay container 09622. */
extern void *g_SgPacketPtr;
extern struct Oef2Hdr *g_effect_oef2;
extern EgoVec g_root_pos;
extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern unsigned char g_ego_world_screen_mtx[];
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;
extern void MsEffectEndMotion(int, int);
extern void EgoTask_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoTaskTag_push_back(void *);

#endif /* OVL_09622_EXTERNS_H */
