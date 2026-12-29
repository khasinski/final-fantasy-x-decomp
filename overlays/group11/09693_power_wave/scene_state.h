#ifndef OVL_09693_EXTERNS_H
#define OVL_09693_EXTERNS_H

#include "shared/ego/effect_scheduler.h"

/* Shared extern declarations for overlay container 09693. */
extern void *g_SgPacketPtr;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern unsigned char g_ego_world_screen_mtx[];
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;
extern void EgoTask_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoTaskTag_push_back(void *);

#endif /* OVL_09693_EXTERNS_H */
