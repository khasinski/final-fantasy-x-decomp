#ifndef OVL_09190_EXTERNS_H
#define OVL_09190_EXTERNS_H

#include "ego_ofs_vec.h"

/* Shared extern declarations for overlay container 09190. */
extern int g_effect_id;
extern unsigned char g_target_ids;
extern unsigned char g_root_rot[];
extern unsigned char g_root_mat[];
extern EgoNode g_scene_root;
extern EgoOfsVec g_bolt_origin_pos;
extern unsigned char g_target_pos[];
extern unsigned char g_particle_heap_mgr[];
extern void *g_particle_cfg;
extern void EgoVec_init(void *);
extern void EgoStdMat_init(void *);
extern void EgoNdPart_init(void *);
extern void EgoListItm_unlink(void *);

#endif /* OVL_09190_EXTERNS_H */
