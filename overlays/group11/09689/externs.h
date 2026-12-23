#ifndef OVL_09689_EXTERNS_H
#define OVL_09689_EXTERNS_H

#include "p6_overlay.h"

/* Shared extern declarations for overlay container 09689. */
extern void *g_effect_oef2;
extern EgoIVec g_root_rot;     /* no rotation */
extern EgoStdMat g_root_mat;   /* the world */
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;
extern void func_01B11980(void *);
extern void EgoTask_init(void *);
extern void EgoTaskTag_push_back(void *);
extern void EgoListItm_unlink(void *);

#endif /* OVL_09689_EXTERNS_H */
