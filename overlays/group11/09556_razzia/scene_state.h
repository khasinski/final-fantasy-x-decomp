#ifndef OVL_09556_EXTERNS_H
#define OVL_09556_EXTERNS_H

#include "shared/ego/effect_scheduler.h"

/* Shared extern declarations for overlay container 09556. */
extern EgoStdMat g_root_mat;            /* identity transform */
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;              /* transforms and sounds of the scene */
extern EgoNode g_effect_root;              /* what the scene draws */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;
extern struct Oef2Hdr *g_effect_oef2;

#endif /* OVL_09556_EXTERNS_H */
