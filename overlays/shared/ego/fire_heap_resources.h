#ifndef OVL_09374_EXTERNS_H
#define OVL_09374_EXTERNS_H
#include "task_and_control_init.h"
#include "shared/ego/character/character_group.h"

/* Shared extern declarations for overlay container 09374. */
struct HeapMgr;
struct Oef2Hdr;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoTgts64 g_target_group;
extern struct Oef2Hdr *g_effect_oef2;
extern void *g_particle_cfg;

#endif /* OVL_09374_EXTERNS_H */
