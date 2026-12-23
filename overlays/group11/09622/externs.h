#ifndef OVL_09622_EXTERNS_H
#define OVL_09622_EXTERNS_H

#include "p6_overlay.h"

/* Shared extern declarations for overlay container 09622. */
extern void *g_SgPacketPtr;
extern struct Oef2Hdr *D_01B004D8;
extern EgoVec D_01B006C0;
extern EgoVec D_01B006F0;
extern EgoIVec D_01B00720;
extern EgoStdMat D_01B00750;
extern unsigned char D_01B00920[];
extern EgoTaskTag D_01B00960;
extern EgoNode D_01B00978;
extern EgoNode D_01B00998;
extern struct HeapMgr D_01B18A40;
extern EgoPartRes *D_01B18A6C;
extern void MsEffectEndMotion(int, int);
extern void EgoTask_init(void *);
extern void EgoListItm_unlink(void *);
extern void EgoTaskTag_push_back(void *);

#endif /* OVL_09622_EXTERNS_H */
