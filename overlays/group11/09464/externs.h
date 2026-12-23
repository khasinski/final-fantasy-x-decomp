#ifndef OVL_09464_EXTERNS_H
#define OVL_09464_EXTERNS_H

#include "ego_init.h"

/* Shared extern declarations for overlay container 09464. */
extern struct Oef2Hdr *D_01B00410;
extern int D_01B00418;                  /* battle id of the caster */
extern u8 D_01B00428;                   /* battle id of the target */
extern EgoVec D_01B00540;               /* origin */
extern EgoStdMat D_01B005D0;            /* world */
extern EgoTaskTag D_01B007E0;
extern EgoNode D_01B007F8;
extern EgoNode D_01B00818;
/* Battle position, rotation and scale of the caster, and its transform. */
extern EgoChrPos D_01B00840;
extern EgoChrAng D_01B00880;
extern EgoChrScl D_01B008C0;
extern EgoStdMat D_01B00910;
/* Rotation, scale and transform of the target; its position is D_01B00A60. */
extern EgoChrAng D_01B00A90;
extern EgoChrScl D_01B00AD0;
extern EgoStdMat D_01B00B20;
extern EgoChr D_01B00CA0[2];            /* caster, target */
extern EgoSe D_01B00DE0[3];             /* flight, throw, hit */
extern struct HeapMgr D_01B0F778;
extern EgoPartRes *D_01B0F7A4;

#endif /* OVL_09464_EXTERNS_H */
