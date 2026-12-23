#ifndef OVL_09617_EXTERNS_H
#define OVL_09617_EXTERNS_H

#include "p6_overlay.h"

/* Shared extern declarations for overlay container 09617. */
extern struct Oef2Hdr *D_01B00708;
extern int D_01B0073C;                  /* battle id of the caster */
extern u8 D_01B00748;                   /* battle id of the target */
extern EgoIVec D_01B008C0;              /* no rotation */
extern EgoStdMat D_01B008F0;            /* identity transform */
extern EgoTaskTag D_01B00B00;
extern EgoNode D_01B00B18;              /* transforms and sounds of the scene */
extern EgoNode D_01B00B38;              /* what the scene draws */
extern struct HeapMgr D_01B0FDD0;
extern EgoPartRes *D_01B0FDFC;
extern void MsEffectEndMotion(int, int);

#endif /* OVL_09617_EXTERNS_H */
