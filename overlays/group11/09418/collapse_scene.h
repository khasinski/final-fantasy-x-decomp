#ifndef OVL_09418_COLLAPSE_SCENE_H
#define OVL_09418_COLLAPSE_SCENE_H

#include "ego_init.h"

extern EgoVec g_root_pos;       /* default position */
extern EgoIVec g_root_rot;      /* default rotation */
extern EgoStdMat g_root_mat;    /* world */
extern EgoNode g_scene_root;      /* parent of the transforms */
extern EgoNode g_effect_root;      /* parent of the drawn objects */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

/* Pieces that break off one after the other, seven of each kind. */
extern EgoVec *g_water_surface_pos_vecs;      /* positions */
extern EgoVec *g_water_surface_scale_vecs;      /* scales */
extern EgoIVec *g_water_surface_rot_vecs;     /* rotations */
extern EgoNdPart *g_water_surface_parts;   /* particles */
extern EgoStdMat *g_water_surface_mats;   /* transforms */

extern EgoVec g_part_transform_vecs[6];
extern float Sg_GetSuimen(void);
extern void func_01B0C098(void *);

/* Second step of releasing a particle, after ego_part_free. */
static __inline__ void ego_part_release(EgoNdPart *part)
{
    EgoNdPart *m = part;
    func_01B0C098(&m);
}

#endif
