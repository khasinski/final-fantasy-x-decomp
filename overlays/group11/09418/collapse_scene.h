#ifndef OVL_09418_COLLAPSE_SCENE_H
#define OVL_09418_COLLAPSE_SCENE_H

#include "ego_init.h"
#include "p6_character_group.h"

/* Fall of the character into the water. */
typedef struct CollapseDebris {
    EgoTask task;
    u8 pad18[8];
    EgoChr chr;                 /* 0x20 */
    EgoPosNode50 chrPos;        /* 0xC0 follows the character */
    u32 state;                  /* 0x110 */
    u32 frames;                 /* 0x114 */
} CollapseDebris;

typedef struct CollapseScene {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float seconds[2];           /* 0x1C both count the time of the scene, nothing reads them */
    int index;                  /* 0x24 next piece */
    u32 frames;                 /* 0x28 */
} CollapseScene;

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
