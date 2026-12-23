#ifndef OVL_09418_COLLAPSE_SCENE_H
#define OVL_09418_COLLAPSE_SCENE_H

#include "ego_init.h"

extern EgoVec D_01B008A0;       /* default position */
extern EgoIVec D_01B00900;      /* default rotation */
extern EgoStdMat D_01B00930;    /* world */
extern EgoNode D_01B00B58;      /* parent of the transforms */
extern EgoNode D_01B00B78;      /* parent of the drawn objects */
extern struct HeapMgr D_01B0F4D0;
extern EgoPartRes *D_01B0F4FC;

/* Pieces that break off one after the other, seven of each kind. */
extern EgoVec *D_01B005D8;      /* positions */
extern EgoVec *D_01B005DC;      /* scales */
extern EgoIVec *D_01B005E0;     /* rotations */
extern EgoNdPart *D_01B005E4;   /* particles */
extern EgoStdMat *D_01B005E8;   /* transforms */

extern EgoVec D_01B016F0[6];
extern float Sg_GetSuimen(void);
extern void func_01B0C098(void *);

/* Second step of releasing a particle, after ego_part_free. */
static __inline__ void ego_part_release(EgoNdPart *part)
{
    EgoNdPart *m = part;
    func_01B0C098(&m);
}

#endif
